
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

template <regina::AnyInteger T>
class IntervalIsometriesTest : public testing::Test {
};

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
    EXPECT_EQ(tight.naiveOrbits(), orbits);
    EXPECT_EQ(padded.naiveOrbits(), orbits + pad * 2);
    EXPECT_EQ(tight.reduce(), orbits);
    EXPECT_EQ(padded.reduce(), orbits + pad * 2);
}
#endif

#ifdef INT128_AVAILABLE
using IntervalIntegerTypes = ::testing::Types<signed char, unsigned char,
        long, unsigned long, long long, unsigned long long,
        regina::Int128, regina::UInt128, regina::Integer>;
#else
using IntervalIntegerTypes = ::testing::Types<signed char, unsigned char,
        long, unsigned long, long long, unsigned long long,
        regina::Integer>;
#endif
TYPED_TEST_SUITE(IntervalIsometriesTest, IntervalIntegerTypes);

TYPED_TEST(IntervalIsometriesTest, noIsometries) {
    for (size_t n = 0; n < 10; ++n) {
        IntervalIsometries<TypeParam> set(n);
        EXPECT_EQ(set.naiveOrbits(), n);
        EXPECT_EQ(set.reduce(), n);
    }
}

TYPED_TEST(IntervalIsometriesTest, singleIdentity) {
    for (size_t pad = 0; pad < 3; ++pad)
        for (size_t len = 1; len < 6; ++len) {
            IntervalIsometries<TypeParam> set(len + 2 * pad);
            set.add(pad, pad, len, true);
            EXPECT_EQ(set.naiveOrbits(), len + 2 * pad);
            EXPECT_EQ(set.reduce(), len + 2 * pad);
        }
}

TYPED_TEST(IntervalIsometriesTest, singleReflection) {
    for (size_t pad = 0; pad < 3; ++pad)
        for (size_t len = 1; len < 6; ++len) {
            IntervalIsometries<TypeParam> set(len + 2 * pad);
            set.add(pad, pad, len, false);
            EXPECT_EQ(set.naiveOrbits(), (len + 1) / 2 + 2 * pad);
            EXPECT_EQ(set.reduce(), (len + 1) / 2 + 2 * pad);
        }
}

TYPED_TEST(IntervalIsometriesTest, singleOverlap) {
    for (size_t pad = 0; pad < 3; ++pad)
        for (size_t len = 1; len < 6; ++len)
            for (size_t shift = 1; shift < len; ++shift) {
                {
                    IntervalIsometries<TypeParam> a(len + shift + 2 * pad);
                    IntervalIsometries<TypeParam> b(len + shift + 2 * pad);
                    a.add(pad, pad + shift, len, true);
                    b.add(pad + shift, pad, len, true);
                    EXPECT_EQ(a.naiveOrbits(), shift + 2 * pad);
                    EXPECT_EQ(b.naiveOrbits(), shift + 2 * pad);
                    EXPECT_EQ(a.reduce(), shift + 2 * pad);
                    EXPECT_EQ(b.reduce(), shift + 2 * pad);
                }
                {
                    size_t overlap = len - shift;
                    IntervalIsometries<TypeParam> a(len + shift + 2 * pad);
                    IntervalIsometries<TypeParam> b(len + shift + 2 * pad);
                    a.add(pad, pad + shift, len, false);
                    b.add(pad + shift, pad, len, false);
                    EXPECT_EQ(a.naiveOrbits(), len - (overlap / 2) + 2 * pad);
                    EXPECT_EQ(b.naiveOrbits(), len - (overlap / 2) + 2 * pad);
                    EXPECT_EQ(a.reduce(), len - (overlap / 2) + 2 * pad);
                    EXPECT_EQ(b.reduce(), len - (overlap / 2) + 2 * pad);
                }
            }
}

TYPED_TEST(IntervalIsometriesTest, singleDisjoint) {
    for (size_t pad = 0; pad < 3; ++pad)
        for (size_t len = 1; len < 6; ++len)
            for (size_t gap = 0; gap < 5; ++gap) {
                {
                    IntervalIsometries<TypeParam> a(2 * len + gap + 2 * pad);
                    IntervalIsometries<TypeParam> b(2 * len + gap + 2 * pad);
                    a.add(pad, pad + len + gap, len, true);
                    b.add(pad + len + gap, pad, len, true);
                    EXPECT_EQ(a.naiveOrbits(), len + gap + 2 * pad);
                    EXPECT_EQ(b.naiveOrbits(), len + gap + 2 * pad);
                    EXPECT_EQ(a.reduce(), len + gap + 2 * pad);
                    EXPECT_EQ(b.reduce(), len + gap + 2 * pad);
                }
                {
                    IntervalIsometries<TypeParam> a(2 * len + gap + 2 * pad);
                    IntervalIsometries<TypeParam> b(2 * len + gap + 2 * pad);
                    a.add(pad, pad + len + gap, len, false);
                    b.add(pad + len + gap, pad, len, false);
                    EXPECT_EQ(a.naiveOrbits(), len + gap + 2 * pad);
                    EXPECT_EQ(b.naiveOrbits(), len + gap + 2 * pad);
                    EXPECT_EQ(a.reduce(), len + gap + 2 * pad);
                    EXPECT_EQ(b.reduce(), len + gap + 2 * pad);
                }
            }
}

