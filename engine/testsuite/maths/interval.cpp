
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

#if 0 // Reinstate this if we ever need it
using Isometry = std::tuple<size_t, size_t, size_t, bool>;

static void verifyOrbits(std::initializer_list<Isometry> isometries,
        size_t orbits) {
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
#endif

TEST(IntervalIsometriesTest, noIsometries) {
    for (size_t n = 0; n < 10; ++n) {
        IntervalIsometries<Integer> set(n);
        EXPECT_EQ(set.countOrbits(), n);
    }
}

TEST(IntervalIsometriesTest, singleIdentity) {
    for (size_t pad = 0; pad < 3; ++pad)
        for (size_t len = 1; len < 6; ++len) {
            IntervalIsometries<Integer> a(len + 2 * pad);
            a.add(pad, pad, len, true);
            EXPECT_EQ(a.countOrbits(), len + 2 * pad);
        }
}

TEST(IntervalIsometriesTest, singleReflection) {
    for (size_t pad = 0; pad < 3; ++pad)
        for (size_t len = 1; len < 6; ++len) {
            IntervalIsometries<Integer> a(len + 2 * pad);
            a.add(pad, pad, len, false);
            EXPECT_EQ(a.countOrbits(), (len + 1) / 2 + 2 * pad);
        }
}

TEST(IntervalIsometriesTest, singleOverlap) {
    for (size_t pad = 0; pad < 3; ++pad)
        for (size_t len = 1; len < 6; ++len)
            for (size_t shift = 1; shift < len; ++shift) {
                {
                    IntervalIsometries<Integer> a(len + shift + 2 * pad);
                    IntervalIsometries<Integer> b(len + shift + 2 * pad);
                    a.add(pad, pad + shift, len, true);
                    b.add(pad + shift, pad, len, true);
                    EXPECT_EQ(a.countOrbits(), shift + 2 * pad);
                    EXPECT_EQ(b.countOrbits(), shift + 2 * pad);
                }
                {
                    size_t overlap = len - shift;
                    IntervalIsometries<Integer> a(len + shift + 2 * pad);
                    IntervalIsometries<Integer> b(len + shift + 2 * pad);
                    a.add(pad, pad + shift, len, false);
                    b.add(pad + shift, pad, len, false);
                    EXPECT_EQ(a.countOrbits(), len - (overlap / 2) + 2 * pad);
                    EXPECT_EQ(b.countOrbits(), len - (overlap / 2) + 2 * pad);
                }
            }
}

TEST(IntervalIsometriesTest, singleDisjoint) {
    for (size_t pad = 0; pad < 3; ++pad)
        for (size_t len = 1; len < 6; ++len)
            for (size_t gap = 0; gap < 5; ++gap) {
                {
                    IntervalIsometries<Integer> a(2 * len + gap + 2 * pad);
                    IntervalIsometries<Integer> b(2 * len + gap + 2 * pad);
                    a.add(pad, pad + len + gap, len, true);
                    b.add(pad + len + gap, pad, len, true);
                    EXPECT_EQ(a.countOrbits(), len + gap + 2 * pad);
                    EXPECT_EQ(b.countOrbits(), len + gap + 2 * pad);
                }
                {
                    IntervalIsometries<Integer> a(2 * len + gap + 2 * pad);
                    IntervalIsometries<Integer> b(2 * len + gap + 2 * pad);
                    a.add(pad, pad + len + gap, len, false);
                    b.add(pad + len + gap, pad, len, false);
                    EXPECT_EQ(a.countOrbits(), len + gap + 2 * pad);
                    EXPECT_EQ(b.countOrbits(), len + gap + 2 * pad);
                }
            }
}

