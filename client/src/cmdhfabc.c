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
#include "pm3_cmd.h"
#include "protocols.h"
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
                  "After a FeliCa frame type A and B wait for the next polling command. Where FeliCa comes in the middle of\n"
                  "a type A or B session, `--ab` ignores it and the session goes on.\n"
                  "Use `hf abc list` to view collected data, `hf abc list -1` after a sniff with `--live`.",
                  "hf abc sniff\n"
                  "hf abc sniff --ab             -> ISO14443-A and B only\n"
                  "hf abc sniff --live           -> show the frames as they come\n"
                  "hf abc sniff --live --us -f mysniff    -> times in us, and a file that has all of it whatever happens"
                 );
    void *argtable[] = {
        arg_param_begin,
        arg_lit0("l", "live", "show the frames as they come, and keep them in the client"),
        arg_lit0("a", "all", "live: show polling commands without an answer too, not their number"),
        arg_lit0("u", "us", "live: times in microseconds"),
        arg_str0("f", "file", "<fn>", "live: write the frames to this file as they come"),
        arg_lit0(NULL, "ab", "ISO14443-A and B only, ignore FeliCa"),
        arg_param_end
    };
    CLIExecWithReturn(ctx, Cmd, argtable, true);
    sniff_live_options_t opt = {0};
    opt.on = arg_get_lit(ctx, 1);
    opt.all = arg_get_lit(ctx, 2);
    opt.us = arg_get_lit(ctx, 3);
    int fnlen = 0;
    CLIParamStrToBuf(arg_get_str(ctx, 4), (uint8_t *)opt.file, FILE_PATH_SIZE, &fnlen);
    const bool felica = (arg_get_lit(ctx, 5) == false);
    CLIParserFree(ctx);

    const bool live = opt.on;
    if (live == false && (opt.all || opt.us || fnlen)) {
        PrintAndLogEx(WARNING, "This needs `" _YELLOW_("--live") "`");
        return PM3_EINVARG;
    }
    sniff_live_state_t s;
    if (live) {
        const int res = sniff_live_start(&s, PROTO_ABC, &opt);
        if (res != PM3_SUCCESS) {
            return res;
        }
    }

    uint8_t flags = (felica ? SNIFF_14443AB_FELICA : 0) | (live ? SNIFF_14443AB_LIVE : 0);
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

static command_t CommandTable[] = {
    {"help",  CmdHelp,        AlwaysAvailable, "This help"},
    {"list",  CmdHFABCList,   AlwaysAvailable, "List ISO14443-A, B and FeliCa history"},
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
