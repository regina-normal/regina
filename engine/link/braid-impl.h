
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Computational Engine                                                  *
 *                                                                        *
 *  Copyright (c) 2025, Alex He                                           *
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

/*! \file link/braid-impl.h
 *  \brief Contains implementation details for parsing braid words.
 *
 *  This file is automatically included from link.h; there is no need for end
 *  users to include it explicitly.
 */

#ifndef __REGINA_BRAID_IMPL_H
#ifndef __DOXYGEN
#define __REGINA_BRAID_IMPL_H
#endif

#include <cstdlib>  // For std::abs

namespace regina {

template <std::random_access_iterator Iterator>
requires SignedCppInteger<std::iter_value_t<Iterator>>
Link Link::fromBraid(Iterator begin, Iterator end) {
    using InputInt = std::iter_value_t<Iterator>;

    size_t numCross = end - begin;
    if (numCross == 0) {
        return { 1 };   // Zero-crossing unknot.
    }

    // Make a first pass through the braid word to figure out the total number
    // of "rows" (we use "rows" to avoid a clash of terminology with "strands"
    // of the link diagram).
    size_t iCross;
    size_t upperRow;
    size_t numRows = 0;
    InputInt s;
    for (iCross = 0; iCross < numCross; ++iCross) {
        s = begin[iCross];
        if (s == 0) {
            throw InvalidArgument("fromBraid(): braid word contains 0");
        }
        upperRow = static_cast<size_t>( std::abs(s) );
        if (upperRow >= numRows) {
            numRows = upperRow + 1;
        }
    }

    // We use rowPerm to track an evolving permutation of the rows as we pass
    // through the braid from left to right. Thus, at the end, rowPerm[r] will
    // give the final row index on the right that is reached by the strand
    // that started at row r on the left.
    FixedArray<size_t> rowPerm(numRows);
    size_t row;
    for (row = 0; row < numRows; ++row) {
        rowPerm[row] = row;
    }

    // We also have arrays to track strands of the link diagram.
    // Specifically, in each row we track:
    //  --- the leftmost strand
    //  --- the previous strand that we encountered in our left-to-right
    //      traversal of the braid
    // At the end, the "previous strands" will just be the rightmost strands.
    //
    // Note that all the StrandRefs are default initialised to a null
    // reference.
    FixedArray<StrandRef> leftmostStrand(numRows);
    FixedArray<StrandRef> previousStrand(numRows);

    // Make a second pass through the braid word to actually build the link.
    Link ans;
    for (iCross = 0; iCross < numCross; ++iCross) {
        s = begin[iCross];
        upperRow = static_cast<size_t>( std::abs(s) );

        // We have a new crossing that exchanges upperRow and upperRow - 1.
        //
        // If any of the leftmost and previous strands at upperRow and
        // upperRow - 1 are still null, then we will set these to non-null
        // StrandRefs below. This will ensure, in particular, that once we
        // have finished traversing the braid, previousStrand[r] is null if
        // and only if row r is never involved in any crossings at all.
        std::swap( rowPerm[upperRow], rowPerm[upperRow - 1] );
        Crossing* crossing = new Crossing;
        ans.crossings_.push_back(crossing);
        size_t overRow, underRow;
        if (s > 0) {
            // Positive crossing.
            //  ___   ___
            //     \ /
            //      \
            //  ___/ \___
            //
            crossing->sign_ = 1;
            overRow = upperRow;
            underRow = upperRow - 1;
        } else {
            // Negative crossing.
            //  ___   ___
            //     \ /
            //      /
            //  ___/ \___
            //
            crossing->sign_ = -1;
            overRow = upperRow - 1;
            underRow = upperRow;
        }

        // The overstrand either:
        //  --> joins up with the previous strand in overRow; or
        //  --> there is no previous strand, which means that the overstrand
        //      is the leftmost strand in overRow.
        if (previousStrand[overRow]) {
            ans.join( previousStrand[overRow], crossing->over() );
        } else {
            leftmostStrand[overRow] = crossing->over();
        }

        // The understrand either:
        //  --> joins up with the previous strand in underRow; or
        //  --> there is no previous strand, which means that the understrand
        //      is the leftmost strand in underRow.
        if (previousStrand[underRow]) {
            ans.join( previousStrand[underRow], crossing->under() );
        } else {
            leftmostStrand[underRow] = crossing->under();
        }

        // Update the previous strands in preparation for traversing the
        // crossings to the right of this one.
        previousStrand[underRow] = crossing->over();
        previousStrand[overRow] = crossing->under();
    }

    // At this point, we have effectively built the braid, but haven't done
    // the closure yet.
    FixedArray<bool> needsTraversal(numRows, true);
    for (row = 0; row < numRows; ++row) {
        if (previousStrand[row]) {
            // Close up this row.
            ans.join( previousStrand[row], leftmostStrand[row] );

            // In a moment, we will need to traverse the leftmost strand of
            // this row to find all the components of the link with at least
            // one crossing.
        } else {
            // This row isn't involved in any crossings at all, so it simply
            // forms a zero-crossing unknotted component of the link.
            ans.components_.emplace_back();
            needsTraversal[row] = false;
        }
    }

    // All that remains is to find all the components (with at least one
    // crossing). Note that cycles of rowPerm correspond to components of the
    // closed braid.
    for (row = 0; row < numRows; ++row) {
        if (needsTraversal[row]) {
            ans.components_.push_back( leftmostStrand[row] );

            // We do not need to traverse any other leftmost strands that
            // belong to this component.
            size_t currentRow = rowPerm[row];
            while (currentRow != row) {
                needsTraversal[currentRow] = false;
                currentRow = rowPerm[currentRow];
            }
        }
        // We could set needsTraversal[row] = false now, but there is no point
        // since we will never come back to this row again.
    }
    return ans;
}

}   // namespace regina

#endif

