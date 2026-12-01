
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Computational Engine                                                  *
 *                                                                        *
 *  Copyright (c) 1999-2026, Ben Burton                                   *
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

#include <queue>
#include "surface/disc.h"
#include "surface/normalsurface.h"

namespace regina {

std::vector<NormalSurface> NormalSurface::components() const try {
    // Note: The DiscSetSurfaceData constructor could throw an IntegerOverflow
    // exception (which we must convert to an UnsolvedCase exception).

    if (components_.has_value() && *components_ <= 1) {
        // We already know that either the surface is empty or it is a
        // single connected component.
        if (components_->isZero())
            return {};
        else
            return { *this };
    }

    // Shamelessly copied from my orientation/two-sidedness code from
    // years earlier.  Some day I will need to make a generic structure
    // for a depth-first search over normal discs.  Not today.

    // If the precondition (compactness) does not hold, things will get
    // nasty (read: infinite).
    if (! isCompact())
        return {};

    // The components structure stores an integer alongside each disc;
    // that integer will be the ID of its connected component, or -1 if
    // this is unknown.  Components are numbered from 0 upwards.
    DiscSetSurfaceData<ssize_t> components(*this, -1);
        // Stores the component ID for each disc.
    std::queue<DiscSpec> discQueue;
        // A queue of discs whose component IDs must be propagated.
    auto it = components.begin();
        // Runs through the discs whose component IDs might not have yet
        // been determined.
    DiscSpec use;
        // The disc that currently holds our interest.

    int nGluingArcs;     // The number of arcs on the current disc to
                         //     which an adjacent disc might may be glued.
    Perm<4> arc[8];      // Holds each gluing arc for the current disc.

    ssize_t compID = 0;  // The current working component ID.

    while (true) {
        // If there's no discs to propagate from, choose the next
        // one without a component label.
        while (discQueue.empty() && it) {
            if (components.data(*it) == -1) {
                components.data(*it) = compID++;
                discQueue.push(*it);
            }
            ++it;
        }
        if (discQueue.empty())
            break;

        // At the head of the queue is the next already-labelled disc
        // whose component ID must be propagated.
        use = discQueue.front();
        discQueue.pop();

        // Determine along which arcs we may glue other discs.
        if (use.type < 4) {
            // Current disc is a triangle.
            nGluingArcs = 3;
            for (int i = 0; i < 3; i++)
                arc[i] = regina::triDiscArcs[use.type][i];
        } else if (use.type < 7) {
            // Current disc is a quad.
            nGluingArcs = 4;
            for (int i = 0; i < 4; i++)
                arc[i] = regina::quadDiscArcs[use.type - 4][i];
        } else {
            // Current disc is an octagon.
            nGluingArcs = 8;
            for (int i = 0; i < 8; i++)
                arc[i] = regina::octDiscArcs[use.type - 7][i];
        }

        // Process any discs that might be adjacent to each of these
        // gluing arcs.
        for (int i = 0; i < nGluingArcs; ++i) {
            // Establish which is the adjacent disc.
            auto adjDisc = components.adjacentDisc(use, arc[i]);
            if (! adjDisc)
                continue;

            // There is actually a disc glued along this arc.
            // Propagate the component ID.

            if (components.data(adjDisc->first) == -1) {
                components.data(adjDisc->first) = components.data(use);
                discQueue.push(adjDisc->first);
            }
        }
    }

    // Were there any discs at all?
    if (compID == 0) {
        components_ = 0;
        return {};
    }

    // Create the set of normal surfaces!
    // Note that all vectors are automagically initialised to zero.
    std::vector<NormalSurface> dest;
    std::vector<Vector<LargeInteger>> ans;
    ans.reserve(compID);

    if (couldBeAlmostNormal()) {
        size_t size = 10 * triangulation_->size();

        for (ssize_t i = 0; i < compID; ++i)
            ans.emplace_back(size);

        for (const auto& disc : components)
            ++ans[components.data(disc)][10 * disc.tetIndex + disc.type];

        for (ssize_t i = 0; i < compID; ++i)
            dest.emplace_back(triangulation_, NormalCoords::AlmostNormal,
                ans[i]);
    } else {
        size_t size = 7 * triangulation_->size();

        for (ssize_t i = 0; i < compID; ++i)
            ans.emplace_back(size);

        for (const auto& disc : components)
            ++ans[components.data(disc)][7 * disc.tetIndex + disc.type];

        for (ssize_t i = 0; i < compID; ++i)
            dest.emplace_back(triangulation_, NormalCoords::Standard, ans[i]);
    }

    if (! components_.has_value())
        components_ = compID;
    return dest;
} catch (const IntegerOverflow&) {
    throw UnsolvedCase("This surface has too many normal discs "
        "for this computation to proceed");
}

bool NormalSurface::disjoint(const NormalSurface& other) const {
    // Note: This calls components(), which could throw an UnsolvedCase
    // exception.

    // Some sanity tests before we begin.
    // These should all pass if the user has adhered to the preconditions.
    if (! (isCompact() && other.isCompact()))
        return false;
    if (! (isConnected() && other.isConnected()))
        return false;

    // Begin with a local compatibility test.
    if (! locallyCompatible(other))
        return false;

    // Now we know that the sum of both surfaces is an embedded surface.
    // Form the sum, pull it apart into connected components, and see
    // whether we get our original two surfaces back.
    //
    // Note: components() may return surfaces that use
    // different vector encodings, but equality testing can handle this.
    std::vector<NormalSurface> bits = ((*this) + other).components();
    return (bits.size() == 2 && ((*this) == bits[0] || (*this) == bits[1]));
}

} // namespace regina

