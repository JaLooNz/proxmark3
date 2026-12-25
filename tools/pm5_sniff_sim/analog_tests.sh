#!/usr/bin/env bash
# -----------------------------------------------------------------------------
# Copyright (C) Proxmark3 contributors. See AUTHORS.md for details.
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# See LICENSE.txt for the text of the license.
# -----------------------------------------------------------------------------
# Analog test suite, driven by the analog signal generator. ISO/IEC 10373-6 and the
# EMVCo L1 analog tests measure a card's or reader's analog signal (carrier frequency,
# load-modulation amplitude, noise immunity). A sniffer cannot measure those from a
# protocol trace, so instead we drive the Verilated FPGA sniffer with signals at the
# edges of the analog envelope and check that every frame still decodes without error.
#
# `make` first.
#   ./analog_tests.sh [plan] [seed]
set -e
here="$(cd "$(dirname "$0")" && pwd)"
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT; cd "$work"
plan="${1:-full}"; seed="${2:-1}"
run() { # ppm level noise -> decoded frame bytes (no timing), on stdout
  "$here/build/signal_gen" "$seed" "$1" "$2" "$3" "$plan" >/dev/null 2>&1
  "$here/build/testbench" 1181 2>/dev/null | grep -E '^[ABC] [RC]'
}
# what was sent, not what a clean signal decodes to: that can miss frames as well
run 0 90 0 >/dev/null; ref="$(cat expect.txt)"; refn=$(printf '%s\n' "$ref" | grep -c .)
echo "Reference: plan '$plan', $refn frames sent"
echo
printf "%-42s %-14s %s\n" "Analog test (requirement)" "Condition" "Result"
printf "%-42s %-14s %s\n" "-----------------------------------------" "-------------" "------"
pass=0; fail=0
check() { # name condition ppm level noise
  local out; out="$(run $3 $4 $5)"
  if [ "$out" = "$ref" ]; then printf "%-42s %-14s %s\n" "$1" "$2" "PASS (all $refn frames intact)"; pass=$((pass+1))
  else local n; n=$(printf '%s\n' "$out" | grep -c .); printf "%-42s %-14s %s\n" "$1" "$2" "FAIL ($n/$refn frames, bits changed)"; fail=$((fail+1)); fi
}
check "Nominal"                             "0 ppm, 90"  0 90 0
# carrier frequency offset (ISO/IEC 14443-2: fc = 13.56 MHz within tolerance)
check "Carrier frequency offset tolerance" "-500 ppm" -500 90 0
check "Carrier frequency offset tolerance" "+500 ppm"  500 90 0
check "Carrier frequency offset tolerance" "+1000 ppm" 1000 90 0
# load-modulation / card signal amplitude (ISO/IEC 14443-2 PICC load modulation)
check "Load-modulation amplitude, reduced"  "level 50"   0 50 0
check "Load-modulation amplitude, minimum"  "level 25"   0 25 0
check "Load-modulation amplitude, weak"     "level 12"   0 12 0
# noise immunity
check "Noise immunity"                      "noise 20"   0 90 20
check "Noise immunity"                      "noise 40"   0 90 40
# combined (drift + weak + noise)
check "Combined analog margin"              "worst case" 300 40 20
echo
echo "Analog suite: $pass passed, $fail failed (a fail means the sniffer could no longer read every frame at that analog condition)"
