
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
    #if 0
    // This one is too slow in standard coordinates.
    f(Example<4>::fourTorus(), "T^4");
    #endif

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

// Use std::tuple for the free comparison operators.
using CompactHypersurfaceProfile = std::tuple<
    regina::AbelianGroup /* first homology */,
    bool    /* orientable? */,
    bool    /* two-sided? */,
    Integer /* number of real boundary components */,
    bool    /* vertex link? */,
    bool    /* thin edge link? */,
    int     /* thin triangle link (number of triangles) */ >;

static std::vector<CompactHypersurfaceProfile> sortedCompactProfiles(
        const NormalHypersurfaces& list) {
    std::vector<CompactHypersurfaceProfile> found;
    found.reserve(list.size());
    for (const auto& s : list) {
        EXPECT_TRUE(s.isCompact());
        EXPECT_TRUE(s.isConnected());
        EXPECT_EQ(s.countComponents(), 1);

        // We count boundaries using a deep copy of s, since otherwise
        // s.hasRealBoundary() will simply use this cached value.
        Integer boundaries = NormalHypersurface(s).countBoundaries();
        EXPECT_GE(boundaries, 0);
        EXPECT_EQ(s.hasRealBoundary(), boundaries > 0);

        auto triLinks = s.isThinTriangleLink();
        found.push_back({ s.homology(),
            s.isOrientable(), s.isTwoSided(), boundaries,
            s.isVertexLinking(), s.isThinEdgeLink() != nullptr,
            (triLinks.first == nullptr ? 0 :
                triLinks.second == nullptr ? 1 : 2) });
    }
    std::sort(found.begin(), found.end());
    return found;
}

template <bool checkIndividualProfiles>
using CompactProfilesOrCount = std::conditional_t<checkIndividualProfiles,
    std::initializer_list<CompactHypersurfaceProfile> /* individual profiles */,
    size_t /* number of hypersurfaces only */>;

template <bool individualStd = true>
static void compareCompactProfiles(const Triangulation<4>& tri,
        std::initializer_list<CompactHypersurfaceProfile> expectPrism,
        CompactProfilesOrCount<individualStd> extraStd) {
    // We assume all hypersurfaces should be compact and connected.
    // All hard-coded "expected solution" lists passed to this function
    // should already be in sorted order.
    std::vector<CompactHypersurfaceProfile> expect;
    auto dest = std::back_inserter(expect);
    if constexpr (individualStd)
        expect.reserve(expectPrism.size() + extraStd.size());
    else
        expect.reserve(expectPrism.size());

    std::copy(expectPrism.begin(), expectPrism.end(), dest);
    {
        SCOPED_TRACE("Prism coordinates");
        NormalHypersurfaces list(tri, HyperCoords::Prism);
        EXPECT_EQ(sortedCompactProfiles(list), expect);
    }
    {
        SCOPED_TRACE("Standard coordinates");
        if constexpr (individualStd) {
            auto split = expect.end();
            std::copy(extraStd.begin(), extraStd.end(), dest);
            std::inplace_merge(expect.begin(), split, expect.end());
            {
                NormalHypersurfaces list(tri, HyperCoords::Standard);
                EXPECT_EQ(sortedCompactProfiles(list), expect);
            }
        } else {
            NormalHypersurfaces list(tri, HyperCoords::Standard);
            EXPECT_EQ(list.size(), expect.size() + extraStd);
        }
    }
}

TEST(NormalHypersurfacesTest, empty) {
    SCOPED_TRACE("Empty triangulation");

    Triangulation<4> tri;
    EXPECT_EQ(NormalHypersurfaces(tri, HyperCoords::Standard).size(), 0);
    EXPECT_EQ(NormalHypersurfaces(tri, HyperCoords::Prism).size(), 0);
}

TEST(NormalHypersurfacesTest, profilesCompact) {
    // TODO: Find examples of hypersurfaces with multiple boundary components.
    {
        SCOPED_TRACE("Single tetrahedron");
        compareCompactProfiles(Example<4>::ball(), {
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 },
            { {}, true, true, 1, false, true, 1 }
        }, {
            { {}, true, true, 1, true, false, 0 },
            { {}, true, true, 1, true, false, 0 },
            { {}, true, true, 1, true, false, 0 },
            { {}, true, true, 1, true, false, 0 },
            { {}, true, true, 1, true, false, 0 }
        });
    }
    {
        SCOPED_TRACE("Sphere");
        compareCompactProfiles(Example<4>::sphere(), {
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 },
            { {}, true, true, 0, false, true, 1 }
        }, {
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 }
        });
    }
    {
        SCOPED_TRACE("CP^2");
        compareCompactProfiles(Example<4>::cp2(), {
            { {1}, true, true, 0, false, true, 0 }
        }, {
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 }
        });
    }
    {
        SCOPED_TRACE("RP^4");
        compareCompactProfiles(Example<4>::rp4(), {
            { {}, true, true, 0, false, true, 0 },
            { {}, true, true, 0, false, true, 0 },
            { {}, true, true, 0, false, true, 0 },
            { {}, true, true, 0, false, true, 0 },
            { {0, {2}}, true, 0, false, false, false, 1 },
            { {0, {2}}, true, 0, false, false, false, 1 },
            { {0, {2}}, true, 0, false, false, false, 1 },
            { {0, {2}}, true, 0, false, false, false, 1 },
            { {1}, false, true, 0, false, true, 0 },
            { {1}, false, true, 0, false, true, 0 }
        }, {
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 }
        });
    }
    {
        SCOPED_TRACE("S^2 x S^2");
        compareCompactProfiles(Example<4>::s2xs2(), {
            // No prism vertex hypersurfaces at all.
        }, {
            // Just the five vertex links.
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 }
        });
    }
    {
        SCOPED_TRACE("S^2 x~ S^2");
        compareCompactProfiles(Example<4>::s2xs2Twisted(), {
            { {1}, true, true, 0, false, true, 0 }
        }, {
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 },
            { {}, true, true, 0, true, false, 0 }
        });
    }
    {
        SCOPED_TRACE("S^3 x S^1");
        compareCompactProfiles(Example<4>::s3xs1(), {
            { {}, true, true, 0, false, false, 0 },
            { {1}, false, false, 0, false, false, 1 },
            { {1}, true, true, 0, false, true, 0 },
            { {1}, true, true, 0, false, true, 0 }
        }, {
            { {}, true, true, 0, true, false, 0 }
        });
    }
    {
        SCOPED_TRACE("S^3 x~ S^1");
        compareCompactProfiles(Example<4>::s3xs1Twisted(), {
            { {}, true, true, 0, false, false, 0 },
            { {1}, false, true, 0, false, true, 0 },
            { {1}, true, false, 0, false, false, 1 },
            { {1}, true, true, 0, false, true, 0 }
        }, {
            { {}, true, true, 0, true, false, 0 }
        });
    }
    {
        SCOPED_TRACE("B^3 x S^1");
        compareCompactProfiles(Example<4>::ballBundle(), {
            { {}, true, true, 1, false, false, 0 },
            { {}, true, true, 1, false, false, 0 },
            { {}, true, true, 1, false, false, 0 },
            { {}, true, true, 1, false, false, 0 },
            { {}, true, true, 1, false, true, 0 },
            { {}, true, true, 1, false, true, 0 },
            { {1}, false, false, 1, false, false, 0 },
            { {1}, false, false, 1, false, false, 0 },
            // ... and here we have an example of a surface that is the thin
            // link of two different triangles.
            { {1}, true, true, 1, false, false, 2 },
            { {1}, true, true, 1, false, true, 0 },
            { {1}, true, true, 1, false, true, 0 }
        }, {
            { {}, true, true, 1, true, false, 0 },
            { {}, true, true, 1, true, false, 0 },
            { {1}, true, true, 1, false, false, 0 }
        });
    }
    {
        SCOPED_TRACE("B^3 x~ S^1");
        compareCompactProfiles(Example<4>::twistedBallBundle(), {
            { {}, true, true, 1, false, false, 0 },
            { {1}, false, true, 1, false, true, 0 },
            { {1}, true, false, 1, false, false, 1 },
            { {1}, true, true, 1, false, true, 0 }
        }, {
            { {}, true, true, 1, true, false, 0 }
        });
    }
}

// Use std::tuple for the free comparison operators.
using NonCompactHypersurfaceProfile = std::tuple<
    regina::AbelianGroup /* first homology, or trivial group if non-compact */,
    bool    /* orientable?, or false if non-compact */,
    bool    /* two-sided?, or false if non-compact */,
    bool    /* compact? */,
    bool    /* has real boundary? */,
    bool    /* vertex link? */,
    bool    /* thin edge link? */,
    int     /* thin triangle link (number of triangles) */ >;

static std::vector<NonCompactHypersurfaceProfile> sortedNonCompactProfiles(
        const NormalHypersurfaces& list) {
    std::vector<NonCompactHypersurfaceProfile> found;
    found.reserve(list.size());
    for (const auto& s : list) {
        auto triLinks = s.isThinTriangleLink();
        if (s.isCompact()) {
            EXPECT_TRUE(s.isConnected());
            EXPECT_EQ(s.countComponents(), 1);
            found.push_back({ s.homology(),
                s.isOrientable(), s.isTwoSided(), true, s.hasRealBoundary(),
                s.isVertexLinking(), s.isThinEdgeLink() != nullptr,
                (triLinks.first == nullptr ? 0 :
                    triLinks.second == nullptr ? 1 : 2) });
        } else {
            // Several tests we cannot perform for non-compact hypersurfaces.
            found.push_back({ {}, false, false, false, s.hasRealBoundary(),
                s.isVertexLinking(), s.isThinEdgeLink() != nullptr,
                (triLinks.first == nullptr ? 0 :
                    triLinks.second == nullptr ? 1 : 2) });
        }
    }
    std::sort(found.begin(), found.end());
    return found;
}

static void compareNonCompactProfiles(const Triangulation<4>& tri,
        std::initializer_list<NonCompactHypersurfaceProfile> expectPrism,
        std::initializer_list<NonCompactHypersurfaceProfile> expectStd) {
    // We assume all hypersurfaces should be compact and connected.
    // All hard-coded "expected solution" lists passed to this function
    // should already be in sorted order.
    {
        std::vector<NonCompactHypersurfaceProfile> expect;
        auto dest = std::back_inserter(expect);
        expect.reserve(expectPrism.size());

        std::copy(expectPrism.begin(), expectPrism.end(), dest);

        SCOPED_TRACE("Prism coordinates");
        NormalHypersurfaces list(tri, HyperCoords::Prism);
        EXPECT_EQ(sortedNonCompactProfiles(list), expect);
    }

    {
        std::vector<NonCompactHypersurfaceProfile> expect;
        auto dest = std::back_inserter(expect);
        expect.reserve(expectStd.size());

        std::copy(expectStd.begin(), expectStd.end(), dest);

        SCOPED_TRACE("Standard coordinates");
        NormalHypersurfaces list(tri, HyperCoords::Standard);
        EXPECT_EQ(sortedNonCompactProfiles(list), expect);
    }
}

TEST(NormalHypersurfacesTest, profilesNonCompact) {
    // TODO: Include something that actually has non-compact hypersurfaces.
    {
        SCOPED_TRACE("Cappell-Shaneson knot complement");
        compareNonCompactProfiles(Example<4>::cappellShaneson(), {
            // No prism vertex hypersurfaces at all.
        }, {
            { {1}, true, true, true, false, true, false, 0 }
        });
    }
}

void verifyComponents(const Triangulation<4>& tri, const char* name) {
    SCOPED_TRACE_CSTRING(name);

    {
        // Test the empty hypersurface:
        NormalHypersurface s(tri);
        EXPECT_EQ(s.countComponents(), 0);
        EXPECT_TRUE(s.isConnected());
    }

    // We can generate multi-component surfaces by summing vertex surfaces.
    NormalHypersurfaces all(tri, HyperCoords::Standard);
    for (auto i = all.begin(); i != all.end(); ++i) {
        EXPECT_EQ(i->countComponents(), 1);
        EXPECT_TRUE(i->isConnected());

        for (auto j = i; j != all.end(); ++j) {
            if (! j->locallyCompatible(*i))
                continue;
            NormalHypersurface s = *i + *j;
            SCOPED_TRACE_REGINA(s);
            // We triangulate using an independent copy of s, in case future
            // version of Regina use the triangulation to cache properties
            // such as the number of components.
            EXPECT_EQ(s.countComponents(),
                NormalHypersurface(s).triangulate().countComponents());
            EXPECT_GT(s.countComponents(), 0);
            EXPECT_EQ(s.isConnected(), s.countComponents() == 1);

            for (auto k = j; k != all.end(); ++k) {
                if (! k->locallyCompatible(s))
                    continue;
                NormalHypersurface t = s + *k;
                SCOPED_TRACE_REGINA(t);
                EXPECT_EQ(t.countComponents(),
                    NormalHypersurface(t).triangulate().countComponents());
                EXPECT_GT(t.countComponents(), 0);
                EXPECT_EQ(t.isConnected(), t.countComponents() == 1);
            }
        }
    }
}

TEST(NormalHypersurfacesTest, components) {
    testManualCases(verifyComponents);
}

void verifyBoundaries(const Triangulation<4>& tri, const char* name) {
    SCOPED_TRACE_CSTRING(name);

    // Test the empty hypersurface:
    EXPECT_EQ(NormalHypersurface(tri).countBoundaries(), 0);
    EXPECT_FALSE(NormalHypersurface(tri).hasRealBoundary());

    // Now run through all vertex hypersurfaces:
    NormalHypersurfaces all(tri, HyperCoords::Standard);
    for (const auto& s : all) {
        EXPECT_EQ(s.countBoundaries(),
            s.triangulate().countBoundaryComponents());
    }
}

TEST(NormalHypersurfacesTest, boundaries) {
    testManualCases(verifyBoundaries);
}

TEST(NormalHypersurfacesTest, enormousParallel) {
    // Create some hypersurfaces with enormous coordinates and ensure that
    // things work and/or fail as expected.
    NormalHypersurfaces list(Example<4>::s3xs1(), HyperCoords::Prism);

    // This list should contain a 1-sided (S2 x~ S1), a pair of 2-sided
    // (S2 x S1)s, and a non-separating 3-sphere.  Currently the enumeration
    // algorithm (deterministically) produces them in that order, so we assume
    // that here.
    ASSERT_EQ(list.size(), 4);
    auto twisted = list[0];
    auto untwisted1 = list[1];
    auto untwisted2 = list[2];
    auto sphere = list[3];

    ASSERT_TRUE(twisted.homology().isZ());
    ASSERT_TRUE(untwisted1.homology().isZ());
    ASSERT_TRUE(untwisted2.homology().isZ());
    ASSERT_TRUE(sphere.homology().isTrivial());
    ASSERT_FALSE(twisted.isOrientable());
    ASSERT_TRUE(untwisted1.isOrientable());
    ASSERT_TRUE(untwisted2.isOrientable());
    ASSERT_TRUE(sphere.isOrientable());
    ASSERT_FALSE(twisted.isTwoSided());
    ASSERT_TRUE(untwisted1.isTwoSided());
    ASSERT_TRUE(untwisted2.isTwoSided());
    ASSERT_TRUE(sphere.isTwoSided());

    // Create some enormous surfaces.
    static const Integer big(BIG); // note: big is odd
    auto manyTwisted = twisted * BIG; // many parallel (S2 x S1)s + one S2 x~ S1
    auto manyUntwisted1 = untwisted1 * BIG; // many parallel (S2 x S1)s
    auto manyUntwisted2 = untwisted2 * BIG; // many parallel (S2 x S1)s
    auto manySpheres = sphere * BIG; // many parallel spheres

    EXPECT_FALSE(manyTwisted.isConnected());
    EXPECT_FALSE(manyUntwisted1.isConnected());
    EXPECT_FALSE(manyUntwisted2.isConnected());
    EXPECT_FALSE(manySpheres.isConnected());

    EXPECT_EQ(manyTwisted.countComponents(), (big + 1) / 2);
    EXPECT_EQ(manyUntwisted1.countComponents(), big);
    EXPECT_EQ(manyUntwisted2.countComponents(), big);
    EXPECT_EQ(manySpheres.countComponents(), big);

    EXPECT_FALSE(manyTwisted.isTwoSided());
    EXPECT_TRUE(manyUntwisted1.isTwoSided());
    EXPECT_TRUE(manyUntwisted2.isTwoSided());
    EXPECT_TRUE(manySpheres.isTwoSided());

    EXPECT_THROW({ manyTwisted.isOrientable(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manyUntwisted1.isOrientable(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manyUntwisted2.isOrientable(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manySpheres.isOrientable(); }, regina::UnsolvedCase);

    EXPECT_THROW({ manyTwisted.homology(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manyUntwisted1.homology(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manyUntwisted2.homology(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manySpheres.homology(); }, regina::UnsolvedCase);

    EXPECT_THROW({ manyTwisted.triangulate(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manyUntwisted1.triangulate(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manyUntwisted2.triangulate(); }, regina::UnsolvedCase);
    EXPECT_THROW({ manySpheres.triangulate(); }, regina::UnsolvedCase);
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
