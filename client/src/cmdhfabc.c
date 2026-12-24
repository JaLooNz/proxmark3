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
#include "cmdhf14ab.h"
#include "cmdparser.h"
#include "cmdtrace.h"
#include "comms.h"
#include "ui.h"

static int CmdHelp(const char *Cmd);

static int CmdHFABCList(const char *Cmd) {
    return CmdTraceListAlias(Cmd, "hf abc", "abc -c");
}

static int CmdHFABCSniff(const char *Cmd) {
    CLIParserContext *ctx;
    CLIParserInit(&ctx, "hf abc sniff",
                  "Sniff a reader that polls for ISO14443-A, B and FeliCa, and the cards that answer it.\n"
                  "Type A and B as in `hf 14ab sniff`: the card side follows the last polling command.\n"
                  "FeliCa at 212 / 424 kbit/s, each frame on its own, from its sync code.\n"
                  "Use `hf abc list` to view collected data.",
                  "hf abc sniff\n"
                  "hf abc sniff --live     -> show the frames as they come, USB only"
                 );
    void *argtable[] = {
        arg_param_begin,
        arg_lit0("l", "live", "show the frames as they come, and keep them in the client"),
        arg_param_end
    };
    CLIExecWithReturn(ctx, Cmd, argtable, true);
    const bool live = arg_get_lit(ctx, 1);
    CLIParserFree(ctx);

    return hf_14ab_sniff(true, live, "hf abc");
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
