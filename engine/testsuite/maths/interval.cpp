
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Test Suite                                                            *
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

#include "maths/integer.h"
#include "maths/interval.h"

#include "testhelper.h"

using regina::Integer;
using regina::IntervalIsometries;

static void verifyOrbits(std::initializer_list<
        std::tuple<size_t, size_t, size_t, bool>> isometries, size_t orbits) {
    // Determine the smallest upper bound that we can use.
    size_t bound = 0;
    for (const auto& iso : isometries) {
        size_t rhs = std::max(std::get<0>(iso), std::get<1>(iso)) +
            std::get<2>(iso);
        if (rhs > bound)
            bound = rhs;
    }

    // Create two variants of the interval isometries: one with padding and
    // one without.
    static constexpr size_t pad = 4;
    IntervalIsometries<Integer> tight(bound), padded(bound + pad * 2);
    for (const auto& iso : isometries) {
        tight.add(std::get<0>(iso), std::get<1>(iso),
            std::get<2>(iso), std::get<3>(iso));
        padded.add(pad + std::get<0>(iso), pad + std::get<1>(iso),
            std::get<2>(iso), std::get<3>(iso));
    }

    // ... and count orbits!
    EXPECT_EQ(tight.countOrbits(), orbits);
    EXPECT_EQ(padded.countOrbits(), orbits + pad * 2);
}

TEST(IntervalIsometriesTest, basic) {
    verifyOrbits({}, 0);
    verifyOrbits({{2,2,1,true}}, 3);
    verifyOrbits({{2,2,1,false}}, 3);
    verifyOrbits({{2,7,3,true}}, 7);
    verifyOrbits({{2,4,5,true}}, 4);
}

