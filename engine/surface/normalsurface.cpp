
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Computational Engine                                                  *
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

#include <algorithm>
#include "maths/matrix.h"
#include "snappea/snappeatriangulation.h"
#include "surface/normalsurfaces.h"
#include "triangulation/dim3.h"
#include "utilities/xmlutils.h"

// The constant regina::quadString is defined inline in the header.
// However, it would be nice to issue a warning if the compiler does not
// support constexpr strings, and it would be nice for that warning to appear
// only once (as opposed to every time the header is included).
// Therefore we put the warning here in normalsurface.cpp.
#if !(__cpp_lib_constexpr_string >= 201907L)
#warning "This compiler does not support constexpr strings, and so regina::quadString will merely be const."
#endif

namespace regina {

NormalSurface::NormalSurface(const Triangulation<3>& tri) :
        enc_(NormalEncoding::empty()),
        vector_(tri.size() * enc_.block()),
        triangulation_(tri) {
}

NormalSurface::NormalSurface(const SnapshotRef<Triangulation<3>>& tri) :
        enc_(NormalEncoding::empty()),
        vector_(tri->size() * enc_.block()),
        triangulation_(tri) {
}

LargeInteger NormalSurface::edgeWeight(size_t edgeIndex) const {
    // Find a tetrahedron next to the edge in question.
    const EdgeEmbedding<3>& emb = triangulation_->edge(edgeIndex)->front();
    const size_t tetPos = enc_.block() * emb.tetrahedron()->index();
    int start = emb.vertices()[0];
    int end = emb.vertices()[1];

    // Add up the discs meeting that edge.
    // Triangles:
    LargeInteger ans = vector_[tetPos + start] + vector_[tetPos + end];
    // Quads:
    ans += vector_[tetPos + 4 + quadMeeting[start][end][0]];
    ans += vector_[tetPos + 4 + quadMeeting[start][end][1]];
    // Octagons:
    if (enc_.storesOctagons()) {
        ans += vector_[tetPos + 7];
        ans += vector_[tetPos + 8];
        ans += vector_[tetPos + 9];
        ans += vector_[tetPos + 7 + quadSeparating[start][end]];
    }
    return ans;
}

LargeInteger NormalSurface::arcs(size_t triIndex, int triVertex) const {
    // Find a tetrahedron next to the triangle in question.
    const TriangleEmbedding<3>& emb = triangulation_->triangle(triIndex)->
        front();
    const size_t tetPos = enc_.block() * emb.tetrahedron()->index();
    int vertex = emb.vertices()[triVertex];
    int backOfFace = emb.vertices()[3];

    // Add up the discs meeting that triangle in that required arc.
    // Triangles:
    LargeInteger ans = vector_[tetPos + vertex];
    // Quads:
    ans += vector_[tetPos + 4 + quadSeparating[vertex][backOfFace]];
    if (enc_.storesOctagons()) {
        // Octagons:
        ans += vector_[tetPos + 7 + quadMeeting[vertex][backOfFace][0]];
        ans += vector_[tetPos + 7 + quadMeeting[vertex][backOfFace][1]];
    }
    return ans;
}

void NormalSurface::writeTextShort(std::ostream& out) const {
    size_t nTets = triangulation_->size();
    for (size_t tet = 0; tet < nTets; tet++) {
        if (tet > 0)
            out << " || ";
        for (int j=0; j<4; j++)
            out << triangles(tet, j) << ' ';
        out << ';';
        for (int j=0; j<3; j++)
            out << ' ' << quads(tet, j);
        if (enc_.storesOctagons()) {
            out << " ;";
            for (int j=0; j<3; j++)
                out << ' ' << octs(tet, j);
        }
    }
}

bool NormalSurface::hasMultipleOctDiscs() const {
    if (! enc_.storesOctagons())
        return false;

    size_t nTets = triangulation_->size();
    for (size_t tet=0; tet<nTets; tet++)
        for (int oct=0; oct<3; oct++) {
            LargeInteger coord = octs(tet, oct);
            if (coord == 0)
                continue;
            // We have found our one and only oct type!
            if (coord == 1)
                return false;
            return true;
        }

    // There are no octagonal types at all.
    return false;
}

bool NormalSurface::isCompact() const {
    if (compact_.has_value())
        return *compact_;

    if (enc_.couldBeNonCompact()) {
        // It is only the triangle coordinates that could be infinite.
        // Ignore quads and (if present) octagons.
        size_t nTets = triangulation_->size();
        for (size_t tet = 0; tet < nTets; tet++) {
            for (int type = 0; type < 4; type++)
                if (triangles(tet, type).isInfinite())
                    return *(compact_ = false);
        }
    }
    return *(compact_ = true);
}

bool NormalSurface::isSplitting() const {
    size_t nTets = triangulation_->size();
    for (size_t tet = 0; tet < nTets; tet++) {
        for (int type = 0; type < 4; type++)
            if (triangles(tet, type) != 0)
                return false;
        LargeInteger tot; // initialised to zero
        for (int type = 0; type < 3; type++)
            tot += quads(tet, type);
        if (tot != 1)
            return false;
    }
    if (enc_.storesOctagons())
        for (size_t tet = 0; tet < nTets; tet++)
            for (int type = 0; type < 3; type++)
                if (octs(tet, type) != 0)
                    return false;
    return true;
}

size_t NormalSurface::isCentral() const {
    size_t nTets = triangulation_->size();
    size_t tot = 0;
    for (size_t tet = 0; tet < nTets; tet++) {
        LargeInteger tetTot; // initialised to zero
        for (int type = 0; type < 4; type++)
            tetTot += triangles(tet, type);
        for (int type = 0; type < 3; type++)
            tetTot += quads(tet, type);
        if (enc_.storesOctagons())
            for (int type = 0; type < 3; type++)
                tetTot += octs(tet, type);
        if (tetTot > 1)
            return 0;
        if (tetTot > 0)
            ++tot;
    }
    return tot;
}

bool NormalSurface::operator == (const NormalSurface& other) const {
    if (enc_ == other.enc_) {
        // This is a common case, and a straight left-to-right scan
        // should be faster than jumping around the vectors.
        return vector_ == other.vector_;
    }

    size_t nTet = triangulation_->size();
    if (nTet != other.triangulation_->size())
        return false;

    bool checkAlmostNormal =
        (enc_.storesOctagons() || other.enc_.storesOctagons());

    for (size_t t = 0; t < nTet; ++t) {
        for (int i = 0; i < 4; ++i)
            if (triangles(t, i) != other.triangles(t, i))
                return false;
        for (int i = 0; i < 3; ++i)
            if (quads(t, i) != other.quads(t, i))
                return false;
        if (checkAlmostNormal)
            for (int i = 0; i < 3; ++i)
                if (octs(t, i) != other.octs(t, i))
                    return false;
    }
    return true;
}

std::weak_ordering NormalSurface::operator <=> (const NormalSurface& rhs)
        const {
    size_t nTet = triangulation_->size();
    if (auto c = nTet <=> rhs.triangulation_->size(); c != 0)
        return c;

    bool checkAlmostNormal =
        (enc_.storesOctagons() || rhs.enc_.storesOctagons());

    for (size_t t = 0; t < nTet; ++t) {
        for (int i = 0; i < 4; ++i)
            if (auto c = triangles(t, i) <=> rhs.triangles(t, i); c != 0)
                return c;
        for (int i = 0; i < 3; ++i)
            if (auto c = quads(t, i) <=> rhs.quads(t, i); c != 0)
                return c;
        if (checkAlmostNormal)
            for (int i = 0; i < 3; ++i)
                if (auto c = octs(t, i) <=> rhs.octs(t, i); c != 0)
                    return c;
    }

    // The surfaces are equal.
    return std::weak_ordering::equivalent;
}

bool NormalSurface::embedded() const {
    size_t nTets = triangulation_->size();

    for (size_t tet = 0; tet < nTets; ++tet) {
        int found = 0;
        for (int type = 0; type < 3; ++type)
            if (quads(tet, type) > 0)
                ++found;
        if (enc_.storesOctagons())
            for (int type = 0; type < 3; ++type)
                if (octs(tet, type) > 0)
                    ++found;
        if (found > 1)
            return false;
    }
    return true;
}

bool NormalSurface::locallyCompatible(const NormalSurface& other) const {
    size_t nTets = triangulation_->size();

    for (size_t tet = 0; tet < nTets; ++tet) {
        int found = 0;
        for (int type = 0; type < 3; ++type)
            if (quads(tet, type) > 0 || other.quads(tet, type) > 0)
                ++found;
        for (int type = 0; type < 3; ++type)
            if (octs(tet, type) > 0 || other.octs(tet, type) > 0)
                ++found;
        if (found > 1)
            return false;
    }
    return true;
}

void NormalSurface::calculateOctPosition() const {
    if (! enc_.storesOctagons()) {
        octPosition_ = DiscType();
        return;
    }

    size_t nTets = triangulation_->size();
    for (size_t tetIndex = 0; tetIndex < nTets; ++tetIndex)
        for (int type = 0; type < 3; ++type)
            if (octs(tetIndex, type) != 0) {
                octPosition_ = DiscType(tetIndex, type);
                return;
            }

    octPosition_ = DiscType();
    return;
}

void NormalSurface::calculateEulerChar() const {
    LargeInteger ans; // initialised to zero

    // Add vertices.
    size_t tot = triangulation_->countEdges();
    for (size_t index = 0; index < tot; index++)
        ans += edgeWeight(index);

    // Subtract edges.
    tot = triangulation_->countTriangles();
    for (size_t index = 0; index < tot; index++)
        for (int type = 0; type < 3; type++)
            ans -= arcs(index, type);

    // Add faces.
    tot = triangulation_->size();
    for (size_t index = 0; index < tot; index++) {
        for (int type = 0; type < 4; type++)
            ans += triangles(index, type);
        for (int type = 0; type < 3; type++)
            ans += quads(index, type);
        if (enc_.storesOctagons())
            for (int type = 0; type < 3; type++)
                ans += octs(index, type);
    }

    // Done!
    eulerChar_ = ans;
}

void NormalSurface::calculateSpunEulerChar() const {
    if (static_cast<bool>(octPosition())) {
        // At present, we require that there are no octagons.
        throw FailedPrecondition("Cannot compute Euler characteristic for a "
                "non-compact surface that has octagons");
    }

    // The remaining preconditions (triangulation is oriented and all vertex
    // links are tori) should guarantee that a boundary-null angle structure
    // exists. At present, these preconditions are all automatically checked
    // by boundaryNullAngleStructure(), so we simply pass on any
    // FailedPrecondition exceptions that this throws. Likewise, we pass on
    // any UnsolvedCase exceptions that it throws.
    const AngleStructure& angles(
            triangulation().boundaryNullAngleStructure() );

    // Using the combinatorial Gauss-Bonnet formula, we can compute the Euler
    // characteristic by, in effect, taking the dot product of the angles
    // vector with the quad coordinate vector.
    Rational ans;   // Initialised to zero
    for (size_t tetIndex = 0; tetIndex < triangulation().size(); ++tetIndex) {
        for ( int quadType = 0; quadType < 3; ++quadType ) {
            LargeInteger quadCount = quads( tetIndex, quadType );
            if (quadCount.isInfinite())
                throw FailedPrecondition("Cannot compute Euler characteristic "
                    "with infinitely many quadrilaterals");
            else if (! quadCount.isZero())
                ans -= angles.angle( tetIndex, quadType ) * Rational(quadCount);
        }
    }

    // Euler characteristic is always an integer, and Rationals are always
    // stored in lowest terms with non-negative denominator.
    assert( ans.denominator() == Integer::one );
    eulerChar_ = LargeInteger( ans.numerator() );
}

void NormalSurface::calculateSpunBoundaries() const {
    Matrix<Integer> bdryIntersections;
    try {
        auto s = triangulation().isSnapPea();
        if (s)
            bdryIntersections = boundaryIntersectionsInternal(*s);
        else {
            // Use a static_cast to ensure we are using the Triangulation<3>
            // equality test.
            SnapPeaTriangulation tmp(triangulation());
            if (tmp.isNull())
                throw SnapPeaIsNull( "SnapPea produced a null triangulation "
                    "when computing the boundary of a spun-normal surface" );
            if (static_cast<const Triangulation<3>&>(tmp) != triangulation())
                throw UnsolvedCase( "SnapPea retriangulated when attempting "
                    "to compute the boundary of a spun-normal surface" );

            // The following call will not throw SnapPeaIsNull, since we just
            // checked for that ourselves.
            bdryIntersections = boundaryIntersectionsInternal(tmp);
        }
    } catch (const FailedPrecondition&) {
        // Assuming the surface is indeed non-compact, the preconditions for
        // boundaryIntersectionsInternal() are equivalent to the preconditions
        // for countBoundaries(), so we can just rethrow.
        throw;
    }

    // Sum up the number of boundary curves contributed by each cusp.
    Integer total = 0;
    for (size_t r = 0; r < bdryIntersections.rows(); ++r) {
        total += bdryIntersections(r, 0).gcd(
                bdryIntersections(r, 1) );
    }
    boundaries_ = total;
}

void NormalSurface::calculateRealBoundary() const {
    // Precondition: boundaries_ currently holds no value.
    // This means that, if we do detect boundary, it is safe to set boundaries_
    // to -1 (indicating the presence of real boundary but an unknown number of
    // boundary components).
    if (triangulation_->isClosed()) {
        boundaries_ = 0;
        return;
    }

    // Get a local reference to the triangulation so we do not have to
    // repeatedly bounce through the snapshot.
    const Triangulation<3>& tri(*triangulation_);
    size_t tot = tri.size();
    for (size_t index = 0; index < tot; index++) {
        const Tetrahedron<3>* tet = tri.tetrahedron(index);
        if (tet->hasBoundary()) {
            // Check for disk types with boundary
            for (int type=0; type<3; type++)
                if (quads(index, type) > 0) {
                    boundaries_ = -1;
                    return;
                }
            if (enc_.storesOctagons())
                for (int type=0; type<3; type++)
                    if (octs(index, type) > 0) {
                        boundaries_ = -1;
                        return;
                    }
            for (int type=0; type<4; type++)
                if (triangles(index, type) > 0) {
                    // Make sure the triangle actually hits the
                    // boundary.
                    for (int face=0; face<4; face++) {
                        if (face == type)
                            continue;
                        if (! tet->adjacentTetrahedron(face)) {
                            boundaries_ = -1;
                            return;
                        }
                    }
                }
        }
    }
    boundaries_ = 0;
}

Matrix<Integer> NormalSurface::boundaryIntersections() const {
    // Make sure this is really a SnapPea triangulation.
    // This enforces the extra precondition which is not required by the
    // internal implementation.
    auto s = triangulation().isSnapPea();
    if (! s)
        throw FailedPrecondition("NormalSurface::boundaryIntersections() "
            "requires the triangulation to be a SnapPeaTriangulation");
    return boundaryIntersectionsInternal(*s);
}

Matrix<Integer> NormalSurface::boundaryIntersectionsInternal(
        const SnapPeaTriangulation& use) const {
    // Check the preconditions (except for finitely many quadrilaterals, which
    // we check later).
    if (use.isNull())
        throw SnapPeaIsNull( "SnapPea produced a null triangulation when "
            "computing the boundary of a spun-normal surface" );
    if (! triangulation().isOriented())
        throw FailedPrecondition("The triangulation must be oriented to "
            "compute the boundary of a spun-normal surface");
    if (enc_.storesOctagons())
        throw FailedPrecondition("Cannot work with almost normal surface "
            "encodings when computing the boundary of a spun-normal surface");
    for (Vertex<3>* v : triangulation().vertices())
        if (! (v->isIdeal() && v->isLinkOrientable() &&
                v->linkEulerChar() == 0))
            throw FailedPrecondition("All vertex links must be tori to "
                "compute the boundary of a spun-normal surface");

    // Note: slopeEquations() throws SnapPeaIsNull if we have a
    // null SnapPea triangulation.
    Matrix<Integer> equations = use.slopeEquations();

    size_t cusps = equations.rows() / 2;
    size_t numTet = use.size();
    Matrix<Integer> slopes(cusps, 2);
    for(size_t i = 0; i < cusps; ++i) {
        Integer meridian; // constructor sets this to 0
        Integer longitude; // constructor sets this to 0
        // Note: we are converting from LargeInteger to Integer below.
        for(size_t j = 0; j < numTet; ++j) {
            for (size_t i = 0; i < 3; ++i) {
                {
                    LargeInteger q = quads(j, quadSeparating[0][i + 1]);
                    if (q.isInfinite())
                        throw FailedPrecondition("Attempting to compute the "
                            "boundary of a normal surface with infinitely "
                            "many quadrilaterals");
                    meridian.addProduct(equations(2*i, 3*j + i), std::move(q));
                }
                {
                    LargeInteger q = quads(j, quadSeparating[0][i + 1]);
                    if (q.isInfinite())
                        throw FailedPrecondition("Attempting to compute the "
                            "boundary of a normal surface with infinitely "
                            "many quadrilaterals");
                    longitude.addProduct(equations(2*i+1, 3*j + i),
                        std::move(q));
                }
            }
        }
        slopes(i, 0) = meridian;
        slopes(i, 1) = longitude;
    }
    return slopes;
}

void NormalSurface::writeXMLData(std::ostream& out, FileFormat format,
        const NormalSurfaces* list) const {
    using regina::xml::xmlEncodeSpecialChars;
    using regina::xml::xmlValueTag;

    bool stripTriangles = (format == FileFormat::XmlGen2 && list &&
        enc_.storesTriangles() &&
        ! NormalEncoding(list->coords()).storesTriangles());

    if (! stripTriangles) {
        // Write the opening tag including vector length.
        size_t vecLen = vector_.size();
        out << "  <surface";
        if (format != FileFormat::XmlGen2)
            out << " enc=\"" << enc_.intValue() << '\"';
        out << " len=\"" << vecLen << '\"';
        if (format == FileFormat::XmlGen2 || ! name_.empty())
            out << " name=\"" << xmlEncodeSpecialChars(name_) << '\"';
        out << '>';

        // Write all non-zero entries.
        for (size_t i = 0; i < vecLen; i++) {
            LargeInteger entry = vector_[i];
            if (entry != 0)
                out << ' ' << i << ' ' << entry;
        }
    } else {
        // We know this is FileFormat::XmlGen2.
        int oldBlock = enc_.block();
        int newBlock = oldBlock - 4;
        size_t nBlocks = vector_.size() / oldBlock;

        out << "  <surface len=\"" << (nBlocks * newBlock) << "\""
            " name=\"" << xmlEncodeSpecialChars(name_) << "\">";

        for (size_t i = 0; i < nBlocks; ++i)
            for (int j = 0; j < newBlock; ++j) {
                LargeInteger entry = vector_[(i * oldBlock) + j + 4];
                if (entry != 0)
                    out << ' ' << ((i * newBlock) + j) << ' ' << entry;
            }
    }

    // Write properties.
    if (eulerChar_.has_value())
        out << "\n\t" << xmlValueTag("euler", *eulerChar_);
    if (orientable_.has_value())
        out << "\n\t" << xmlValueTag("orbl", *orientable_);
    if (compact_.has_value())
        out << "\n\t" << xmlValueTag("compact", *compact_);

    // Write the closing tag.
    out << " </surface>\n";
}

NormalSurface NormalSurface::operator + (const NormalSurface& rhs) const {
    // First work out the vector sum.
    //
    // Given our current conditions on vector storage, the underlying
    // integer vectors should both store triangles and quadrilaterals.
    // The only possible difference is wrt storing octagons.
    //
    if (enc_.storesOctagons() == rhs.enc_.storesOctagons()) {
        return NormalSurface(triangulation_, enc_ + rhs.enc_,
            vector_ + rhs.vector_);
    } else if (enc_.storesOctagons()) {
        // We must have (blocks of 10 + blocks of 7).
        Vector<LargeInteger> v = vector_;
        size_t posLeft = 0, posRight = 0;
        while (posLeft < vector_.size()) {
            for (int i = 0; i < 7; ++i)
                v[posLeft++] += rhs.vector_[posRight++];
            posLeft += 3;
        }
        return NormalSurface(triangulation_, enc_ + rhs.enc_, std::move(v));
    } else {
        // We must have (blocks of 7 + blocks of 10).
        Vector<LargeInteger> v = rhs.vector_;
        size_t posLeft = 0, posRight = 0;
        while (posRight < rhs.vector_.size()) {
            for (int i = 0; i < 7; ++i)
                v[posRight++] += vector_[posLeft++];
            posRight += 3;
        }
        return NormalSurface(triangulation_, enc_ + rhs.enc_, std::move(v));
    }
}

NormalSurface NormalSurface::operator * (const LargeInteger& coeff) const {
    NormalSurface ans(triangulation_, enc_, vector_ * coeff);

    if (coeff == 0) {
        ans.octPosition_ = {};
        ans.eulerChar_ = 0;
        ans.components_ = 0;
        ans.boundaries_ = 0;
        ans.orientable_ = true;
        ans.twoSided_ = true;
        ans.compact_ = true;
        ans.linkOf_ = 0; /* need to recompute */
    } else {
        // Deduce some basic properties.
        ans.octPosition_ = octPosition_;
        if (eulerChar_.has_value())
            ans.eulerChar_ = (*eulerChar_) * coeff;
        ans.compact_ = compact_;
        ans.linkOf_ = linkOf_;

        // For some properties we can deduce partial information.
        if (boundaries_.has_value())
            ans.boundaries_ = (*boundaries_ == 0 ? 0 : -1);

        // The following three properties can potentially be used together to
        // deduce how they change in the result.  However, until we sit down
        // and check through all possible cases, we just mark them as unknown.

        // TODO: ans.orientable_, ans.twoSided_, ans.components_

        // And some other properties are best left recalculated.
    }

    return ans;
}

NormalSurface& NormalSurface::operator *= (const LargeInteger& coeff) {
    vector_ *= coeff;

    // Update properties of the surface where necessary:
    if (coeff == 0) {
        octPosition_ = {};
        eulerChar_ = 0;
        components_ = 0;
        boundaries_ = 0;
        orientable_ = true;
        twoSided_ = true;
        compact_ = true;
        linkOf_ = 0; /* need to recompute */
    } else {
        // Some properties change, and we know how:
        if (eulerChar_.has_value())
            *eulerChar_ *= coeff;

        // Some properties might change, and we will leave them to be
        // recomputed:
        components_.reset();
        orientable_.reset();
        twoSided_.reset();

        // For some properties we can preserve partial information.
        if (boundaries_.has_value() && *boundaries_ > 0)
            boundaries_ = -1;

        // All other properties are preserved:
        // - octPosition_, compact_, linkOf_
    }

    return *this;
}

LargeInteger NormalSurface::scaleDown() {
    LargeInteger ans = vector_.scaleDown();

    // Update properties of the surface where necessary:
    if (eulerChar_.has_value())
        eulerChar_->divByExact(ans);

    // Some properties might change, and we will leave them to be
    // recomputed:
    components_.reset();
    orientable_.reset();
    twoSided_.reset();

    // For some properties we can preserve partial information.
    if (boundaries_.has_value() && *boundaries_ > 0)
        boundaries_ = -1;

    // All other properties are preserved:
    // - octPosition_, compact_, linkOf_

    return ans;
}

NormalSurface NormalSurface::removeOcts() const {
    // Work out which tetrahedra will need to be expanded, and in which
    // directions.

    const Triangulation<3>& tri(*triangulation_);
    size_t n = tri.size();

    size_t nExpand = 0;
    auto* expand = new std::pair<size_t, int>[n];

    for (size_t i = 0; i < n; ++i)
        for (int j = 0; j < 3; ++j)
            if (octs(i, j) != 0) {
                expand[nExpand++] = { i, j };
                // There should be no other octagon types in this tetrahedron.
                break;
            }

    // Prepare a new normal surface vector, and copy all the original
    // triangle/quadrilateral coordinates across.
    NormalEncoding newEnc = enc_.withoutOctagons();
    int block = newEnc.block();
    Vector<LargeInteger> v((tri.size() + 2 * nExpand) * block);

    for (size_t i = 0; i < n; ++i) {
        // The block for tetrahedron i in the new surface should be a
        // prefix of the block for tetrahedron i in the original surface,
        // since octagons are always stored last.
        for (int j = 0; j < block; ++j)
            v[block * i + j] = vector_[enc_.block() * i + j];
    }

    if (nExpand == 0) {
        // We can just use the original triangulation.
        delete[] expand;
        return NormalSurface(triangulation_, newEnc, std::move(v));
    }

    // Now we retriangulate.
    //
    // For a tetrahedron T containing octagon type k, we replace it with
    // three tetrahedra A=B=C:
    // - Both A and C will follow the original vertex numbering of T;
    // - A will contain the original edge k, and C will contain the original
    //   edge (5-k);
    // - The gluings A=B and B=C will each use a pair swap that exchanges
    //   the vertex numbers of the internal degree two edge between A and B;
    // - B will take the place of T in the original tetrahedron numbering,
    //   and A and C will be appended to the end of the tetrahedron list.

    Triangulation<3> retri(tri, true, false /* throw away any locks */);

    for (size_t i = 0; i < nExpand; ++i) {
        Tetrahedron<3>* a = retri.newTetrahedron();
        Tetrahedron<3>* b = retri.tetrahedron(expand[i].first);
        Tetrahedron<3>* c = retri.newTetrahedron();

        // The two faces on either side of edge k (where k is the oct type):
        int aExt[2] = { Edge<3>::edgeVertex[5-expand[i].second][0],
            Edge<3>::edgeVertex[5-expand[i].second][1] };

        // The two faces on either side of edge 5-k:
        int cExt[2] = { Edge<3>::edgeVertex[expand[i].second][0],
            Edge<3>::edgeVertex[expand[i].second][1] };

        // Fix the external gluings for a/c first.
        for (int j = 0; j < 2; ++j) {
            if (auto adj = b->adjacentTetrahedron(aExt[j])) {
                auto gluing = b->adjacentGluing(aExt[j]);
                b->unjoin(aExt[j]);
                if (adj == b) {
                    if (gluing[aExt[j]] == aExt[j ^ 1])
                        a->join(aExt[j], a, gluing);
                    else
                        a->join(aExt[j], c, gluing);
                } else
                    a->join(aExt[j], adj, gluing);
            }
        }
        for (int j = 0; j < 2; ++j) {
            if (auto adj = b->adjacentTetrahedron(cExt[j])) {
                auto gluing = b->adjacentGluing(cExt[j]);
                b->unjoin(cExt[j]);
                if (adj == b) {
                    if (gluing[cExt[j]] == cExt[j ^ 1])
                        c->join(cExt[j], c, gluing);
                    else
                        c->join(cExt[j], a, gluing);
                } else
                    c->join(cExt[j], adj, gluing);
            }
        }

        // Now make the internal gluings to b.
        Perm<4> bSwap(aExt[0], aExt[1]);
        b->join(cExt[0], a, bSwap);
        b->join(cExt[1], a, bSwap);
        b->join(aExt[0], c, bSwap);
        b->join(aExt[1], c, bSwap);

        // Work out the corresponding coordinates for the isotopic surface.

        // Remember:
        // - Normal surfaces always explicitly store triangles and quads in
        //   their internal vectors; see the NormalSurface docs for details.
        // - We can assume that this surface does not have any *quads* in
        //   the tetrahedron being processed, since it is known to have
        //   octagons and the surface is assumed to be embedded.

        LargeInteger nOcts = octs(expand[i].first, expand[i].second);

        // First fix and propagate the triangle coordinates from the
        // original tetrahedron.
        for (int j = 0; j < 4; ++j)
            v[block * a->index() + j] = v[block * c->index() + j] =
                v[block * b->index() + j];
        v[block * b->index() + aExt[0]].swap(v[block * b->index() + aExt[1]]);

        // Now sort out the octagons of the original tetrahedron.
        // These become quadrilaterals of b of the same type, as well as
        // triangles of a/c.
        v[block * b->index() + 4 + expand[i].second] += nOcts;
        v[block * a->index() + cExt[0]] += nOcts;
        v[block * a->index() + cExt[1]] += nOcts;
        v[block * c->index() + aExt[0]] += nOcts;
        v[block * c->index() + aExt[1]] += nOcts;
    }

    delete[] expand;

    // At this point, retri will be destroyed but the surface ans will
    // take a deep copy via the snapshot mechanism.
    return NormalSurface(retri, newEnc, std::move(v));
}

} // namespace regina

