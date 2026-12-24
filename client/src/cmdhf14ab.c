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
// High frequency commands for ISO14443-A and B together
//-----------------------------------------------------------------------------
#include "cmdhf14ab.h"

#include "cliparser.h"
#include "cmdparser.h"
#include "cmdtrace.h"
#include "comms.h"
#include "protocols.h"
#include "snifflive.h"
#include "pm3_cmd.h"
#include "ui.h"
#include "util_posix.h"
#include "util.h"

static int CmdHelp(const char *Cmd);

static int CmdHF14ABList(const char *Cmd) {
    return CmdTraceListAlias(Cmd, "hf 14ab", "14ab -c");
}

int hf_14ab_sniff(bool felica, bool live, const char *group) {
    uint8_t flags = (felica ? SNIFF_14443AB_FELICA : 0) | (live ? SNIFF_14443AB_LIVE : 0);
    PacketResponseNG resp;
    clearCommandBuffer();
    SendCommandNG(CMD_HF_ISO14443AB_SNIFF, &flags, sizeof(flags));

    PrintAndLogEx(INFO, "Press " _GREEN_("pm3 button") " or " _GREEN_("<Enter>") " to abort sniffing");

    sniff_live_state_t s;
    if (live) {
        sniff_live_start(&s, felica ? PROTO_ABC : PROTO_14443AB);
    }

    bool stopping = false;
    bool more = false;          // lines to print
    for (;;) {
        if (IsCommunicationThreadDead()) {
            resp.status = PM3_EIO;
            break;
        }
        if (WaitForResponseTimeoutW(CMD_HF_ISO14443AB_SNIFF, &resp, more ? 0 : (live ? 50 : 500), false)) {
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
        sniff_live_end(&s, resp.status == PM3_SUCCESS, group);
    }
    if (resp.status != PM3_SUCCESS) {
        PrintAndLogEx(FAILED, "Sniffing failed ( %d )", resp.status);
        return resp.status;
    }
    if (live) {
        return PM3_SUCCESS;
    }

    PrintAndLogEx(INFO, "Done!");
    PrintAndLogEx(HINT, "Hint: Try `" _YELLOW_("%s list") "` to view captured tracelog", group);
    PrintAndLogEx(HINT, "Hint: Try `" _YELLOW_("trace save -h") "` to save tracelog for later analysing");
    return PM3_SUCCESS;
}

static int CmdHF14ABSniff(const char *Cmd) {
    CLIParserContext *ctx;
    CLIParserInit(&ctx, "hf 14ab sniff",
                  "Sniff a reader that polls for ISO14443-A and B, and the cards that answer it.\n"
                  "The card side follows the last polling command: REQA / WUPA / VASUP-A or\n"
                  "REQB / WUPB / VASUP-B. Nothing is recorded before the first one.\n"
                  "Use `hf 14ab list` to view collected data.",
                  "hf 14ab sniff\n"
                  "hf 14ab sniff --live     -> show the frames as they come, USB only"
                 );
    void *argtable[] = {
        arg_param_begin,
        arg_lit0("l", "live", "show the frames as they come, and keep them in the client"),
        arg_param_end
    };
    CLIExecWithReturn(ctx, Cmd, argtable, true);
    const bool live = arg_get_lit(ctx, 1);
    CLIParserFree(ctx);

    return hf_14ab_sniff(false, live, "hf 14ab");
}

static command_t CommandTable[] = {
    {"help",  CmdHelp,         AlwaysAvailable, "This help"},
    {"list",  CmdHF14ABList,   AlwaysAvailable, "List ISO14443-A and B history"},
    {"sniff", CmdHF14ABSniff,  IfPm5,           "Eavesdrop ISO14443-A and B"},
    {NULL, NULL, NULL, NULL}
};

static int CmdHelp(const char *Cmd) {
    (void)Cmd; // Cmd is not used so far
    CmdsHelp(CommandTable);
    return PM3_SUCCESS;
}

int CmdHF14AB(const char *Cmd) {
    clearCommandBuffer();
    return CmdsParse(CommandTable, Cmd);
}
