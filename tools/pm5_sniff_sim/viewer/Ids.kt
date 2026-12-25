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
// A line per case of the conformance tests over a trace: verdict, id, whom it tests
import proxview.core.conformance.*
import proxview.core.live.CaptureModel
import proxview.core.log.FieldFile
import java.io.File
fun main(a: Array<String>) {
    val m = CaptureModel()
    val ff = File(FieldFile.nameFor(a[0]))        // sim.field next to sim.trace
    if (ff.exists()) m.loadField(FieldFile.read(ff.readBytes()))
    m.add(File(a[0]).readBytes())
    m.finish()
    for (r in Conformance.evaluate(m)) println("${r.verdict.name} ${r.id} ${r.actor.name}")
}
