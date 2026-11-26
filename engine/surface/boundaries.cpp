
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Computational Engine                                                  *
 *                                                                        *
 *  Copyright (c) 2019, Alex He                                           *
 *  For further details contact Ben Burton (bab@debian.org).              *
 *                                                                        *
 *  This program is free software; you can redistribute it and/or         *
 *  modify it under the terms of the GNU General Public License as        *
 *  published by the Free Software Foundation; either version 2 of the    *
 *  License, or (at your option) any later version.                       *
 *                                                                        *
 *  As an exception, when this program is distributed through (i) the     *
 *  App Store by Apple Inc.; (ii) the Mac App Store by Apple Inc.; or     *
 *  (iii) Google Play by Google Inc., then that store may impose any      *
 *  digital rights management, device limits and/or redistribution        *
 *  restrictions that are required by its terms of service.               *
 *                                                                        *
 *  This program is distributed in the hope that it will be useful, but   *
 *  WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU     *
 *  General Public License for more details.                              *
 *                                                                        *
 *  You should have received a copy of the GNU General Public License     *
 *  along with this program. If not, see <https://www.gnu.org/licenses/>. *
 *                                                                        *
 **************************************************************************/

#include <map>
#include <set>
#include "maths/interval.h"
#include "surface/normalsurface.h"
#include "triangulation/dim3.h"

namespace regina {

void NormalSurface::calculateBoundaries() const {
    // Here we use the Agol-Hass-Thurston orbit counting machinery.
    // We work within an interval `[0,N)`, where N is the total weight of this
    // surface on the triangulation boundary.  Each boundary edge corresponds
    // to a subinterval of `[0,N)`, and each boundary arc _type_ gives us an
    // isometry between two subintervals.

    const Triangulation<3>& tri = triangulation();

    // Identify the subinterval corresponding to each boundary edge.
    FixedArray<Integer> edgeStart(tri.countEdges() + 1);
    Integer weight; // 0
    size_t i = 0;
    for (auto e : tri.edges()) {
        edgeStart[i] = weight;
        if (e->isBoundary())
            weight += edgeWeight(i);
        ++i;
    }
    edgeStart[i] = weight;

    // Identify the isometries corresponding to boundary arc types.
    IntervalIsometries<Integer> iso(edgeStart.back());
    for (auto f : tri.triangles()) {
        if (! f->isBoundary())
            continue;

        for (int v = 0; v < 3; ++v) {
            // Examine the arc type on triangle f that cuts off vertex v of
            // the triangle.
            int e0 = (v == 2 ? 0 : v + 1); // (v + 1) % 3
            size_t index0 = f->edge(e0)->index();
            bool reverse0 = (f->edgeMapping(e0)[0] != v);

            int e1 = (e0 == 2 ? 0 : e0 + 1); // (v + 2) % 3
            size_t index1 = f->edge(e1)->index();
            bool reverse1 = (f->edgeMapping(e1)[0] != v);

            Integer nArcs = arcs(f->index(), v);
            iso.add(
                reverse0 ? edgeStart[index0 + 1] - nArcs : edgeStart[index0],
                reverse1 ? edgeStart[index1 + 1] - nArcs : edgeStart[index1],
                nArcs, reverse0 == reverse1);
        }
    }

    boundaries_ = iso.reduce(); // returns the total number of orbits
}

} // namespace regina

