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
# Route the whole conformance suite through the analog signal generator. For every plan x seed x analog
# condition, generate a signal, decode it with the Verilated FPGA sniffer, run the evaluator, and
# aggregate per case whether the signal path PERFORMED it (ever Pass/Fail) or only ever left it
# Not-seen / Active-test.
# `make` and ./build_viewer.sh first.
#   ./run_all_via_siggen.sh
set -e
here="$(cd "$(dirname "$0")" && pwd)"
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT; cd "$work"
J="java -cp ${VIEWER:-$here/build/viewer.jar} IdsKt"
agg=agg.txt; : > "$agg"; : > np.txt; runs=0; skipped=0
# scenario plans drive activation/EMV/blocks/errors; rate strings drive the bit-rate families
for plan in full uid4 uid7 uid10 errors random collide felica exceptions pcd_exceptions A00 A11 A22 B00 B11 C10 C20 C21 A00B00C10; do
  for seed in 1 2 3; do for cond in "0 90 0" "100 70 10" "300 50 5" "0 20 1"; do
    "$here/build/signal_gen" $seed $cond $plan >/dev/null 2>&1 || { skipped=$((skipped+1)); continue; }
    "$here/build/testbench" 1181 >/dev/null 2>/dev/null || { skipped=$((skipped+1)); continue; }
    $J sim.trace 2>/dev/null >> "$agg"; runs=$((runs+1))
  done; done
done
echo "ran $runs signal-generator traces through the FPGA sniffer + conformance suite, $skipped skipped"
awk '$2=="INPUT-14443"{next} {ids[$2]=1; if($1=="PASS"||$1=="FAIL")perf[$2]=1; if($1=="ACTIVE_ONLY")act[$2]=1} END{
  p=0;n=0; for(id in ids){ if(id in perf){p++} else {n++; if(id in act) print "  ACTIVE  "id > "np.txt"; else print "  NOTSEEN "id > "np.txt"} }
  print "PERFORMED (ever Pass/Fail): "p"  NOT PERFORMED: "n }' "$agg"
echo "--- not performed ---"; sort np.txt
