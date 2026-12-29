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

#include "cmdhf14ab.h"
#include "cliparser.h"
#include "cmdparser.h"
#include "cmdtrace.h"
#include "comms.h"
#include "commonutil.h"
#include "fileutils.h"
#include "graph.h"
#include "hfsignal.h"
#include "ui.h"

static int CmdHelp(const char *Cmd);

static int CmdHFABCList(const char *Cmd) {
    return CmdTraceListAlias(Cmd, "hf abc", "abc -c");
}

static int CmdHFABCSniff(const char *Cmd) {
    return hf_14ab_sniff(Cmd, true, "hf abc");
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
