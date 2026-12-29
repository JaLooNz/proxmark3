//-----------------------------------------------------------------------------
// Copyright (C) Proxmark3 contributors. See AUTHORS.md for details.
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// See LICENSE.txt for the text of the license.
//-----------------------------------------------------------------------------
// What a raw recording of `hf sniff` tells about the reader and the card
//
// The signal is cut into pieces wherever it is silent for a while. A piece is a card if it swings with the subcarrier, a
// sample up and the next one down. The reader makes single edges: a pause of type A is up and down again within
// 64 cycles, an edge of type B stays for whole bits of 128. The antenna signal is AC coupled, so
// an edge fades and only changes of the field show, not its strength.
//
// The bits of a type A card are decoded only to find where they begin. They are neither kept nor printed.
//-----------------------------------------------------------------------------
#include "hfsignal.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commonutil.h"
#include "ui.h"

#define FC              13560000.0
#define US(samples)     ((samples) * HFSIGNAL_CYCLES / 13.56)

#define SETTLE          4096        // samples to find the level of the silence from
#define SILENCE         64          // samples, 4 bits. A type A command has less in it, the answer comes after 9
#define BEFORE          16          // samples in front of a piece
#define SMALL           12          // peak to peak, less is noise
#define PIECE_MAX       80000       // 47 ms, a frame of 256 bytes at 106 kbit/s has 37000
#define JOIN            250         // samples, between the parts of a type B frame
#define CARD_JOIN       8000        // 4.7 ms, between the parts of a card's answer
#define ANSWER_SOON     250         // samples, 2000 cycles
#define OFF_MIN         1700        // samples, 1 ms: longer than any low of a type B frame
#define BIT             16          // samples of a bit at 106 kbit/s
#define SUM             32          // samples in one of the clock measurement
#define QUIET_MIN       128         // of these in a row, 2.4 ms
#define QUIET_MAX       4096
#define BEAT_LOW        100.0       // Hz
#define BEAT_HIGH       3000.0
#define BEAT_STEP       10.0
#define BEAT_BINS       291
#define BEAT_NEEDS      1000        // sums, 19 ms of silence
#define LONG_ANSWER     20          // bytes, from here on a bit clock can be fitted
#define SHORT_ANSWER    30          // up to here it moves them by less than a sample
#define FIT_STEP        5           // ppm
#define FITS            41          // -100 to 100 ppm
#define FIT_CLEAR       0.03        // between the two directions, logarithm
#define FITS_MAX        12          // answers, each takes a while
#define FADE            40          // samples, the longest a signal takes to fade after the last bit
#define FRAGMENT        24          // samples, 14 us: the shortest answer has 40 us
#define LEARN           24          // bits to begin with
#define PHASES          64          // of a bit, 2 cycles each

// limits of the verdict
#define CLIP_SHARE      0.02        // of an answer at a limit of the ADC
#define WEAK_SWING      20          // the combined sniffer calls this weak as well: 40 ADC steps to both sides
#define SLOW_LEFT       0.25        // of the swing, left at the end of a bit's silent half
#define NEAR_LIMIT      112         // the sniffer's FPGA image wants the pauses of a strong reader above this
#define FRAME_MAX       50.0        // ms, no answer takes that long, not even one of 256 bytes at 106 kbit/s
#define FLAT_LONG       50.0        // ms, a reader that polls has its field off for less
#define RATE_NEEDS      3           // commands before their timing is judged
#define CLOCK_DRIFT     8.0         // cycles in an answer of 256 bytes, half a period of the subcarrier

typedef enum { READER_A, READER_B, READER_F, CARD_A, CARD_B, CARD_F, OTHER, KINDS } kind_t;
#define IS_CARD(kind) ((kind) == CARD_A || (kind) == CARD_B || (kind) == CARD_F)

typedef struct {
    kind_t kind;
    uint64_t start, end;    // samples
    int16_t low, high;      // against nothing, ADC values
    int16_t idle;
    float clip_low, clip_high;  // share of the samples at the limits
    uint16_t bits;          // type A card
    uint16_t parity_bad;
    float left;             // of the swing, at the end of the silent half. Below 0: not known
    bool maybe;             // looks like a reader, but reads as an answer
    bool mixed;             // it has ones and zeros
    uint8_t step;           // samples, the shortest between two pauses or edges of a command. 16 at 106 kbit/s
    float pause;            // cycles, mean of a type A command
    uint16_t pauses;
} piece_t;

typedef struct {
    double sum, min, max;
    uint32_t n;
} stat_t;

struct hfsignal_s {
    uint64_t now;           // samples taken
    int32_t settle[SETTLE];
    uint32_t settling;
    bool ready;

    double idle;
    int32_t last;
    double noise;           // mean of the steps from sample to sample in the silence
    uint32_t still;         // samples without a signal

    int16_t *buf;           // the piece
    uint32_t len;
    bool in_piece;
    int16_t before[BEFORE]; // ring
    uint32_t spikes;
    uint32_t cut;

    piece_t *piece;
    uint32_t pieces, room;

    bool off;               // the field, as far as the edges tell
    uint64_t off_at;
    bool off_known;         // when it went off
    double flat;            // ms without a signal at the start
    stat_t off_time, off_round;
    uint64_t off_last;

    float quiet[QUIET_MAX]; // sums of the silence
    uint32_t quiets;
    double acc;
    uint32_t accs;
    double rest[BEAT_BINS];
    double squares;
    uint32_t quiet_n;
    double beat;            // Hz, 0 unknown
    double fit[FITS];       // long answers: what a bit clock that far from ours leaves unexplained
    uint32_t fits;
};

static void stat_add(stat_t *s, double v) {
    s->min = s->n ? MIN(s->min, v) : v;
    s->max = s->n ? MAX(s->max, v) : v;
    s->sum += v;
    s->n++;
}

static int cmp_int(const void *a, const void *b) {
    const int32_t x = *(const int32_t *)a, y = *(const int32_t *)b;
    return (x > y) - (x < y);
}

static int cmp_dbl(const void *a, const void *b) {
    const double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

//-----------------------------------------------------------------------------
// Clock: a carrier that is not quite ours beats with the clock of the ADC, which shows as a slow wave in the silence
//-----------------------------------------------------------------------------
// What is left of a silence, as squares, without its mean and a wave of that frequency
static double rest(const float *q, uint32_t n, double hz, double mean, double squares) {
    const double w = 2 * M_PI * hz * SUM * HFSIGNAL_CYCLES / FC;
    const double turn_c = cos(w), turn_s = sin(w);
    double c = 1, s = 0;
    double sc = 0, ss = 0, cc = 0, cs = 0, qc = 0, qs = 0;
    for (uint32_t i = 0; i < n; i++) {
        const double x = q[i] - mean;
        sc += c;
        ss += s;
        cc += c * c;
        cs += c * s;
        qc += x * c;
        qs += x * s;
        const double t = c * turn_c - s * turn_s;
        s = s * turn_c + c * turn_s;
        c = t;
    }
    // least squares, with the means taken out
    const double a = cc - sc * sc / n, b = cs - sc * ss / n, d = (n - cc) - ss * ss / n;
    const double det = a * d - b * b;
    if (det < 1e-6 * n * n) {
        return squares;
    }
    return squares - (d * qc * qc - 2 * b * qc * qs + a * qs * qs) / det;
}

static void quiet_end(hfsignal_t *s) {
    const uint32_t n = s->quiets;
    if (n >= QUIET_MIN) {
        double mean = 0, squares = 0;
        for (uint32_t i = 0; i < n; i++) {
            mean += s->quiet[i] / n;
        }
        for (uint32_t i = 0; i < n; i++) {
            squares += (s->quiet[i] - mean) * (s->quiet[i] - mean);
        }
        for (uint32_t k = 0; k < BEAT_BINS; k++) {
            s->rest[k] += rest(s->quiet, n, BEAT_LOW + k * BEAT_STEP, mean, squares);
        }
        s->squares += squares;
        s->quiet_n += n;
    }
    s->quiets = 0;
    s->acc = 0;
    s->accs = 0;
}

static void quiet_sample(hfsignal_t *s, int32_t v) {
    if (s->off) {
        return;
    }
    s->acc += v;
    if (++s->accs == SUM) {
        s->quiet[s->quiets++] = s->acc / SUM;
        s->acc = 0;
        s->accs = 0;
        if (s->quiets == QUIET_MAX) {
            quiet_end(s);
        }
    }
}

static void find_beat(hfsignal_t *s) {
    uint32_t top = 0;
    for (uint32_t k = 0; k < BEAT_BINS; k++) {
        if (s->rest[k] < s->rest[top]) {
            top = k;
        }
    }
    // It has to explain most of it, be more than noise, and not at the end: a slow change of the level looks like that
    if (s->quiet_n < BEAT_NEEDS || top < 2 || top > BEAT_BINS - 3 || s->rest[top] > s->squares / 3 || s->squares / s->quiet_n < 0.05) {
        return;
    }
    const double a = s->rest[top - 1], b = s->rest[top], c = s->rest[top + 1];
    const double d = a - 2 * b + c;
    s->beat = BEAT_LOW + BEAT_STEP * (top + ((d > 0) ? 0.5 * (a - c) / d : 0));
}

//-----------------------------------------------------------------------------
// Pieces
//-----------------------------------------------------------------------------
static piece_t *add_piece(hfsignal_t *s) {
    if (s->pieces == s->room) {
        const uint32_t room = s->room ? 2 * s->room : 256;
        piece_t *p = realloc(s->piece, room * sizeof(piece_t));
        if (p == NULL) {
            return NULL;
        }
        s->piece = p;
        s->room = room;
    }
    piece_t *p = &s->piece[s->pieces++];
    memset(p, 0, sizeof(*p));
    p->left = -1;
    return p;
}

// how much the signal swings with the subcarrier at a sample: 0 for an edge or a slope
static double swing_at(const int16_t *v, uint32_t i) {
    const int32_t a = v[i] - v[i - 1], b = v[i] - v[i + 1];
    return ((a > 0 && b > 0) || (a < 0 && b < 0)) ? MIN(abs(a), abs(b)) : 0;
}

// The squares left when each sample is taken for the mean of its phase, for the bit before and this one
static double fold(const int16_t *v, uint32_t n, const uint8_t *bit, uint32_t bits, double t0, double ppm) {
    double sum[4][PHASES] = {{0}}, sq = 0;
    uint32_t cnt[4][PHASES] = {{0}};
    for (uint32_t i = 0; i < n; i++) {
        const double t = (i - t0) * HFSIGNAL_CYCLES * (1 - ppm * 1e-6);
        if (t < 0) {
            continue;
        }
        const uint32_t k = t / 128;
        if (k >= bits) {
            break;
        }
        const uint32_t c = (k ? bit[k - 1] << 1 : 0) | bit[k];
        const uint32_t p = MIN((uint32_t)((t - 128.0 * k) / 2), PHASES - 1);
        sum[c][p] += v[i];
        cnt[c][p]++;
        sq += (double)v[i] * v[i];
    }
    for (uint32_t c = 0; c < 4; c++) {
        for (uint32_t p = 0; p < PHASES; p++) {
            if (cnt[c][p]) {
                sq -= sum[c][p] * sum[c][p] / cnt[c][p];
            }
        }
    }
    return sq;
}

// Distance of a bit's samples to a pattern
static double distance(const int16_t *v, const double *t) {
    double d = 0;
    for (uint32_t i = 0; i < BIT; i++) {
        d += (v[i] - t[i]) * (v[i] - t[i]);
    }
    return d;
}

static void learn(double *t, const int16_t *v, double part) {
    for (uint32_t i = 0; i < BIT; i++) {
        t[i] += (v[i] - t[i]) * part;
    }
}

typedef struct {
    double pattern[4][BIT];     // of a bit, by the one before and itself
    double mean[2][BIT];
} bits_t;

// The bits from `begin` to the end, then those before it. bit[] has the ones from begin to end already
static void read_bits(const int16_t *v, bits_t *b, uint8_t *bit, uint32_t bits, uint32_t begin, uint32_t end) {
    double now[4][BIT];
    memcpy(now, b->pattern, sizeof(now));
    for (uint32_t k = end; k < bits; k++) {
        const uint32_t c = bit[k - 1] << 1;
        const int16_t *x = v + k * BIT;
        bit[k] = distance(x, now[c | 1]) < distance(x, now[c]);
        learn(now[c | bit[k]], x, 0.15);
    }
    // and back: which one was before is what is asked for
    for (uint32_t k = begin; k-- > 0;) {
        const uint32_t next = bit[k + 1];
        const int16_t *x = v + k * BIT;
        const double d1 = distance(x, b->mean[1]) + distance(x + BIT, b->pattern[2 | next]);
        const double d0 = distance(x, b->mean[0]) + distance(x + BIT, b->pattern[next]);
        bit[k] = d1 < d0;
        learn(b->mean[bit[k]], x, 0.15);
        learn(b->pattern[bit[k] << 1 | next], x + BIT, 0.15);
    }
}

static uint32_t parity_errors(const uint8_t *bit, uint32_t bits) {
    uint32_t bad = 0;
    // the first is the start bit, then 8 and parity
    for (uint32_t i = 1; i + 9 <= bits; i += 9) {
        uint8_t odd = 0;
        for (uint32_t k = 0; k < 9; k++) {
            odd ^= bit[i + k];
        }
        bad += (odd == 0);
    }
    return bad;
}

// Bits of a type A card at 106 kbit/s: subcarrier in the first half is a 1, in the second a 0.
// The ADC takes two samples of a period of the subcarrier. While the clocks drift against each other there are stretches where both
// are at its zero crossings and little of it shows. So the bits are decided by the swing only where it is strongest. From there on
// they are compared with the bits before, whose pattern changes slowly. A short answer may be in such a stretch as a whole, then
// its start bit is the pattern: it is a 1, and a 0 has the halves the other way round.
// e: running total of the swing, from: the first sample, to: the last that is not silent
static void card_a_bits(hfsignal_t *s, piece_t *p, const int16_t *v, uint32_t n, const double *e, uint32_t from, uint32_t to) {
    int32_t best = -1;
    double score = -1;
    for (int32_t t = MAX((int32_t)from - 8, 0); t <= (int32_t)from + 7; t++) {
        double x = 0;
        for (uint32_t b = t; b + BIT <= n && b < to; b += BIT) {
            x += fabs((e[b + 8] - e[b]) - (e[b + 16] - e[b + 8]));
        }
        if (x > score) {
            score = x;
            best = t;
        }
    }
    // What fades after the last bit is not one. With whole bytes it is clear where they end, else by the last swing
    uint32_t end_at = from;
    for (uint32_t i = from; i < MIN(to, n - 1); i++) {
        if (e[i + 1] - e[i] >= MAX(3, (p->high - p->low) / 12.0)) {
            end_at = i;
        }
    }
    uint32_t bits = MIN((end_at + 5 - best) / BIT + (((end_at + 5 - best) % BIT) >= 5), (n - best) / BIT);
    const int32_t length = to - best;
    const int32_t bytes = (length + 8 - BIT) / (9 * BIT);
    const int32_t whole = 1 + 9 * bytes;
    if (bytes > 0 && length - whole * BIT <= FADE && (uint32_t)(best + whole * BIT) <= n) {
        bits = whole;
    }
    uint8_t *bit = calloc(bits + 1, 1);
    uint8_t *other = calloc(bits + 1, 1);
    if (bit == NULL || other == NULL || bits < 2) {
        free(bit);
        free(other);
        return;
    }
#define SWING(k, half) (e[best + (k) * BIT + 8 * (half) + 8] - e[best + (k) * BIT + 8 * (half)])

    uint32_t begin = 0;
    double sum = 0, top = -1;
    for (uint32_t k = 0; k < bits; k++) {
        sum += fabs(SWING(k, 0) - SWING(k, 1));
        if (k >= LEARN) {
            sum -= fabs(SWING(k - LEARN, 0) - SWING(k - LEARN, 1));
        }
        if (sum > top) {
            top = sum;
            begin = (k >= LEARN) ? k + 1 - LEARN : 0;
        }
    }
    bits_t b = {0};
    uint32_t seen[4] = {0}, cnt[2] = {0};
    const uint32_t end = MIN(begin + LEARN, bits);
    for (uint32_t k = begin; k < end; k++) {
        bit[k] = SWING(k, 0) > SWING(k, 1);
        learn(b.mean[bit[k]], v + best + k * BIT, 1.0 / ++cnt[bit[k]]);
        if (k > begin) {
            const uint32_t c = bit[k - 1] << 1 | bit[k];
            learn(b.pattern[c], v + best + k * BIT, 1.0 / ++seen[c]);
        }
    }
    for (uint32_t c = 0; c < 4; c++) {
        if (seen[c] == 0) {
            memcpy(b.pattern[c], b.mean[c & 1], sizeof(b.mean[0]));
        }
    }
    if (cnt[0] && cnt[1]) {
        read_bits(v + best, &b, bit, bits, begin, end);
    }
    uint32_t bad = parity_errors(bit, bits);

    // the other way, from the start bit
    for (int32_t t = MAX((int32_t)from - 2, 0); t <= (int32_t)from + 1 && bad && (uint32_t)t + bits * BIT <= n; t++) {
        for (uint32_t c = 0; c < 4; c++) {
            for (uint32_t i = 0; i < BIT; i++) {
                b.pattern[c][i] = v[t + ((c & 1) ? i : (i + 8) % BIT)];
            }
        }
        other[0] = 1;
        read_bits(v + t, &b, other, bits, 0, 1);
        const uint32_t x = parity_errors(other, bits);
        if (x < bad) {
            bad = x;
            best = t;
            memcpy(bit, other, bits);
        }
    }
    free(other);
    p->bits = bits - 1;
    for (uint32_t k = 1; k < bits; k++) {
        p->mixed |= bit[k] != bit[0];
    }
    p->parity_bad = bad;

    // what is left of a modulated half at the end of the silent half after it: the last 16 cycles of a 1
    sum = 0;
    uint32_t ones = 0;
    // only where a clock difference has not moved them yet
    for (uint32_t k = 1; k < bits && bits <= SHORT_ANSWER * 9; k++) {
        const uint32_t q = best + k * BIT + BIT - 3;
        if (bit[k]) {
            sum += (v[q] + v[q + 1]) / 2.0 - p->idle;
            ones++;
        }
    }
    if (ones >= 4 && p->high > p->low) {
        p->left = fabs(sum / ones) / (p->high - p->low);
    }

    // Whose clock is slower. Only a long answer without errors tells
    if (p->bits >= LONG_ANSWER * 9 && p->parity_bad == 0 && s->fits < FITS_MAX) {
        for (uint32_t i = 0; i < FITS; i++) {
            double least = -1;
            for (double t0 = best - 3; t0 <= best + 3; t0 += 0.25) {
                const double r = fold(v, n, bit, bits, t0, (i - FITS / 2.0 + 0.5) * FIT_STEP);
                if (least < 0 || r < least) {
                    least = r;
                }
            }
            s->fit[i] += log(MAX(least, 1));
        }
        s->fits++;
    }
    free(bit);
}

// without the hundredth at both ends: a spike, or an edge of the reader
static void card_levels(const int16_t *v, uint32_t n, int16_t *low, int16_t *high) {
    uint32_t count[HFSIGNAL_HIGH - HFSIGNAL_LOW + 1] = {0};
    for (uint32_t i = 0; i < n; i++) {
        count[v[i] - HFSIGNAL_LOW]++;
    }
    uint32_t k = 0, sum = count[0];
    while (sum <= n / 100) {
        sum += count[++k];
    }
    *low = HFSIGNAL_LOW + k;
    k = HFSIGNAL_HIGH - HFSIGNAL_LOW;
    sum = count[k];
    while (sum <= n / 100) {
        sum += count[--k];
    }
    *high = HFSIGNAL_LOW + k;
}

// was the last command one of type B? No type A card answers to it
static bool after_b(const hfsignal_t *s) {
    for (uint32_t i = s->pieces - 1; i-- > 0;) {
        const kind_t kind = s->piece[i].kind;
        if (kind == READER_A || kind == READER_B || kind == READER_F) {
            return kind == READER_B;
        }
    }
    return false;
}

static void field_edge(hfsignal_t *s, bool up, uint64_t at) {
    // up: the field got weaker, and nothing came after it
    if (up) {
        s->off = true;
        s->off_at = at;
        // the recorder waits for a signal, and when it begins with this no command tells that there was a field before
        s->off_known = s->pieces || at >= OFF_MIN;
        return;
    }
    if (s->off && s->off_known == false && s->off_last == 0 && at - s->off_at >= OFF_MIN) {
        s->flat = US(at - s->off_at) / 1000;
    }
    if (s->off && s->off_known && at - s->off_at >= OFF_MIN) {
        stat_add(&s->off_time, US(at - s->off_at) / 1000);
        if (s->off_last) {
            stat_add(&s->off_round, US(s->off_at - s->off_last) / 1000);
        }
        s->off_last = s->off_at;
    } else if (s->off && s->pieces && s->piece[s->pieces - 1].kind == READER_B && at - s->piece[s->pieces - 1].end < 2 * JOIN) {
        // the end of a type B frame, a low of 10 bits
        s->piece[s->pieces - 1].end = at;
    }
    s->off = false;
}

static bool piece_end(hfsignal_t *s, double after) {
    const uint32_t n = s->len;
    const int16_t *v = s->buf;
    const uint32_t active = n - MIN(n, s->still);
    s->in_piece = false;
    s->len = 0;

    const int16_t idle = lround((s->idle + after) / 2);
    int16_t low = v[0], high = v[0];
    for (uint32_t i = 0; i < n; i++) {
        low = MIN(low, v[i]);
        high = MAX(high, v[i]);
    }
    if (active <= BEFORE + 3 || high - low < SMALL) {
        s->spikes++;
        return true;
    }

    // swing with the subcarrier
    double *e = calloc(n + 1, sizeof(double));
    if (e == NULL) {
        return false;
    }
    const double floor_ = MAX(3, (high - low) / 12.0);
    uint32_t swings = 0, first = 0, last = 0;
    for (uint32_t i = 0; i < n; i++) {
        const double x = (i && i + 1 < n) ? swing_at(v, i) : 0;
        e[i + 1] = e[i] + x;
        if (x >= floor_) {
            swings++;
            first = first ? first : i;
            last = i;
        }
    }

    // edges
    const double up = (high - idle) / 2.0, down = (low - idle) / 2.0;
    int8_t state = 0;
    int32_t up_at = -1;
    uint32_t edges = 0, narrow = 0, wide = 0, width = 0;
    uint32_t ups = 0, close = 0, up_before = 0, run = 0, run_bit = 0, zeros = 0;
    int8_t last_state = 0;
    uint32_t last_at = 0;
    uint32_t step_a = 0, step_b = 0;
    for (uint32_t i = 0; i < n; i++) {
        const double u = v[i] - idle;
        int8_t to = state;
        if (up >= 3 && u > up) {
            to = 1;
        } else if (down <= -3 && u < down) {
            to = -1;
        } else if (fabs(u) < 3) {
            to = 0;
        }
        if (to != state && to != 0) {
            if (edges && to != last_state) {
                step_b = step_b ? MIN(step_b, i - last_at) : i - last_at;
            }
            edges++;
            if (to > 0) {
                ups++;
                const uint32_t gap = i - up_before;
                close += ups > 1 && gap >= 3 && gap <= 12;
                if (ups > 1) {
                    step_a = step_a ? MIN(step_a, gap) : gap;
                }
                // the zeros of a preamble
                const uint32_t bit = (gap >= 3 && gap <= 5) ? 4 : (gap >= 7 && gap <= 9) ? 8 : 0;
                run = (bit && bit == run_bit) ? run + 1 : 0;
                run_bit = bit;
                zeros = MAX(zeros, run);
                up_before = i;
                up_at = i;
            } else if (up_at >= 0) {
                const uint32_t w = i - up_at;
                if (w <= 8) {
                    narrow++;
                    width += w;
                } else {
                    wide++;
                }
                up_at = -1;
            }
            last_state = to;
            last_at = i;
        }
        state = to;
    }

    const uint64_t start = (s->now > n) ? s->now - n : 0;
    // a card swings at least twice a bit all the way
    const double body = MAX(1, active - BEFORE);
    // FeliCa has no subcarrier. It begins with 48 zeros, each 4 or 8 samples long. The pauses of type A are 16 apart at least, and the
    // subcarrier has a period of 2. A recording can begin after the zeros
    const bool felica = zeros >= 20 || (start < SILENCE && ups >= 16 && close * 2 > ups);
    const bool card = felica == false && body >= FRAGMENT && swings >= 8 && swings * BIT >= 1.5 * body;
    bool ok = true;
    if (card) {
        // type A is silent for half of each bit, type B never
        const uint32_t part = MIN(8 * BIT, last - first);
        uint32_t at = first;
        for (uint32_t i = first; i + part <= last; i++) {
            if (e[i + part] - e[i] > e[at + part] - e[at]) {
                at = i;
            }
        }
        const double mean = (e[at + part] - e[at]) / part;
        uint32_t loud = 0, all = 0;
        for (uint32_t i = at; i + 4 <= at + part; i += 4, all++) {
            loud += (e[i + 4] - e[i]) / 4 > mean / 4;
        }
        // it answers, so the field is on. What came before was its first edge and no command
        s->off = false;
        piece_t *p = add_piece(s);
        ok = (p != NULL);
        if (ok) {
            p->kind = (all && loud > 0.85 * all) ? CARD_B : CARD_A;
            p->start = start + BEFORE;
            p->end = start + active;
            p->idle = idle;
            card_levels(v + first, last + 1 - first, &p->low, &p->high);
            // the last edge of a type B command may be so close that it is in the same piece
            for (uint32_t i = first; i-- > BEFORE;) {
                if (abs(v[i] - idle) * 3 > 4 * MAX(p->high - idle, idle - p->low)) {
                    p->start = start + first;
                    if (s->pieces > 1 && p[-1].kind == READER_B && p->start - p[-1].end < 2 * JOIN) {
                        p[-1].end = start + i;
                    }
                    break;
                }
            }
            uint32_t cl = 0, ch = 0;
            for (uint32_t i = first; i <= last; i++) {
                cl += v[i] <= HFSIGNAL_LOW;
                ch += v[i] >= HFSIGNAL_HIGH - 1;
            }
            p->clip_low = (float)cl / (last + 1 - first);
            p->clip_high = (float)ch / (last + 1 - first);
            if (p->kind == CARD_A) {
                card_a_bits(s, p, v, n, e, BEFORE, active);
                if (p->parity_bad && first > BEFORE + 4 * BIT) {
                    // something came before it, or its first bits do not show the swing
                    piece_t late = *p;
                    card_a_bits(s, &late, v, n, e, first, active);
                    if (late.parity_bad == 0) {
                        *p = late;
                        p->start = start + first;
                    }
                }
            }
        }
    } else if (edges == 1) {
        // a single edge: the field went off or came back
        field_edge(s, last_state > 0, start + last_at);
    } else {
        // a type B frame begins with a low of 10 bits, which is an edge of its own
        const bool sof = s->off && (start - s->off_at < 2 * JOIN);
        if (s->off && sof == false) {
            // it came back unnoticed
            s->off_last = 0;
        }
        s->off = false;
        piece_t *p = add_piece(s);
        ok = (p != NULL);
        if (ok) {
            p->kind = felica ? READER_F : (narrow >= 2 && narrow >= 4 * wide) ? READER_A : (wide && wide >= narrow) ? READER_B : OTHER;
            p->start = sof ? s->off_at : start + BEFORE;
            p->end = start + last_at;
            p->low = low;
            p->high = high;
            p->idle = idle;
            p->pauses = narrow;
            p->step = MIN(255, (p->kind == READER_A) ? step_a : (p->kind == READER_B) ? step_b : 0);
            p->pause = narrow ? (float)width * HFSIGNAL_CYCLES / narrow : 0;
            // right behind a command only a card sends
            const bool answer = s->pieces > 1 && p[-1].kind == READER_A && p->start - p[-1].end < ANSWER_SOON;
            // a field that comes or goes has a slope to one side, all ones with right parity. A card swings to both
            const bool both = 6 * MIN(high - idle, idle - low) > MAX(high - idle, idle - low);
            if (felica == false && both && after_b(s) == false && active - BEFORE >= ((answer || high < NEAR_LIMIT) ? 18 : 27) * BIT &&
                    (p->kind != READER_A || answer || high < NEAR_LIMIT)) {
                // a card, sampled where its subcarrier hardly shows? Parity tells
                card_a_bits(s, p, v, n, e, BEFORE, active);
                p->maybe = p->bits >= 18 && p->bits % 9 == 0 && p->parity_bad == 0 && p->mixed;
                if (p->maybe && (answer || p->kind != READER_A)) {
                    p->kind = CARD_A;
                    p->end = start + active;
                    last_state = 0;
                }
            }
            if (last_state > 0) {
                field_edge(s, true, start + last_at);
            }
        }
    }
    free(e);
    return ok;
}

static bool sample(hfsignal_t *s, int32_t v) {
    const double limit = MAX(5, 5 * s->noise);
    const int32_t step = abs(v - s->last);
    // within a piece the level counts no more: the slow wave of the clocks has moved it meanwhile
    const int32_t away = s->in_piece ? v - s->before[(s->now + BEFORE - 8) % BEFORE] : lround(v - s->idle);
    const bool signal = abs(away) > limit || step > limit;
    s->last = v;
    s->now++;

    if (signal) {
        s->still = 0;
        if (s->in_piece == false) {
            quiet_end(s);
            s->in_piece = true;
            s->len = 0;
            for (uint32_t i = 0; i < BEFORE; i++) {
                s->buf[s->len++] = s->before[(s->now - 1 + i) % BEFORE];
            }
        }
    } else {
        s->still++;
        if (s->in_piece == false) {
            s->idle += (v - s->idle) / 32;
            s->noise += (step - s->noise) / 1024;
        }
    }

    s->before[(s->now - 1) % BEFORE] = v;
    if (s->in_piece) {
        s->buf[s->len++] = v;
        if (s->still >= SILENCE) {
            double level = 0;
            for (uint32_t i = 0; i < BEFORE; i++) {
                level += (double)s->before[i] / BEFORE;
            }
            const bool ok = piece_end(s, level);
            s->idle = level;
            return ok;
        }
        if (s->len == PIECE_MAX) {
            // no frame is that long. The level has changed, or it is noise
            s->cut++;
            s->in_piece = false;
            s->idle = v;
        }
    } else {
        quiet_sample(s, v);
    }
    return true;
}

hfsignal_t *hfsignal_new(void) {
    hfsignal_t *s = calloc(1, sizeof(hfsignal_t));
    if (s) {
        s->buf = calloc(PIECE_MAX + 1, sizeof(int16_t));
        if (s->buf == NULL) {
            free(s);
            return NULL;
        }
    }
    return s;
}

static bool settle(hfsignal_t *s) {
    s->ready = true;
    if (s->settling == 0) {
        return true;
    }
    int32_t *sorted = calloc(s->settling, sizeof(int32_t));
    if (sorted == NULL) {
        return false;
    }
    memcpy(sorted, s->settle, s->settling * sizeof(int32_t));
    qsort(sorted, s->settling, sizeof(int32_t), cmp_int);
    s->idle = sorted[s->settling / 2];
    free(sorted);
    s->last = s->idle;
    s->noise = 0.5;
    for (uint32_t i = 0; i < BEFORE; i++) {
        s->before[i] = s->idle;
    }
    bool ok = true;
    for (uint32_t i = 0; i < s->settling && ok; i++) {
        ok = sample(s, s->settle[i]);
    }
    return ok;
}

bool hfsignal_feed(hfsignal_t *s, const int32_t *v, size_t n) {
    bool ok = true;
    for (size_t i = 0; i < n && ok; i++) {
        const int32_t x = MAX(HFSIGNAL_LOW, MIN(HFSIGNAL_HIGH, v[i]));
        if (s->ready) {
            ok = sample(s, x);
        } else {
            s->settle[s->settling++] = x;
            if (s->settling == SETTLE) {
                ok = settle(s);
            }
        }
    }
    return ok;
}

// A card sends one answer to a command. What is left of it where the subcarrier did not show is one piece again, and so are the parts
// of a type B command
static void join(hfsignal_t *s) {
    int32_t reader = 0;
    for (uint32_t i = 0; i < s->pieces; i++) {
        const piece_t *p = &s->piece[i];
        if (IS_CARD(p->kind) == false) {
            reader = MAX(reader, p->high - p->low);
        }
    }
    uint32_t k = 0;
    for (uint32_t i = 0; i < s->pieces; i++) {
        piece_t p = s->piece[i];
        piece_t *o = k ? &s->piece[k - 1] : NULL;
        const bool was_card = o && IS_CARD(o->kind);
        bool card = IS_CARD(p.kind);
        if (p.kind == READER_F && (p.high - p.low) * 3 < reader * 2) {
            card = true;
            p.kind = CARD_F;
        }
        if (card == false && p.maybe && (p.high - p.low) * 3 < reader * 2) {
            card = true;
            p.kind = CARD_A;
        }
        if (card == false && (p.high - p.low) * 3 < reader) {
            // too small for the reader
            card = true;
            p.kind = was_card ? o->kind : OTHER;
            // the edge of something else, unless it belongs to the answer before. Its level says nothing
            if (p.end - p.start < FRAGMENT) {
                if (was_card && p.start > o->end && p.start - o->end < JOIN) {
                    o->end = p.end;
                }
                continue;
            }
        }
        if (o && ((card && was_card && p.start - o->end < CARD_JOIN) ||
                  (((p.kind == READER_B && (o->kind == READER_B || o->kind == OTHER)) || (p.kind == OTHER && o->kind == READER_B)) && p.start - o->end < JOIN))) {
            const float a = o->end - o->start, b = p.end - p.start;
            if (p.kind == READER_B || o->kind == READER_B) {
                o->kind = READER_B;
            } else if (b > a) {
                o->kind = p.kind;
                o->left = p.left;
            }
            o->clip_low = (o->clip_low * a + p.clip_low * b) / MAX(a + b, 1);
            o->clip_high = (o->clip_high * a + p.clip_high * b) / MAX(a + b, 1);
            o->low = MIN(o->low, p.low);
            o->high = MAX(o->high, p.high);
            o->end = p.end;
            o->step = (o->step && p.step) ? MIN(o->step, p.step) : MAX(o->step, p.step);
            // not to be read as a whole
            o->bits = 0;
            o->parity_bad = 0;
            continue;
        }
        if (card && p.kind == OTHER) {
            continue;
        }
        s->piece[k++] = p;
    }
    s->pieces = k;

    // an answer in parts can look like the other type
    bool b = false;
    for (uint32_t i = 0; i < k; i++) {
        piece_t *p = &s->piece[i];
        if (IS_CARD(p->kind) == false && p->kind != OTHER) {
            b = p->kind == READER_B;
        } else if (b && p->kind == CARD_A) {
            p->kind = CARD_B;
            p->left = -1;
        }
    }
}

// At another sampling rate everything looks shorter or longer. The first commands are always at 106 kbit/s, where two pauses of type A
// and two edges of type B are 128 cycles apart at least
static bool wrong_rate(const hfsignal_t *s) {
    uint32_t good = 0, bad = 0;
    for (uint32_t i = 0; i < s->pieces; i++) {
        const piece_t *p = &s->piece[i];
        if (IS_CARD(p->kind)) {
            if (US(p->end - p->start) / 1000 > FRAME_MAX) {
                return true;
            }
            continue;
        }
        good += p->step >= BIT - 3 && p->step <= BIT + 4;
        bad += (p->step >= 3 && p->step <= BIT / 2 + 3) || (p->step >= 2 * BIT - 4 && p->step <= 2 * BIT + 8);
    }
    // some look right by chance, where parts of two are taken for one
    return bad >= RATE_NEEDS && bad > 3 * good;
}

bool hfsignal_end(hfsignal_t *s) {
    bool ok = s->ready || settle(s);
    // a piece that the end cuts off is not judged
    if (s->in_piece) {
        s->in_piece = false;
        s->len = 0;
    }
    quiet_end(s);
    find_beat(s);
    join(s);
    // as long as the others: the field was off there as well
    if (s->off_time.n && s->flat > 0.9 * s->off_time.min && s->flat < 1.1 * s->off_time.max) {
        stat_add(&s->off_time, s->flat);
        s->flat = 0;
    }
    return ok;
}

void hfsignal_free(hfsignal_t *s) {
    if (s) {
        free(s->buf);
        free(s->piece);
        free(s);
    }
}

//-----------------------------------------------------------------------------
// Report
//-----------------------------------------------------------------------------
static double median(double *v, uint32_t n) {
    qsort(v, n, sizeof(double), cmp_dbl);
    return n ? v[n / 2] : 0;
}

static const char *kind_name(kind_t k) {
    static const char *names[KINDS] = {"reader, type A", "reader, type B", "reader, FeliCa", "card, type A", "card, type B", "card, FeliCa", "reader, other"};
    return names[k];
}

// type A, type B, FeliCa
#define CARDS   3
static const char *card_names[CARDS] = {"Type A card", "Type B card", "FeliCa card"};

static void print_level(const char *what, int32_t low, int32_t high) {
    const bool l = low <= HFSIGNAL_LOW, h = high >= HFSIGNAL_HIGH - 1;
    PrintAndLogEx(INFO, "%s %d to %+d%s", what, low, high,
                  (l && h) ? ", " _YELLOW_("both limits") : l ? ", " _YELLOW_("lower limit") : h ? ", " _YELLOW_("upper limit") : "");
}

typedef struct {
    bool strong, weak, slow, bad;
} card_verdict_t;

static void print_card(const hfsignal_t *s, kind_t kind, double *v, card_verdict_t *verdict) {
    uint32_t n = 0, sound = 0, checked = 0, delays = 0, lefts = 0;
    int32_t low = 0, high = 0;
    for (uint32_t i = 0; i < s->pieces; i++) {
        const piece_t *p = &s->piece[i];
        if (p->kind == kind) {
            low = n ? MIN(low, p->low) : p->low;
            high = n ? MAX(high, p->high) : p->high;
            v[n++] = p->high - p->low;
            if (kind == CARD_A && p->bits >= 9) {
                checked++;
                sound += p->parity_bad == 0;
            }
        }
    }
    if (n == 0) {
        return;
    }
    const double swing = median(v, n);

    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(INFO, "--- " _CYAN_("%s") " ---", card_names[kind - CARD_A]);
    PrintAndLogEx(INFO, "Answers................ %u", n);
    PrintAndLogEx(INFO, "Swing.................. %.0f of 255 ( median, peak to peak )", swing);
    print_level("Levels................. ", low, high);

    n = 0;
    for (uint32_t i = 0; i < s->pieces; i++) {
        const piece_t *p = &s->piece[i];
        if (p->kind == kind) {
            v[n++] = 100 * MAX(p->clip_low, p->clip_high);
        }
    }
    const double clip = median(v, n);
    PrintAndLogEx(INFO, "Time at a limit........ %.0f %% of an answer", clip);

    for (uint32_t i = 0; i < s->pieces; i++) {
        const piece_t *p = &s->piece[i];
        if (p->kind == kind && p->left >= 0) {
            v[lefts++] = p->left;
        }
    }
    const double left = median(v, lefts);
    if (lefts) {
        PrintAndLogEx(INFO, "Left after a bit....... %.0f %% of the swing ( 0 is a clean recovery )", 100 * left);
    }
    if (checked) {
        PrintAndLogEx(INFO, "Parity right........... %u of %u answers", sound, checked);
    }

    for (uint32_t i = 1; i < s->pieces; i++) {
        const piece_t *p = &s->piece[i], *r = p - 1;
        if (p->kind == kind && r->kind == (kind_t)(kind - CARD_A + READER_A) && p->start > r->end) {
            v[delays++] = US(p->start - r->end);
        }
    }
    if (delays) {
        const double mid = median(v, delays);
        PrintAndLogEx(INFO, "Answers after.......... %.0f / %.0f / %.0f us ( least, median, most )", v[0], mid, v[delays - 1]);
    }

    verdict->strong = clip > 100 * CLIP_SHARE;
    verdict->weak = swing < WEAK_SWING;
    verdict->slow = lefts && left > SLOW_LEFT && verdict->weak == false;     // too few steps of the ADC to tell
    verdict->bad = checked && sound * 10 < checked * 9;
}

static void print_reader(const hfsignal_t *s, double *v) {
    uint32_t n[KINDS] = {0};
    uint32_t commands = 0;
    double width = 0;
    uint32_t widths = 0;
    int32_t low[KINDS] = {0}, high[KINDS] = {0};
    uint64_t before = 0;
    uint32_t gaps = 0;
    for (uint32_t i = 0; i < s->pieces; i++) {
        const piece_t *p = &s->piece[i];
        if (IS_CARD(p->kind)) {
            continue;
        }
        if (p->kind != OTHER) {
            low[p->kind] = n[p->kind] ? MIN(low[p->kind], p->low) : p->low;
            high[p->kind] = n[p->kind] ? MAX(high[p->kind], p->high) : p->high;
        }
        n[p->kind]++;
        if (p->kind == READER_A) {
            width += p->pause * p->pauses;
            widths += p->pauses;
        }
        if (commands++) {
            v[gaps++] = US(p->start - before) / 1000;
        }
        before = p->start;
    }
    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(INFO, "--- " _CYAN_("Reader") " ---");
    PrintAndLogEx(INFO, "Commands............... %u type A, %u type B, %u FeliCa, %u other", n[READER_A], n[READER_B], n[READER_F], n[OTHER]);
    if (n[READER_A]) {
        print_level("Type A, levels.........", low[READER_A], high[READER_A]);
        PrintAndLogEx(INFO, "Type A, pauses......... %.1f us ( %.0f cycles, %u pauses, as the ADC sees them )", width / widths / 13.56, width / widths, widths);
    }
    if (n[READER_B]) {
        print_level("Type B, levels.........", low[READER_B], high[READER_B]);
    }
    if (gaps) {
        const double mid = median(v, gaps);
        PrintAndLogEx(INFO, "Command to command..... %.1f / %.1f / %.1f ms ( least, median, most )", v[0], mid, v[gaps - 1]);
    }
    if (s->off_time.n) {
        PrintAndLogEx(INFO, "Field off.............. %u times, %.1f to %.1f ms", s->off_time.n, s->off_time.min, s->off_time.max);
        if (s->off_round.n) {
            PrintAndLogEx(INFO, "From one to the next... %.1f to %.1f ms", s->off_round.min, s->off_round.max);
        }
    } else {
        PrintAndLogEx(INFO, "Field off.............. not seen%s", (s->flat > 0) ? " after the start" : "");
    }
    if (s->flat > 0) {
        PrintAndLogEx(INFO, "Flat at the start...... %.1f ms, %s", s->flat, (s->flat > FLAT_LONG) ? "the field was off or nothing was sent" : "the field was probably off");
    }
}

void hfsignal_print(const hfsignal_t *s, bool verbose) {
    double *v = calloc(s->pieces + 1, sizeof(double));
    if (v == NULL) {
        PrintAndLogEx(WARNING, "Failed to allocate memory");
        return;
    }

    if (verbose) {
        PrintAndLogEx(INFO, " at ms    | from           | us      | levels       | bits | parity errors");
        PrintAndLogEx(INFO, "----------+----------------+---------+--------------+------+--------------");
        for (uint32_t i = 0; i < s->pieces; i++) {
            const piece_t *p = &s->piece[i];
            char bits[40] = "     |";
            if (p->kind == CARD_A) {
                snprintf(bits, sizeof(bits), "%4u | %u%s", p->bits, p->parity_bad, (p->bits % 9) ? ", not whole bytes" : "");
            }
            PrintAndLogEx(INFO, " %8.2f | %-14s | %7.0f | %4d to %+4d | %s", US(p->start) / 1000, kind_name(p->kind), US(p->end - p->start), p->low, p->high, bits);
        }
    }

    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(INFO, "%.1f ms of signal, levels from %d to %d, up is a weaker field", US(s->now) / 1000, HFSIGNAL_LOW, HFSIGNAL_HIGH);
    PrintAndLogEx(INFO, "Level in silence....... %.0f, noise %.1f", s->idle, s->noise);

    card_verdict_t card[CARDS] = {{0}};
    print_card(s, CARD_A, v, &card[0]);
    print_card(s, CARD_B, v, &card[1]);
    print_card(s, CARD_F, v, &card[2]);
    uint32_t readers = 0;
    uint32_t cards = 0;
    uint32_t pauses = 0, low_pauses = 0;
    for (uint32_t i = 0; i < s->pieces; i++) {
        const bool c = IS_CARD(s->piece[i].kind);
        cards += c;
        readers += !c;
        pauses += s->piece[i].kind == READER_A;
        low_pauses += s->piece[i].kind == READER_A && s->piece[i].high < NEAR_LIMIT;
    }
    if (readers) {
        print_reader(s, v);
    }
    free(v);

    const double ppm = s->beat * 1e6 / FC;
    const double drift = ppm * 1e-6 * 128 * (256 * 9 + 1);
    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(INFO, "--- " _CYAN_("Clock") " ---");
    if (s->beat > 0) {
        // The logarithm of what is left in both directions. The same if the longest answer moves by less than the 8 cycles from sample to sample
        const int32_t k = MIN((int32_t)lround(ppm / FIT_STEP), FITS / 2);
        const double d = s->fits ? (s->fit[FITS / 2 - k] - s->fit[FITS / 2 + k]) / s->fits : 0;
        PrintAndLogEx(INFO, "Reader against ours.... %.0f ppm%s", ppm, (d > FIT_CLEAR) ? " slower" : (d < -FIT_CLEAR) ? " faster" : ", slower or faster is not known");
        PrintAndLogEx(INFO, "In a 256 byte answer... %.0f carrier cycles", drift);
    } else {
        PrintAndLogEx(INFO, "Reader against ours.... not found, below 10 ppm or no long silence with the field on");
    }

    PrintAndLogEx(NORMAL, "");
    PrintAndLogEx(INFO, "--- " _CYAN_("Verdict") " ---");
    if (wrong_rate(s)) {
        PrintAndLogEx(WARNING, _YELLOW_("These times fit no reader at 106 kbit/s") ". `hf sniff` takes a sample every %u carrier cycles, this looks like", HFSIGNAL_CYCLES);
        PrintAndLogEx(WARNING, "another sampling rate, or like mostly frames at higher bit rates. The numbers above can be wrong, no verdict");
        return;
    }
    bool fine = true;
    for (uint8_t i = 0; i < CARDS; i++) {
        const char *name = card_names[i];
        if (card[i].strong) {
            PrintAndLogEx(WARNING, _YELLOW_("%s too strong") ", its signal is cut off. Move the antenna away from the card", name);
            fine = false;
        }
        if (card[i].weak) {
            PrintAndLogEx(WARNING, _YELLOW_("%s too weak") ". Move the antenna closer to the card", name);
            fine = false;
        }
        if (card[i].slow) {
            PrintAndLogEx(WARNING, _YELLOW_("%s recovers slowly") ", a bit runs into the next one", name);
            fine = false;
        }
        if (card[i].bad && card[i].strong == false && card[i].weak == false) {
            PrintAndLogEx(WARNING, _YELLOW_("%s: parity errors") ", from noise or two cards at once", name);
            fine = false;
        }
    }
    if (low_pauses * 2 > pauses) {
        PrintAndLogEx(WARNING, _YELLOW_("Reader is weak") ", pauses stay below the limit of the ADC. Move the antenna closer to the reader");
        fine = false;
    }
    if (drift >= CLOCK_DRIFT) {
        PrintAndLogEx(WARNING, _YELLOW_("Long answers are at risk") " from the clock difference, a sniffer has to follow it");
        fine = false;
    }
    if (readers + cards == 0) {
        PrintAndLogEx(WARNING, "No reader and no card in this recording");
    } else {
        if (cards == 0) {
            PrintAndLogEx(INFO, "No card seen");
        }
        if (fine) {
            PrintAndLogEx(SUCCESS, "Signal is " _GREEN_("fine"));
        }
    }
    if (s->cut) {
        PrintAndLogEx(INFO, "%u parts without a silence were left out", s->cut);
    }
}
