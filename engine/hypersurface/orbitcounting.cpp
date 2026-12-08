
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Computational Engine                                                  *
 *                                                                        *
 *  Copyright (c) 2019, Alex He                                           *
 *  For further details contact Ben Burton (bab@debian.org).              *
 *                                                                        *
 *  This program is free software: you can redistribute it and/or         *
 *  modify it under the terms of the GNU General Public License as        *
 *  published by the Free Software Foundation, either version 3 of the    *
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
#include "hypersurface/normalhypersurface.h"
#include "triangulation/dim4.h"

namespace regina {

// This file contains normal hypersurface functions that use the
// Agol-Hass-Thurston orbit counting machinery.  In all of these cases we work
// within an interval `[0,N)`, where edges of the triangulation correspond to
// subintervals, and where each normal arc _type_ gives us an isometry between
// two subintervals.

void NormalHypersurface::calculateComponents() const {
    const Triangulation<4>& tri = triangulation();

    // Identify the subinterval corresponding to each edge.
    FixedArray<Integer> edgeStart(tri.countEdges() + 1);
    Integer weight; // 0
    size_t i = 0;
    for (auto e : tri.edges()) {
        edgeStart[i] = weight;
        weight += edgeWeight(i);
        ++i;
    }
    edgeStart[i] = weight;

    // Identify the isometry corresponding to each normal arc type.
    IntervalIsometries<Integer> iso(edgeStart.back());
    i = 0;
    for (auto f : tri.triangles()) {
        for (int v = 0; v < 3; ++v) {
            // Examine the arc type on triangle f that cuts off vertex v of
            // the triangle.
            int e0 = (v == 2 ? 0 : v + 1); // (v + 1) % 3
            size_t index0 = f->edge(e0)->index();
            bool reverse0 = (f->edgeMapping(e0)[0] != v);

            int e1 = (e0 == 2 ? 0 : e0 + 1); // (v + 2) % 3
            size_t index1 = f->edge(e1)->index();
            bool reverse1 = (f->edgeMapping(e1)[0] != v);

            Integer nArcs = arcs(i, v);
            iso.add(
                reverse0 ? edgeStart[index0 + 1] - nArcs : edgeStart[index0],
                reverse1 ? edgeStart[index1 + 1] - nArcs : edgeStart[index1],
                nArcs, reverse0 == reverse1);
        }
        ++i;
    }

    components_ = iso.reduce(); // returns the total number of orbits
}

void NormalHypersurface::calculateTwoSided() const {
    // We count components of double the surface (following code very similar
    // to computeComponents() above), and then check whether this doubles the
    // number of components.

    const Triangulation<4>& tri = triangulation();

    // Identify the subinterval corresponding to each edge.
    FixedArray<Integer> edgeStart(tri.countEdges() + 1);
    Integer weight; // 0
    size_t i = 0;
    for (auto e : tri.edges()) {
        edgeStart[i] = weight;
        weight += edgeWeight(i) * 2; // double the edge weight
        ++i;
    }
    edgeStart[i] = weight;

    // Identify the isometry corresponding to each normal arc type.
    IntervalIsometries<Integer> iso(edgeStart.back());
    i = 0;
    for (auto f : tri.triangles()) {
        for (int v = 0; v < 3; ++v) {
            // Examine the arc type on triangle f that cuts off vertex v of
            // the triangle.
            int e0 = (v == 2 ? 0 : v + 1); // (v + 1) % 3
            size_t index0 = f->edge(e0)->index();
            bool reverse0 = (f->edgeMapping(e0)[0] != v);

            int e1 = (e0 == 2 ? 0 : e0 + 1); // (v + 2) % 3
            size_t index1 = f->edge(e1)->index();
            bool reverse1 = (f->edgeMapping(e1)[0] != v);

            Integer nArcs = arcs(i, v) * 2; // double the arc count
            iso.add(
                reverse0 ? edgeStart[index0 + 1] - nArcs : edgeStart[index0],
                reverse1 ? edgeStart[index1 + 1] - nArcs : edgeStart[index1],
                nArcs, reverse0 == reverse1);
        }
        ++i;
    }

    Integer componentsOfDouble = iso.reduce(); // counts orbits

    // Check the parity first (which is very cheap), before calling
    // countComponents() (which requires real work if not already cached).
    if (! (componentsOfDouble % 2).isZero())
        twoSided_ = false;
    else
        twoSided_ = (componentsOfDouble == countComponents() * 2);
}

void NormalHypersurface::calculateBoundaries() const {
    // Note: it is possible that boundaries_ already holds a value but that
    // value is -1 (indicating the existence of boundary components but
    // no knowledge of how many).  In this scenario we want to act as though
    // boundaries_ has no value at all (i.e., compute it precisely and store
    // the result).

    // Here we only consider edges and normal arc types on the boundary of the
    // triangulation.

    const Triangulation<4>& tri = triangulation();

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

    // Identify the isometry corresponding to each boundary arc type.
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

