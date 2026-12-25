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
# Cross-check: the ProxView Kotlin frame decoder must agree, frame for frame, with the firmware's
# C decoder, over traces the Verilated FPGA sniffer produces. The FPGA sim prints the C decoder's
# frames to stdout and writes the same session to sim.trace; we decode sim.trace with the app and diff.
#
# `make` and ./build_viewer.sh first.
#   ./decoder_crosscheck.sh
set -e
here="$(cd "$(dirname "$0")" && pwd)"
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT; cd "$work"
J="java -cp ${VIEWER:-$here/build/viewer.jar} FmtKt"
total=0; match=0; mism=0
for plan in full uid7 errors collide C10 A00B00C10; do for seed in 1 2 3 7; do for cond in "0 90 0" "100 70 10" "300 50 5"; do
  "$here/build/signal_gen" $seed $cond $plan >/dev/null 2>&1 || continue
  "$here/build/testbench" 1181 >cdec.txt 2>/dev/null
  grep -E '^[ABC] [RC]' cdec.txt | sed 's/  */ /g' > c.txt
  $J sim.trace 2>/dev/null | sed 's/  */ /g; s/^F /C /' > k.txt  # app labels FeliCa F, firmware C
  total=$((total+1))
  if diff -q c.txt k.txt >/dev/null; then match=$((match+1)); else mism=$((mism+1)); echo "  differs: signal_gen $seed $cond $plan"; fi
done; done; done
echo "runs=$total  exact-match=$match  mismatch=$mism"
