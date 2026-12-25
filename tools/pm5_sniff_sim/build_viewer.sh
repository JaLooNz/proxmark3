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
# Compiles the core of the viewer with viewer/*.kt into build/viewer.jar, for the scripts that need its
# decoder and its conformance tests.
#
#   ./build_viewer.sh <checkout of the viewer>
#
# KOTLINC   the compiler, `kotlinc` in the PATH else
# CLASSPATH has to have kotlinx-coroutines-core-jvm.jar
set -e
here="$(cd "$(dirname "$0")" && pwd)"
core="${1:?usage: $0 <checkout of the viewer>}/core/src/commonMain/kotlin"
mkdir -p "$here/build"
"${KOTLINC:-kotlinc}" -nowarn -include-runtime ${CLASSPATH:+-cp "$CLASSPATH"} -d "$here/build/viewer.jar" "$core" "$here"/viewer/*.kt
echo "wrote $here/build/viewer.jar"
