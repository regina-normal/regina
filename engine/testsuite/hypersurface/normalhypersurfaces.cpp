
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

#include "hypersurface/normalhypersurfaces.h"
#include "triangulation/example4.h"
#include "triangulation/dim4.h"

#include "testhelper.h"
#include "triangulation/exhaustive-tri.h"

// An odd integer that cannot fit into 128 bits.
// We split the digits into chunks to not break syntax highlighting.
#define BIG "5421309874" "5789403215" "6654013103" "5798756432" "1035741817"

using regina::Example;
using regina::HyperAlg;
using regina::HyperCoords;
using regina::HyperList;
using regina::Integer;
using regina::NormalHypersurface;
using regina::NormalHypersurfaces;
using regina::Triangulation;

/**
 * Run a given test over a handful of example triangulations.
 *
 * These are the same triangulations that are examined in detail in individual
 * tests below (singleTetrahedron, sphere, loopC2, etc.); see those individual
 * tests for explanations of where the triangulations come from.
 */
static void testManualCases(void (*f)(const Triangulation<4>&, const char*),
        bool ideal = true) {
    f(Triangulation<4>(), "Empty triangulation");
    f(Example<4>::ball(), "Single pentachoron");
    f(Example<4>::sphere(), "Sphere");
    f(Example<4>::rp4(), "RP^4");
    f(Example<4>::cp2(), "CP^2");
    f(Example<4>::s2xs2(), "S^2 x S^2");
    f(Example<4>::s3xs1(), "S^3 x S^1");
    f(Example<4>::ballBundle(), "B^3 x S^1");
    f(Example<4>::s2xs2Twisted(), "S^2 x~ S^2");
    f(Example<4>::s3xs1Twisted(), "S^3 x~ S^1");
    f(Example<4>::twistedBallBundle(), "B^3 x~ S^1");
    f(Example<4>::fourTorus(), "T^4");

    if (ideal) {
        f(Example<4>::cappellShaneson(), "Cappell-Shaneson knot complement");
    }
}

TEST(NormalHypersurfacesTest, defaultArgs) {
    // Make sure that enumeration using default arguments falls through to the
    // correct enumeration function, which takes list and algorithm flags.

    Triangulation<4> t = Example<4>::ball();

    NormalHypersurfaces l1(t, HyperCoords::Prism);
    EXPECT_EQ(l1.which(), (HyperList::Vertex | HyperList::EmbeddedOnly));

    NormalHypersurfaces l2(t, HyperCoords::Prism, HyperList::ImmersedSingular);
    EXPECT_EQ(l2.which(), (HyperList::Vertex | HyperList::ImmersedSingular));
}

TEST(NormalHypersurfacesTest, empty) {
    SCOPED_TRACE("Empty triangulation");

    Triangulation<4> tri;
    EXPECT_EQ(NormalHypersurfaces(tri, HyperCoords::Standard).size(), 0);
    EXPECT_EQ(NormalHypersurfaces(tri, HyperCoords::Prism).size(), 0);
}

static void testCopyMove(const Triangulation<4>& tri, const char* name) {
    SCOPED_TRACE_CSTRING(name);

    // The main point of this test is to ensure that the move
    // operations are *actually* move operations and not copies.
    //
    // We assume here that std::vector's move operations
    // preserve the addresses of the underlying objects.
    // I don't think this is required by the standard, but I'm
    // also not aware of any implementation that doesn't do this,
    // and I can't think of a better (and still non-intrusive)
    // way to ensure that the move was a "real" move.

    const NormalHypersurfaces a(tri, HyperCoords::Standard);
    ASSERT_NE(a.size(), 0);

    NormalHypersurfaces a1(a);
    EXPECT_EQ(a1.detail(), a.detail());
    EXPECT_NE(a.size(), 0);

    NormalHypersurfaces a2(std::move(a1));
    EXPECT_EQ(a2.detail(), a.detail());
    // The std::vector move constructor promises to empty the source.
    EXPECT_EQ(a1.size(), 0);

    NormalHypersurfaces a3(Example<4>::s3xs1(), HyperCoords::Standard);
    a3 = a;
    EXPECT_EQ(a3.detail(), a.detail());
    EXPECT_NE(a.size(), 0);

    NormalHypersurfaces a4(Example<4>::s3xs1(), HyperCoords::Standard);
    a4 = std::move(a3);
    EXPECT_EQ(a4.detail(), a.detail());
    /*
    // I'm not sure how to verify that the source was moved from
    // and not copied, in a way that does not make assumptions
    // about the standard library implementation...
    EXPECT_EQ(a3.size(), 0);
    */
}

TEST(NormalHypersurfacesTest, copyMove) {
    // Try this with something closed and something ideal.
    testCopyMove(Example<4>::cp2(), "CP^2");
    testCopyMove(Example<4>::cappellShaneson(),
        "Cappell-Shaneson knot complement");
}
