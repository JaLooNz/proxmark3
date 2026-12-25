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
# Run the FPGA simulation (Verilated combined A+B sniffer) for a scripted exchange
# and write a .trace file. Open it in ProxView and look at the Tests tab to run the
# ISO/IEC 10373-6 and EMVCo digital conformance tests on FPGA-decoded frames.
#
#   ./make_trace.sh <plan> [out.trace] [seed] [ppm] [card_level] [noise]
#   plans: see README.md. The field file goes next to the trace
set -e
here="$(cd "$(dirname "$0")" && pwd)"
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT
plan="${1:-full}"; out="${2:-fpga-$plan.trace}"
seed="${3:-1}"; ppm="${4:-0}"; level="${5:-80}"; noise="${6:-10}"
( cd "$work" && "$here/build/signal_gen" "$seed" "$ppm" "$level" "$noise" "$plan" >/dev/null )
( cd "$work" && "$here/build/testbench" 1181 >/dev/null )
cp "$work/sim.trace" "$out"; cp "$work/sim.field" "${out%.*}.field"
echo "wrote $out ($(wc -c <"$out") bytes) from FPGA simulation of plan '$plan'"
