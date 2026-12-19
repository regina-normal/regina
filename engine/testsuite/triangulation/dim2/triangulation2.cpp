
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Test Suite                                                            *
 *                                                                        *
 *  Copyright (c) 1999-2026, Ben Burton                                   *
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

#include "triangulation/dim2.h"
#include "triangulation/example2.h"

#include "triangulation/exhaustive-tri.h"
#include "triangulation/triangulationtest.h"

using regina::Triangulation;
using regina::Example;

class Dim2Test : public TriangulationTest<2> {
    protected:
        // Closed orientable triangulations:
        TestCase s2Oct { Example<2>::sphereOctahedron(),
            "Octahedron boundary" };
        TestCase torus2 { Example<2>::orientable(2, 0), "Genus 2 torus" };

        // Closed non-orientable triangulations:
        TestCase rp2 { Example<2>::rp2(), "RP^2" };
        TestCase kb { Example<2>::nonOrientable(2, 0), "KB" };

        // Minimal bounded orientable triangulations:
        TestCase pants { Example<2>::orientable(0, 3), "Pair of pants" };
        TestCase orPunc1 { Example<2>::orientable(2, 1),
            "Or, g=2 + 1 puncture" };
        TestCase orPunc3 { Example<2>::orientable(2, 3),
            "Or, g=2 + 3 punctures" };

        // Minimal bounded non-orientable triangulations:
        TestCase norPunc1 { Example<2>::nonOrientable(2, 1),
            "Non-or, g=2 + 1 puncture" };
        TestCase norPunc3 { Example<2>::nonOrientable(2, 3),
            "Non-or, g=2 + 3 punctures" };

        // Polygons.
        TestCase poly1 { Example<2>::polygon(1), "1-gon" };
        TestCase poly2 { Example<2>::polygon(2), "2-gon" };
        TestCase poly3 { Example<2>::polygon(3), "3-gon" };
        TestCase poly4 { Example<2>::polygon(4), "4-gon" };

        // Disconnected triangulations (we build these in the constructor):
        TestCase disjoint2 { {}, "Torus U Mobius" };
        TestCase disjoint3 { {}, "KB U Annulus U S^2" };

        Dim2Test() {
            disjoint2.tri.insertTriangulation(sphereBundle.tri);
            disjoint2.tri.insertTriangulation(twistedBallBundle.tri);

            disjoint3.tri.insertTriangulation(twistedSphereBundle.tri);
            disjoint3.tri.insertTriangulation(ballBundle.tri);
            disjoint3.tri.insertTriangulation(sphere.tri);
        }

        /**
         * Run a given test over all of the example triangulations stored in
         * this test fixture.
         */
        void testManualCases(void (*f)(const Triangulation<2>&, const char*)) {
            testGenericCases(f);

            f(s2Oct.tri, s2Oct.name);
            f(torus2.tri, torus2.name);
            f(rp2.tri, rp2.name);
            f(kb.tri, kb.name);
            f(disjoint2.tri, disjoint2.name);
            f(disjoint3.tri, disjoint3.name);

            // Minimal bounded triangulations.
            f(pants.tri, pants.name);
            f(orPunc1.tri, orPunc1.name);
            f(orPunc3.tri, orPunc3.name);
            f(norPunc1.tri, norPunc1.name);
            f(norPunc3.tri, norPunc3.name);

            // Polygons.
            f(poly1.tri, poly1.name);
            f(poly2.tri, poly2.name);
            f(poly3.tri, poly3.name);
            f(poly4.tri, poly4.name);
        }
};

TEST_F(Dim2Test, magic) {
    // Verify the "magic" string-based constructor.
    testManualCases([](const Triangulation<2>& t, const char* name) {
        std::string sig = t.neoSig();
        EXPECT_EQ(Triangulation<2>(sig).neoSig(), sig);
        EXPECT_EQ(Triangulation<2>(t.isoSig()).neoSig(), sig);
    });

    EXPECT_THROW({
        Triangulation<2> t("INVALID");
    }, regina::InvalidArgument);
}
TEST_F(Dim2Test, validity) {
    TriangulationTest<2>::validityGenericCases();

    verifyValid(s2Oct);
    verifyValid(torus2);
    verifyValid(rp2);
    verifyValid(kb);
    verifyValid(disjoint2);
    verifyValid(disjoint3);

    // Minimal bounded triangulations.
    verifyValid(pants);
    verifyValid(orPunc1);
    verifyValid(orPunc3);
    verifyValid(norPunc1);
    verifyValid(norPunc3);

    // Polygons.
    verifyValid(poly1);
    verifyValid(poly2);
    verifyValid(poly3);
    verifyValid(poly4);
}
TEST_F(Dim2Test, connectivity) {
    TriangulationTest<2>::connectivityGenericCases();

    EXPECT_TRUE(s2Oct.tri.isConnected());
    EXPECT_TRUE(torus2.tri.isConnected());
    EXPECT_TRUE(rp2.tri.isConnected());
    EXPECT_TRUE(kb.tri.isConnected());
    EXPECT_FALSE(disjoint2.tri.isConnected());
    EXPECT_FALSE(disjoint3.tri.isConnected());

    // Minimal bounded triangulations.
    EXPECT_TRUE(pants.tri.isConnected());
    EXPECT_TRUE(orPunc1.tri.isConnected());
    EXPECT_TRUE(orPunc3.tri.isConnected());
    EXPECT_TRUE(norPunc1.tri.isConnected());
    EXPECT_TRUE(norPunc3.tri.isConnected());

    // Polygons.
    EXPECT_TRUE(poly1.tri.isConnected());
    EXPECT_TRUE(poly2.tri.isConnected());
    EXPECT_TRUE(poly3.tri.isConnected());
    EXPECT_TRUE(poly4.tri.isConnected());
}
TEST_F(Dim2Test, orientability) {
    TriangulationTest<2>::orientabilityGenericCases();

    EXPECT_TRUE(s2Oct.tri.isOrientable());
    EXPECT_TRUE(torus2.tri.isOrientable());
    EXPECT_FALSE(rp2.tri.isOrientable());
    EXPECT_FALSE(kb.tri.isOrientable());
    EXPECT_FALSE(disjoint2.tri.isOrientable());
    EXPECT_FALSE(disjoint3.tri.isOrientable());

    // Minimal bounded triangulations.
    EXPECT_TRUE(pants.tri.isOrientable());
    EXPECT_TRUE(orPunc1.tri.isOrientable());
    EXPECT_TRUE(orPunc3.tri.isOrientable());
    EXPECT_FALSE(norPunc1.tri.isOrientable());
    EXPECT_FALSE(norPunc3.tri.isOrientable());

    // Polygons.
    EXPECT_TRUE(poly1.tri.isOrientable());
    EXPECT_TRUE(poly2.tri.isOrientable());
    EXPECT_TRUE(poly3.tri.isOrientable());
    EXPECT_TRUE(poly4.tri.isOrientable());
}
TEST_F(Dim2Test, orientedExamples) {
    // Ensure that the orientable Example<2> constructions are oriented.
    //
    // TODO: Several of these tests are commented out because the constructions
    // are _not_ actually oriented at present; it would be nice to make these
    // oriented in the future.

    // EXPECT_TRUE(Example<2>::simplicialSphere().isOriented());
    // EXPECT_TRUE(Example<2>::sphereBundle().isOriented());
    EXPECT_TRUE(Example<2>::ball().isOriented());

    EXPECT_TRUE(Example<2>::orientable(5, 3).isOriented());
    EXPECT_TRUE(Example<2>::sphereOctahedron().isOriented());
    EXPECT_TRUE(Example<2>::disc().isOriented());

    // Minimal bounded triangulations.
    EXPECT_TRUE(pants.tri.isOriented());
    EXPECT_TRUE(orPunc1.tri.isOriented());
    EXPECT_TRUE(orPunc3.tri.isOriented());

    // Polygons.
    EXPECT_TRUE(poly1.tri.isOriented());
    EXPECT_TRUE(poly2.tri.isOriented());
    EXPECT_TRUE(poly3.tri.isOriented());
    EXPECT_TRUE(poly4.tri.isOriented());
}

TEST_F(Dim2Test, eulerChar) {
    TriangulationTest<2>::eulerCharGenericCases();

    EXPECT_EQ(s2Oct.tri.eulerCharTri(), 2);
    EXPECT_EQ(torus2.tri.eulerCharTri(), -2);
    EXPECT_EQ(rp2.tri.eulerCharTri(), 1);
    EXPECT_EQ(kb.tri.eulerCharTri(), 0);
    EXPECT_EQ(disjoint2.tri.eulerCharTri(), 0);
    EXPECT_EQ(disjoint3.tri.eulerCharTri(), 2);

    // Minimal bounded triangulations.
    EXPECT_EQ(pants.tri.eulerCharTri(), -1);
    EXPECT_EQ(orPunc1.tri.eulerCharTri(), -3);
    EXPECT_EQ(orPunc3.tri.eulerCharTri(), -5);
    EXPECT_EQ(norPunc1.tri.eulerCharTri(), -1);
    EXPECT_EQ(norPunc3.tri.eulerCharTri(), -3);

    // Polygons.
    EXPECT_EQ(poly1.tri.eulerCharTri(), 1);
    EXPECT_EQ(poly2.tri.eulerCharTri(), 1);
    EXPECT_EQ(poly3.tri.eulerCharTri(), 1);
    EXPECT_EQ(poly4.tri.eulerCharTri(), 1);
}
TEST_F(Dim2Test, boundaryBasic) {
    TriangulationTest<2>::boundaryBasicGenericCases();

    verifyBoundaryBasic(s2Oct, {}, {}, {});
    verifyBoundaryBasic(torus2, {}, {}, {});
    verifyBoundaryBasic(rp2, {}, {}, {});
    verifyBoundaryBasic(kb, {}, {}, {});
    verifyBoundaryBasic(disjoint2, {0}, {}, {});
    verifyBoundaryBasic(disjoint3, {0, 0}, {}, {});

    // Minimal bounded triangulations.
    verifyBoundaryBasic(pants, {0, 0, 0}, {}, {});
    verifyBoundaryBasic(orPunc1, {0}, {}, {});
    verifyBoundaryBasic(orPunc3, {0, 0, 0}, {}, {});
    verifyBoundaryBasic(norPunc1, {0}, {}, {});
    verifyBoundaryBasic(norPunc3, {0, 0, 0}, {}, {});

    // Polygons.
    verifyBoundaryBasic(poly1, {0}, {}, {});
    verifyBoundaryBasic(poly2, {0}, {}, {});
    verifyBoundaryBasic(poly3, {0}, {}, {});
    verifyBoundaryBasic(poly4, {0}, {}, {});
}
TEST_F(Dim2Test, vertexLinksBasic) {
    TriangulationTest<2>::vertexLinksBasicGenericCases();

    verifyVertexLinksBasic(s2Oct, 6, 0);
    verifyVertexLinksBasic(torus2, 1, 0);
    verifyVertexLinksBasic(rp2, 2, 0);
    verifyVertexLinksBasic(kb, 1, 0);
    verifyVertexLinksBasic(disjoint2, 1, 1);
    verifyVertexLinksBasic(disjoint3, 4, 2);

    // Minimal bounded triangulations.
    verifyVertexLinksBasic(pants, 0, 3);
    verifyVertexLinksBasic(orPunc1, 0, 1);
    verifyVertexLinksBasic(orPunc3, 0, 3);
    verifyVertexLinksBasic(norPunc1, 0, 1);
    verifyVertexLinksBasic(norPunc3, 0, 3);

    // Polygons.
    verifyVertexLinksBasic(poly1, 1, 1);
    verifyVertexLinksBasic(poly2, 1, 2);
    verifyVertexLinksBasic(poly3, 0, 3);
    verifyVertexLinksBasic(poly4, 0, 4);
}
TEST_F(Dim2Test, orient) {
    testManualCases(TriangulationTest<2>::verifyOrient);
}
TEST_F(Dim2Test, skeleton) {
    testManualCases(TriangulationTest<2>::verifySkeleton);
}
TEST_F(Dim2Test, edgeAccess) {
    TriangulationTest<2>::edgeAccess();
}
TEST_F(Dim2Test, reordering) {
    testManualCases(TriangulationTest<2>::verifyReordering);
}
TEST_F(Dim2Test, doubleCover) {
    testManualCases(TriangulationTest<2>::verifyDoubleCover);
}
TEST_F(Dim2Test, doubleOverBoundary) {
    testManualCases(TriangulationTest<2>::verifyDoubleOverBoundary);
}
TEST_F(Dim2Test, makeCanonical) {
    testManualCases(TriangulationTest<2>::verifyMakeCanonical);
}
TEST_F(Dim2Test, isomorphismSignature) {
    testManualCases(TriangulationTest<2>::verifyIsomorphismSignature);

    // We don't test isosigs over a census in 2-D: there are too many
    // triangulations and the running time cost is too great.
    // We already have census tests in 3-D and 4-D, which should be enough.

    verifyIsomorphismSignatureWithLocks(torus2.tri, torus2.name);
    verifyIsomorphismSignatureWithLocks(s2Oct.tri, s2Oct.name);
    verifyIsomorphismSignatureWithLocks(rp2.tri, rp2.name);

    EXPECT_NO_THROW({ Triangulation<2>::fromSig("a"); });
    EXPECT_THROW({ Triangulation<2>::fromSig("aa"); }, regina::InvalidArgument);

    // Verify that invalid trits are caught correctly (see the bug report #111,
    // which involves invalid trits and which I am unable to reproduce).
    EXPECT_THROW({ Triangulation<2>::fromSig("ctPbbaa"); },
        regina::InvalidArgument);
}
TEST_F(Dim2Test, lockPropagation) {
    testManualCases(TriangulationTest<2>::verifyLockPropagation);
}
TEST_F(Dim2Test, lockEnforcement) {
    testManualCases(TriangulationTest<2>::verifyLockEnforcement);
}
TEST_F(Dim2Test, pachner) {
    testManualCases(TriangulationTest<2>::verifyPachner);
    TriangulationTest<2>::verifyPachnerSimplicial();
}
TEST_F(Dim2Test, move20Vertex) {
    testManualCases(TriangulationTest<2>::verify20Vertex);
    runCensusAllClosed(TriangulationTest<2>::verify20Vertex);
    runCensusAllBounded(TriangulationTest<2>::verify20Vertex);
}
TEST_F(Dim2Test, shellBoundary) {
    testManualCases(TriangulationTest<2>::verifyShellBoundary);
    runCensusAllBounded(TriangulationTest<2>::verifyShellBoundary);
}
TEST_F(Dim2Test, subdivide) {
    testManualCases(TriangulationTest<2>::verifySubdivide);
}
TEST_F(Dim2Test, tightEncoding) {
    testManualCases(TriangulationTest<2>::verifyTightEncoding);
}
TEST_F(Dim2Test, homologyH1) {
    TriangulationTest<2>::homologyH1GenericCases();

    EXPECT_EQ(s2Oct.tri.homology<1>(), regina::AbelianGroup());
    EXPECT_EQ(torus2.tri.homology<1>(), regina::AbelianGroup(4));
    EXPECT_EQ(rp2.tri.homology<1>(), regina::AbelianGroup(0, {2}));
    EXPECT_EQ(kb.tri.homology<1>(), regina::AbelianGroup(1, {2}));
    EXPECT_EQ(disjoint2.tri.homology<1>(), regina::AbelianGroup(3));
    EXPECT_EQ(disjoint3.tri.homology<1>(), regina::AbelianGroup(2, {2}));

    // Minimal bounded triangulations.
    EXPECT_EQ(pants.tri.homology<1>(), regina::AbelianGroup(2));
    EXPECT_EQ(orPunc1.tri.homology<1>(), regina::AbelianGroup(4));
    EXPECT_EQ(orPunc3.tri.homology<1>(), regina::AbelianGroup(6));
    EXPECT_EQ(norPunc1.tri.homology<1>(), regina::AbelianGroup(2));
    EXPECT_EQ(norPunc3.tri.homology<1>(), regina::AbelianGroup(4));

    // Polygons.
    EXPECT_EQ(poly1.tri.homology<1>(), regina::AbelianGroup());
    EXPECT_EQ(poly2.tri.homology<1>(), regina::AbelianGroup());
    EXPECT_EQ(poly3.tri.homology<1>(), regina::AbelianGroup());
    EXPECT_EQ(poly4.tri.homology<1>(), regina::AbelianGroup());
}
TEST_F(Dim2Test, fundGroup) {
    TriangulationTest<2>::fundGroupGenericCases();

    EXPECT_EQ(s2Oct.tri.group().recogniseGroup(), "0");
    EXPECT_EQ(torus2.tri.group().recogniseGroup(), "");
    EXPECT_EQ(rp2.tri.group().recogniseGroup(), "Z_2");
    EXPECT_EQ(kb.tri.group().recogniseGroup(), "Z~Z w/monodromy a ↦ a^-1");

    // We cannot call group() on disjoint triangulations.

    // Minimal bounded triangulations.
    EXPECT_EQ(pants.tri.group().recogniseGroup(), "Free(2)");
    EXPECT_EQ(orPunc1.tri.group().recogniseGroup(), "Free(4)");
    EXPECT_EQ(orPunc3.tri.group().recogniseGroup(), "Free(6)");
    EXPECT_EQ(norPunc1.tri.group().recogniseGroup(), "Free(2)");
    EXPECT_EQ(norPunc3.tri.group().recogniseGroup(), "Free(4)");

    // Polygons.
    EXPECT_EQ(poly1.tri.group().recogniseGroup(), "0");
    EXPECT_EQ(poly2.tri.group().recogniseGroup(), "0");
    EXPECT_EQ(poly3.tri.group().recogniseGroup(), "0");
    EXPECT_EQ(poly4.tri.group().recogniseGroup(), "0");
}
TEST_F(Dim2Test, chainComplex) {
    testManualCases(TriangulationTest<2>::verifyChainComplex);
}
TEST_F(Dim2Test, dualChainComplex) {
    testManualCases(TriangulationTest<2>::verifyDualChainComplex);
}
TEST_F(Dim2Test, dualToPrimal) {
    testManualCases(TriangulationTest<2>::verifyDualToPrimal);
}
TEST_F(Dim2Test, copyMove) {
    testManualCases(TriangulationTest<2>::verifyCopyMove);
}

TEST_F(Dim2Test, orientable) {
    // Make genus and punctures signed here, because we will combine them to
    // compute Euler characteristic.
    for (int genus = 0; genus <= 5; ++genus) {
        SCOPED_TRACE_NUMERIC(genus);
        for (int punctures = 0; punctures <= 5; ++punctures) {
            SCOPED_TRACE_NUMERIC(punctures);
            auto t = Example<2>::orientable(genus, punctures);

            EXPECT_TRUE(t.isConnected());
            EXPECT_TRUE(t.isOrientable());
            EXPECT_TRUE(t.isOriented());
            EXPECT_EQ(t.eulerChar(), 2 - 2 * genus - punctures);
            EXPECT_EQ(t.countBoundaryComponents(), punctures);

            // To test minimality, we count vertices (which, except for a few
            // special cases, should be the smallest number topologically
            // possible).
            if (punctures == 0) {
                // Expect one internal vertex, except for S^2.
                EXPECT_EQ(t.countVertices(), genus == 0 ? 3 : 1);
            } else {
                // Expect one vertex per boundary component, except for D^2.
                if (genus == 0 && punctures == 1)
                    EXPECT_EQ(t.size(), 1);
                else
                    EXPECT_EQ(t.countVertices(), punctures);
            }
        }
    }
}

TEST_F(Dim2Test, nonOrientable) {
    // Make genus and punctures signed here, because we will combine them to
    // compute Euler characteristic.
    for (size_t genus = 1; genus <= 5; ++genus) {
        SCOPED_TRACE_NUMERIC(genus);
        for (size_t punctures = 0; punctures <= 5; ++punctures) {
            SCOPED_TRACE_NUMERIC(punctures);
            auto t = Example<2>::nonOrientable(genus, punctures);

            EXPECT_TRUE(t.isConnected());
            EXPECT_FALSE(t.isOrientable());
            EXPECT_EQ(t.eulerChar(), 2 - genus - punctures);
            EXPECT_EQ(t.countBoundaryComponents(), punctures);

            // Again, to test minimality we count vertices (which, except for
            // a few special cases, should be the smallest number topologically
            // possible).
            if (punctures == 0) {
                // Expect one internal vertex, except for RP^2.
                EXPECT_EQ(t.countVertices(), genus == 1 ? 2 : 1);
            } else {
                // Expect one vertex per boundary component.
                EXPECT_EQ(t.countVertices(), punctures);
            }
        }
    }
}

static void verifyPolygon(
        const TriangulationTest<2>::TestCase& test, size_t n) {
    // Other tests already verify that the constructed polygons are oriented
    // triangulations of topological discs. Here we just check that the
    // construction fulfils its combinatorial promises.
    SCOPED_TRACE_CSTRING(test.name);

    // Need to have the correct number of boundary edges.
    size_t numBdryEdges = 0;
    for (auto e : test.tri.edges()) {
        if (e->isBoundary()) {
            ++numBdryEdges;
        }
    }
    EXPECT_EQ( numBdryEdges, n );

    // For n <= 2, the only other promise is that size() == n.
    if (n <= 2) {
        EXPECT_EQ( test.tri.size(), n );
        return;
    }

    // For n >= 3, polygon() promises to use a specific construction.
    EXPECT_EQ( test.tri.size(), n - 2 );
    for (size_t i = 1; i < n - 2; ++i) {
        EXPECT_EQ( test.tri.triangle(i)->adjacentTriangle(2)->index(), i - 1 );
        EXPECT_EQ( test.tri.triangle(i)->adjacentGluing(2), Perm<3>(1, 2) );
    }
}
TEST_F(Dim2Test, polygon) {
    EXPECT_TRUE(Example<2>::polygon(0).isEmpty());
    verifyPolygon( poly1, 1 );
    verifyPolygon( poly2, 2 );
    verifyPolygon( poly3, 3 );
    verifyPolygon( poly4, 4 );
}
