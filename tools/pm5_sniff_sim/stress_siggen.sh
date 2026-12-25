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
# Signal-level stress test: drive the randomised plan through the whole pipeline (generator -> FPGA
# sniffer -> frame decoder -> conformance evaluator) over many seeds and analog conditions, and check
# the handling stays robust: every stage exits cleanly and the evaluator returns a complete, valid
# verdict set with no exception. A hardening harness for "stress test the handling".
# `make` and ./build_viewer.sh first.
#   ./stress_siggen.sh [iterations] [plan]
set -u
here="$(cd "$(dirname "$0")" && pwd)"
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT; cd "$work"
J="java -cp ${VIEWER:-$here/build/viewer.jar} IdsKt"
N="${1:-150}"; plan="${2:-random}"
# the cases every capture lists. Those of FeliCa and the exceptions come and go with the frames
always() { cut -d' ' -f2 | grep -vE '^(FELICA|EXC)-' | sort; }
"$here/build/signal_gen" 1 20 90 1 "$plan" >/dev/null && "$here/build/testbench" 1181 >/dev/null 2>&1
want="$($J sim.trace | always)"; wantn=$(printf '%s\n' "$want" | grep -c .)
[ "$wantn" -gt 1 ] || { echo "no verdicts for a clean signal"; exit 1; }
VALID="PASS FAIL NOT_OBSERVED ACTIVE_ONLY"
genfail=0; fpgafail=0; evalfail=0; badcount=0; badverdict=0; ok=0; foreign=0
for i in $(seq 1 "$N"); do
  seed=$((RANDOM))
  ppm=$(( (RANDOM % 1201) - 600 )); level=$(( (RANDOM % 90) + 10 )); noise=$(( RANDOM % 30 ))
  if ! "$here/build/signal_gen" "$seed" "$ppm" "$level" "$noise" "$plan" >/dev/null 2>&1; then genfail=$((genfail+1)); continue; fi
  if ! "$here/build/testbench" 1181 >/dev/null 2>/dev/null; then fpgafail=$((fpgafail+1)); continue; fi
  out="$($J sim.trace 2>stress_err.txt)"; rc=$?
  if [ $rc -ne 0 ] || grep -qv '^Picked up ' stress_err.txt; then evalfail=$((evalfail+1)); continue; fi
  # hardly a frame left: the viewer then says that this is no such capture
  if [ "$out" = "NOT_OBSERVED INPUT-14443 BOTH" ]; then foreign=$((foreign+1)); continue; fi
  if [ "$(printf '%s\n' "$out" | always)" != "$want" ]; then
    n=$(printf '%s\n' "$out" | always | grep -c .); badcount=$((badcount+1))
    echo "  iter $i: signal_gen $seed $ppm $level $noise $plan: $n verdicts (expected $wantn)"; continue
  fi
  if printf '%s\n' "$out" | awk -v v="$VALID" 'BEGIN{split(v,a," ");for(k in a)ok[a[k]]=1} {if(!($1 in ok))exit 1}'; then :; else badverdict=$((badverdict+1)); continue; fi
  ok=$((ok+1))
done
echo "iterations=$N  cases=$wantn  clean=$ok  unreadable=$foreign  gen_fail=$genfail  fpga_fail=$fpgafail  eval_exception=$evalfail  wrong_count=$badcount  invalid_verdict=$badverdict"
