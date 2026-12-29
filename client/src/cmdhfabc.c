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
// Commands for ISO14443 type A, type B and FeliCa together
//-----------------------------------------------------------------------------
#include "cmdhfabc.h"

#include "cliparser.h"
#include "cmdparser.h"
#include "cmdtrace.h"
#include "comms.h"
#include "commonutil.h"
#include "fileutils.h"
#include "graph.h"
#include "hfsignal.h"
#include "pm3_cmd.h"
#include "snifflive.h"
#include "ui.h"
#include "util.h"
#include "util_posix.h"

static int CmdHelp(const char *Cmd);

static int CmdHFABCList(const char *Cmd) {
    return CmdTraceListAlias(Cmd, "hf abc", "abc -c");
}

static int CmdHFABCSniff(const char *Cmd) {
    CLIParserContext *ctx;
    CLIParserInit(&ctx, "hf abc sniff",
                  "Sniff a reader that polls for ISO14443-A, B and FeliCa, and the cards that answer it.\n"
                  "The card side follows the last polling command: REQA / WUPA / VASUP-A or REQB / WUPB / VASUP-B.\n"
                  "Nothing is recorded before the first one. FeliCa frames at 212 / 424 kbit/s are, each on its own.\n"
                  "Use `hf abc list` to view collected data, `hf abc list -1` after a sniff with `--live`.",
                  "hf abc sniff\n"
                  "hf abc sniff --live           -> show the frames as they come\n"
                  "hf abc sniff --live --us -f mysniff    -> times in us, and a file that has all of it whatever happens"
                 );
    void *argtable[] = {
        arg_param_begin,
        arg_lit0("l", "live", "show the frames as they come, and keep them in the client"),
        arg_lit0("a", "all", "live: show polling commands without an answer too, not their number"),
        arg_lit0("u", "us", "live: times in microseconds"),
        arg_str0("f", "file", "<fn>", "live: write the frames to this file as they come"),
        arg_param_end
    };
    CLIExecWithReturn(ctx, Cmd, argtable, true);
    sniff_live_options_t opt = {0};
    opt.on = arg_get_lit(ctx, 1);
    opt.all = arg_get_lit(ctx, 2);
    opt.us = arg_get_lit(ctx, 3);
    int fnlen = 0;
    CLIParamStrToBuf(arg_get_str(ctx, 4), (uint8_t *)opt.file, FILE_PATH_SIZE, &fnlen);
    CLIParserFree(ctx);

    const bool live = opt.on;
    if (live == false && (opt.all || opt.us || fnlen)) {
        PrintAndLogEx(WARNING, "This needs `" _YELLOW_("--live") "`");
        return PM3_EINVARG;
    }
    sniff_live_state_t s;
    if (live) {
        const int res = sniff_live_start(&s, &opt);
        if (res != PM3_SUCCESS) {
            return res;
        }
    }

    uint8_t flags = SNIFF_14443AB_FELICA | (live ? SNIFF_14443AB_LIVE : 0);
    PacketResponseNG resp;
    clearCommandBuffer();
    SendCommandNG(CMD_HF_ISO14443AB_SNIFF, &flags, sizeof(flags));

    PrintAndLogEx(INFO, "Press " _GREEN_("pm3 button") " or " _GREEN_("<Enter>") " to abort sniffing");

    bool stopping = false;
    bool more = false;          // lines to print
    for (;;) {
        if (IsCommunicationThreadDead()) {
            resp.status = PM3_EIO;
            break;
        }
        // live frames can come without a pause: they must not put off the lines and Enter
        if (WaitForResponseTimeoutNoExtend(CMD_HF_ISO14443AB_SNIFF, &resp, more ? 0 : (live ? 50 : 500))) {
            break;
        }
        const int res = live ? sniff_live_print(&s) : 0;
        more = (res == 1);
        if (stopping == false && (res == PM3_EMALLOC || kbd_enter_pressed())) {
            if (res == PM3_EMALLOC) {
                PrintAndLogEx(FAILED, "Out of memory");
            }
            SendCommandNG(CMD_BREAK_LOOP, NULL, 0);
            stopping = true;
        }
    }

    if (resp.status == PM3_ENOTIMPL) {
        PrintAndLogEx(FAILED, "Not supported by this device, its firmware or its FPGA image");
        return resp.status;
    }
    if (live) {
        sniff_live_end(&s, resp.status == PM3_SUCCESS, "hf abc");
    }
    if (resp.status != PM3_SUCCESS) {
        PrintAndLogEx(FAILED, "Sniffing failed ( %d )", resp.status);
        return resp.status;
    }
    if (live) {
        return PM3_SUCCESS;
    }

    PrintAndLogEx(INFO, "Done!");
    PrintAndLogEx(HINT, "Hint: Try `" _YELLOW_("hf abc list") "` to view captured tracelog");
    PrintAndLogEx(HINT, "Hint: Try `" _YELLOW_("trace save -h") "` to save tracelog for later analysing");
    return PM3_SUCCESS;
}

static int CmdHFABCSignal(const char *Cmd) {
    CLIParserContext *ctx;
    CLIParserInit(&ctx, "hf abc signal",
                  "Tells the characteristics of the reader and the card from a raw recording of `hf sniff`: levels, limits of\n"
                  "the ADC, pauses, timing, clock difference, and what is likely to go wrong in a sniff.\n"
                  "Without a file it takes the graph buffer as `hf sniff` left it. For a file made by `data save` give its name\n"
                  "here, `data load` changes the levels. Shows no contents of the frames.",
                  "hf sniff; hf abc signal\n"
                  "hf abc signal -f myrecording\n"
                  "hf abc signal -f myrecording -v   -> with a line for each frame"
                 );
    void *argtable[] = {
        arg_param_begin,
        arg_str0("f", "file", "<fn>", "recording, a .pm3 file"),
        arg_lit0("v", "verbose", "list the frames"),
        arg_param_end
    };
    CLIExecWithReturn(ctx, Cmd, argtable, true);
    int fnlen = 0;
    char filename[FILE_PATH_SIZE] = {0};
    CLIParamStrToBuf(arg_get_str(ctx, 1), (uint8_t *)filename, FILE_PATH_SIZE, &fnlen);
    const bool verbose = arg_get_lit(ctx, 2);
    CLIParserFree(ctx);

    FILE *f = NULL;
    if (fnlen) {
        char *path = NULL;
        if (searchFile(&path, TRACES_SUBDIR, filename, ".pm3", true) != PM3_SUCCESS &&
                searchFile(&path, TRACES_SUBDIR, filename, "", false) != PM3_SUCCESS) {
            return PM3_EFILE;
        }
        f = fopen(path, "r");
        if (f == NULL) {
            PrintAndLogEx(WARNING, "couldn't open `" _YELLOW_("%s") "`", path);
            free(path);
            return PM3_EFILE;
        }
        free(path);
    } else if (g_GraphTraceLen == 0) {
        PrintAndLogEx(WARNING, "Nothing in the graph buffer. Try `" _YELLOW_("hf sniff") "` or give a file");
        return PM3_ENODATA;
    }

    hfsignal_t *s = hfsignal_new();
    bool ok = (s != NULL);
    if (f) {
        int32_t block[1024];
        size_t n = 0;
        char line[80];
        while (ok && fgets(line, sizeof(line), f)) {
            block[n++] = atoi(line);
            if (n == ARRAYLEN(block)) {
                ok = hfsignal_feed(s, block, n);
                n = 0;
            }
        }
        ok = ok && hfsignal_feed(s, block, n);
        fclose(f);
    } else if (ok) {
        ok = hfsignal_feed(s, g_GraphBuffer, g_GraphTraceLen);
    }
    ok = ok && hfsignal_end(s);
    if (ok) {
        hfsignal_print(s, verbose);
    } else {
        PrintAndLogEx(WARNING, "Failed to allocate memory");
    }
    hfsignal_free(s);
    return ok ? PM3_SUCCESS : PM3_EMALLOC;
}

static command_t CommandTable[] = {
    {"help",  CmdHelp,        AlwaysAvailable, "This help"},
    {"list",  CmdHFABCList,   AlwaysAvailable, "List ISO14443-A, B and FeliCa history"},
    {"signal", CmdHFABCSignal, AlwaysAvailable, "Reader and card characteristics from a raw recording"},
    {"sniff", CmdHFABCSniff,  IfPm5,           "Eavesdrop ISO14443-A, B and FeliCa"},
    {NULL, NULL, NULL, NULL}
};

static int CmdHelp(const char *Cmd) {
    (void)Cmd; // Cmd is not used so far
    CmdsHelp(CommandTable);
    return PM3_SUCCESS;
}

int CmdHFABC(const char *Cmd) {
    clearCommandBuffer();
    return CmdsParse(CommandTable, Cmd);
}
