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
// The frames of a trace as the viewer decodes them: type, R reader or C card, bytes
import proxview.core.trace.*
import java.io.File
fun main(a: Array<String>) {
    val dec = FrameDecoder()
    for (f in TraceParser().parse(File(a[0]).readBytes()).map(dec::decode)) {
        val dir = if (f.response) 'C' else 'R'
        println("${f.type.letter} $dir " + f.data.joinToString(" ") { "%02X".format(it) })
    }
}
