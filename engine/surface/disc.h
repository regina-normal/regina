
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

/*! \file surface/disc.h
 *  \brief Deals with sets of normal discs in a normal surface.
 */

#ifndef __REGINA_DISC_H
#ifndef __DOXYGEN
#define __REGINA_DISC_H
#endif

#include <array>
#include <iterator>
#include "regina-core.h"
#include "surface/normalsurface.h"
#include "triangulation/dim3.h"

ENSURE_ESSENTIAL_REGINA_HEADERS

namespace regina {

/**
 * Specifies a single normal or almost normal disc within a normal or
 * almost normal surface.
 *
 * There are 10 disc _types_ within each tetrahedron.  In contrast to the
 * flexibility offered by DiscType, here in DiscSpec we insist on a fixed
 * numbering scheme:
 *
 * - disc types 0-3 represent triangle types 0-3 respectively;
 * - disc types 4-6 represent quadrilateral types 0-2 respectively;
 * - disc types 7-9 represent octagon types 0-2 respectively.
 *
 * For each disc type within each tetrahedron, the individual discs are
 * numbered from 0 upwards:
 *
 * - triangular discs are numbered outwards from the vertex they surround;
 * - quadrilateral and octagonal discs are numbered outwards away from
 *   vertex 0 of the tetrahedron.
 *
 * A major limitation of DiscSpec is that, unlike the NormalSurface class, it
 * does _not_ use arbitrary precision integers: instead the number of discs of
 * each type within each tetrahedron is assumed to fit inside a native `size_t`.
 * This is because the purpose of this class is to support algorithms that
 * iterate through all discs in a surface (e.g., naïve orientability testing,
 * or triangulation of normal hypersurfaces).  In such applications, if you
 * have more discs than can fit inside a `size_t` then your algorithm has no
 * chance of finishing within any practical time or memory bounds.
 *
 * This class is fully compatible with almost normal surfaces: any mention of
 * "normal discs" or "normal surfaces" in the class documentation includes the
 * almost normal case also.
 *
 * This class can only be used with _embedded_ normal surfaces.
 *
 * These objects are small enough to pass by value and swap with std::swap(),
 * with no need for any specialised move operations or swap functions.
 *
 * \pre The number of normal discs of a particular type in a particular
 * tetrahedron can be represented by a native `size_t`.
 *
 * \ingroup surface
 */
struct DiscSpec {
    size_t tetIndex;
        /**< The index in the triangulation of the tetrahedron
             containing the disc. */
    int type;
        /**< The disc type; this is between 0 and 9 inclusive, as described
             in the \a DiscSpec class notes. */
    size_t number;
        /**< Specifies which disc of the particular type in the
             particular tetrahedron is being referred to; discs
             are numbered as described in the \a DiscSpec class notes. */

    /**
     * Creates a new uninitialised disc specifier.
     */
    DiscSpec() = default;

    /**
     * Creates a new disc specifier containing the given values.
     *
     * \param newTetIndex the index in the triangulation of the tetrahedron
     * containing the disc.
     * \param newType the disc type; this is between 0 and 9 inclusive,
     * as described in the \a DiscSpec class notes.
     * \param newNumber specifies which disc of the particular type in the
     * particular tetrahedron is being referred to; discs are numbered
     * as described in the \a DiscSpec class notes.
     */
    DiscSpec(size_t newTetIndex, int newType, size_t newNumber) :
            tetIndex(newTetIndex), type(newType), number(newNumber) {
    }

    /**
     * Creates a new clone of the given disc specifier.
     */
    DiscSpec(const DiscSpec&) = default;

    /**
     * Copies the values from the given disc specifier into this specifier.
     *
     * \return a reference to this disc specifier.
     */
    DiscSpec& operator = (const DiscSpec&) = default;

    /**
     * Determines if this and the given disc specifier contain identical
     * information.
     *
     * \return `true` if and only if this and the given disc specifier
     * contain identical information.
     */
    bool operator == (const DiscSpec&) const = default;

    friend std::ostream& operator << (std::ostream& out, const DiscSpec& spec);
};

/**
 * Writes the given disc specifier to the given output stream.
 * The disc specifier will be written as a triple
 * `(tetIndex, type, number)`.
 *
 * \param out the output stream to which to write.
 * \param spec the disc specifier to write.
 * \return a reference to \a out.
 *
 * \ingroup surface
 */
inline std::ostream& operator << (std::ostream& out, const DiscSpec& spec) {
    return out << spec.tetIndex << ':' << spec.type << " #" << spec.number;
}

/**
 * Determines whether or not normal discs of the given type are
 * numbered away from the given vertex.
 *
 * Octagonal almost normal discs are also supported by this routine.
 *
 * \param discType the normal disc type under consideration; this
 * should be between 0 and 9 inclusive, as described by the DiscSpec
 * class notes.
 * \param vertex the vertex under consideration; this should be
 * between 0 and 3 inclusive.
 * \return `true` if normal discs of the given type are
 * numbered away from the given vertex, or `false` if they are
 * numbered towards the given vertex.
 *
 * \ingroup surface
 */
inline bool numberDiscsAwayFromVertex(int discType, int vertex) {
    if (discType < 4)
        return (vertex == discType);
    return (vertex == 0 || vertex == quadPartner[(discType - 1) % 3][0]);
}

/**
 * Determines whether or not the natural boundary orientation of a normal
 * disc of the given type follows the given directed normal arc.
 * Natural boundary orientation is defined by arrays regina::triDiscArcs,
 * regina::quadDiscArcs and regina::octDiscArcs.
 *
 * Octagonal almost normal discs are also supported by this routine.
 *
 * \pre The given normal arc lies on a normal or almost normal disc of the
 * given type.
 *
 * \param discType the normal disc type under consideration; this should
 * be between 0 and 9 inclusive, as described by the DiscSpec class
 * notes.
 * \param vertex the vertex about which the normal arc runs.
 * \param edgeStart the start vertex of the edge to which the normal arc
 * is parallel.
 * \param edgeEnd the end vertex of the edge to which the normal arc is
 * parallel.
 *
 * \ingroup surface
 */
inline bool discOrientationFollowsEdge(int discType, int vertex,
        int edgeStart, int edgeEnd) {
    // It is important that this implementation remains in sync with the
    // orientation choices made in the hard-coded arrays triDiscArcs[],
    // quadDiscArcs[], and octDiscArcs[].
    bool even = Perm<4>(vertex, edgeStart, edgeEnd,
        6 - vertex - edgeStart - edgeEnd).sign() > 0;

    if (discType < 4) // tri disc
        return even;

    // Quad / oct discs (which both follow a similar logic):
    if (discType < 7)
        discType -= 4;
    else
        discType -= 7;
    return even == (vertex == regina::quadDefn[discType][0] ||
            vertex == regina::quadDefn[discType][1]);
}

/**
 * Stores data of type \c T for every normal or almost normal disc inside a
 * single tetrahedron.
 *
 * This class is fully compatible with almost normal surfaces: any mention of
 * "normal discs" or "normal surfaces" in the class documentation includes the
 * almost normal case also.
 *
 * This class can only be used with _embedded_ normal surfaces.
 *
 * This class implements C++ move semantics and adheres to the C++ Swappable
 * requirement.  It is designed to avoid deep copies wherever possible,
 * even when passing or returning objects by value.
 *
 * \tparam T the type of data to store alongside each normal disc.
 *
 * \warning The class constructor will allocate memory according to the number
 * of normal discs.  If the normal coordinates are enormous then you may run
 * out of memory, and if they are so large that they cannot even be converted
 * to type `size_t` then the constructor will throw an IntegerOverflow
 * exception.
 *
 * \nopython
 *
 * \ingroup surface
 */
template <std::semiregular T>
class DiscSetTetData {
    public:
        /**
         * The type of data being stored alongside each normal disc.
         */
        using Data = T;

    protected:
        std::array<FixedArray<T>, 10> data_;
            /**< Stores the data for each disc: element `data_[i][j]` stores
                 the data for the *i*th disc of the *j*th type. */

    public:
        /**
         * Creates a new disc set corresponding to the discs of the given
         * normal surface that lie within the given tetrahedron.  The type \a T
         * data for each disc will be initialised using the default constructor.
         *
         * \pre The given surface is embedded.
         *
         * \exception IntegerOverflow The given surface has normal coordinates
         * so large that the number of discs of some type cannot fit into a
         * native C++ `size_t`.  Note that in such a situation the necessary
         * type \a T data cannot possibly fit within memory.
         *
         * \param surface the normal surface whose discs we shall use.
         * \param tetIndex the index in the triangulation of the
         * tetrahedron that our discs must lie in; this must be between
         * 0 and `tri.size()-1` inclusive, where `tri` is the
         * triangulation containing the given normal surface.
         */
        DiscSetTetData(const NormalSurface& surface,
                size_t tetIndex) {
            // Note: These calls to safeValue() could throw an IntegerOverflow.
            for (int i=0; i<4; i++)
                data_[i] = FixedArray<T>(
                    surface.triangles(tetIndex, i).safeValue<size_t>());
            for (int i=4; i<7; i++)
                data_[i] = FixedArray<T>(
                    surface.quads(tetIndex, i - 4).safeValue<size_t>());
            for (int i=7; i<10; i++)
                data_[i] = FixedArray<T>(
                    surface.octs(tetIndex, i - 7).safeValue<size_t>());
        }
        /**
         * Creates a new disc set corresponding to the discs of the given
         * normal surface that lie within the given tetrahedron.  The type \a T
         * data for each disc will be initialised to the given value.
         *
         * \pre The given surface is embedded.
         *
         * \exception IntegerOverflow The given surface has normal coordinates
         * so large that the number of discs of some type cannot fit into a
         * native C++ `size_t`.  Note that in such a situation the necessary
         * type \a T data cannot possibly fit within memory.
         *
         * \param surface the normal surface whose discs we shall use.
         * \param tetIndex the index in the triangulation of the
         * tetrahedron that our discs must lie in; this must be between
         * 0 and `tri.size()-1` inclusive, where `tri` is the
         * triangulation containing the given normal surface.
         * \param initValue the value to assign to the data for each disc.
         */
        DiscSetTetData(const NormalSurface& surface,
                size_t tetIndex, const T& initValue) {
            // Note: These calls to safeValue() could throw an IntegerOverflow.
            for (int i=0; i<4; i++)
                data_[i] = FixedArray<T>(
                    surface.triangles(tetIndex, i).safeValue<size_t>(),
                    initValue);
            for (int i=4; i<7; i++)
                data_[i] = FixedArray<T>(
                    surface.quads(tetIndex, i - 4).safeValue<size_t>(),
                    initValue);
            for (int i=7; i<10; i++)
                data_[i] = FixedArray<T>(
                    surface.octs(tetIndex, i - 7).safeValue<size_t>(),
                    initValue);
        }
        /**
         * Creates a new disc set where the number of discs of each type
         * is explicitly given.  The data for each disc will be initialised
         * using its default constructor.
         *
         * \param tri0 the number of triangular discs surrounding vertex 0.
         * \param tri1 the number of triangular discs surrounding vertex 1.
         * \param tri2 the number of triangular discs surrounding vertex 2.
         * \param tri3 the number of triangular discs surrounding vertex 3.
         * \param quad0 the number of quadrilateral discs of type 0.
         * \param quad1 the number of quadrilateral discs of type 1.
         * \param quad2 the number of quadrilateral discs of type 2.
         * \param oct0 the number of octahedral discs of type 0.
         * \param oct1 the number of octahedral discs of type 1.
         * \param oct2 the number of octahedral discs of type 2.
         */
        DiscSetTetData(size_t tri0, size_t tri1, size_t tri2, size_t tri3,
                size_t quad0, size_t quad1, size_t quad2,
                size_t oct0 = 0, size_t oct1 = 0, size_t oct2 = 0) :
                data_{tri0, tri1, tri2, tri3, quad0, quad1, quad2,
                    oct0, oct1, oct2} {
        }

        /**
         * Creates a new copy of the given disc set.  This will copy
         * all of the associated type \a T data.
         */
        DiscSetTetData(const DiscSetTetData&) = default;

        /**
         * Moves the contents of the given disc set (including all of the
         * associated type \a T data) into this new disc set.
         * This is a fast (constant time) operation.
         *
         * \param src the disc set to move from.
         */
        DiscSetTetData(DiscSetTetData&& src) noexcept = default;

        /**
         * Sets this to be a copy of the given disc set.  This will copy
         * all of the associated type \a T data.
         *
         * \return a reference to this disc set.
         */
        DiscSetTetData& operator = (const DiscSetTetData&) = default;

        /**
         * Moves the contents of the given disc set (including all of the
         * associated type \a T data) into this disc set.
         * This is a fast (constant time) operation.
         *
         * \param src the disc set to move from.
         * \return a reference to this disc set.
         */
        DiscSetTetData& operator = (DiscSetTetData&& src) noexcept = default;

        /**
         * Swaps the contents of this and the given disc set.
         *
         * \param other the disc set whose contents should be swapped with this.
         */
        void swap(DiscSetTetData& other) noexcept {
            data_.swap(other.data_);
        }

        /**
         * Determines whether this and the given set have the same
         * number of discs of each type, and contain the same associated data
         * for corresponding discs.
         *
         * This routine does not consider whether the two underlying
         * tetrahedra are the same; it merely compares the disc counts
         * and associated data within each set.
         *
         * \return `true` if and only if both sets are the same, as
         * described above.
         */
        bool operator == (const DiscSetTetData& other) const
            requires std::equality_comparable<T> = default;

        /**
         * Returns the number of discs of the given type inside this
         * tetrahedron.
         *
         * \param type the disc type to examine; this should be between 0 and 9
         * inclusive.  Disc types are outlined in the DiscSpec class notes
         * \return the number of discs of the given type inside this
         * tetrahedron.
         */
        size_t countDiscs(int type) const {
            return data_[type].size();
        }

        /**
         * Returns a read-only reference to the type \a T data associated
         * with the given normal disc.
         *
         * \param discType the relevant disc type; this should be between
         * 0 and 9 inclusive, as described in the DiscSpec class notes.
         * \param discNumber indicates which disc of the given type to access;
         * this should be between 0 and `countDiscs(discType)-1` inclusive.
         * \return a reference to the type \a T data associated with the given
         * disc.
         */
        const T& data(int discType, size_t discNumber) const {
            return data_[discType][discNumber];
        }

        /**
         * Returns a read-write reference to the type \a T data associated
         * with the given normal disc.
         *
         * \param discType the relevant disc type; this should be between
         * 0 and 9 inclusive, as described in the DiscSpec class notes.
         * \param discNumber indicates which disc of the given type to access;
         * this should be between 0 and `countDiscs(discType)-1` inclusive.
         * \return a reference to the type \a T data associated with the given
         * disc.
         */
        T& data(int discType, size_t discNumber) {
            return data_[discType][discNumber];
        }

        /**
         * Determines which normal arc of a given type in this tetrahedron
         * lies on the boundary of the given normal disc.
         *
         * A normal arc type is determined by a pair `(f, v)` with `f ≠ v`,
         * where \a f identifies a tetrahedron face, \a v identifies a vertex
         * on that face, and the arc itself runs across face \a f cutting off
         * vertex \a v.  This routine only takes \a v as an argument (not \a f),
         * since it can be shown that the computation is independent of \a f.
         *
         * Normal arcs of type `(f, v)` are indexed from 0 upwards, moving
         * away from the vertex \a v.
         *
         * \pre The given arc type actually corresponds to an arc on the
         * boundary of the given disc type.
         *
         * \param arcVertex the vertex \a v in the description of the arc type
         * (see above); this must be between 0 and 3 inclusive.
         * \param discType the type of the given normal disc; this must be
         * between 0 and 9 inclusive, as described in the DiscSpec class notes.
         * \param discNumber indicates which disc of the given type to examine;
         * this must be between 0 and `countDiscs(discType)-1` inclusive.
         * \return the index of the normal arc of the given arc type that lies
         * on the boundary of the given disc.
         */
        size_t arcFromDisc(int arcVertex, int discType, size_t discNumber)
                const {
            // Is it a triangle?
            if (discType < 4)
                return discNumber;

            // It's a quad or an octagon.
            // Note that there is at most one octagonal or quad type present
            // (since the surface must be embedded), so this must be it.
            if (arcVertex == 0 ||
                    arcVertex == quadPartner[(discType - 1) % 3][0])
                return countDiscs(arcVertex) + discNumber;
            else
                return countDiscs(arcVertex) + countDiscs(discType)
                    - discNumber - 1;
        }

        /**
         * Determines which normal disc in this tetrahedron meets the given
         * normal arc on the given tetrahedron face.
         *
         * A normal arc type is determined by a pair `(f, v)` with `f ≠ v`,
         * where \a f identifies a tetrahedron face, \a v identifies a vertex
         * on that face, and the arc itself runs across face \a f cutting off
         * vertex \a v.
         *
         * Normal arcs of type `(f, v)` are indexed from 0 upwards, moving
         * away from the vertex \a v.
         *
         * \pre The given normal arc actually exists on the boundary of this
         * set of normal discs.
         *
         * \param arcFace the face \a f indicating the arc type, as discussed
         * above; this must be between 0 and 3 inclusive.
         * \param arcVertex the vertex \a v indicating the arc type, as
         * discussed above; this must be between 0 and 3 inclusive, and must
         * be different from \a arcFace.
         * \param arcNumber the index that indicates _which_ normal arc of the
         * given type to examine.
         * \return a pair `(discType, discNumber)`, where \a discType indicates
         * a normal disc type (between 0 and 9 inclusive), and \a discNumber
         * indicates which disc of that type meets the given normal arc
         * (between 0 and `countDiscs(discType)-1` inclusive).
         */
        std::pair<int, size_t> discFromArc(int arcFace, int arcVertex,
                size_t arcNumber) const {
            // Is it a triangle?
            if (arcNumber < countDiscs(arcVertex))
                return { arcVertex, arcNumber };

            // It's a quad or an octagon.
            // Note that there is at most one octagonal or quad type present
            // (since the surface must be embedded), so this must be it.
            int discType;
            if (countDiscs(quadSeparating[arcVertex][arcFace] + 4) > 0)
                discType = quadSeparating[arcVertex][arcFace] + 4;
            else if (countDiscs(quadMeeting[arcVertex][arcFace][0] + 7) > 0)
                discType = quadMeeting[arcVertex][arcFace][0] + 7;
            else
                discType = quadMeeting[arcVertex][arcFace][1] + 7;

            size_t discNumber;
            if (arcVertex == 0 ||
                    arcVertex == quadPartner[(discType - 1) % 3][0])
                discNumber = arcNumber - countDiscs(arcVertex);
            else
                discNumber = countDiscs(discType)
                    - (arcNumber - countDiscs(arcVertex)) - 1;

            return { discType, discNumber };
        }
};

/**
 * Swaps the contents of the two given disc sets.
 *
 * This global routine simply calls `DiscSetTetData<T>::swap()`; it is provided
 * so that DiscSetTetData meets the C++ Swappable requirements.
 *
 * \nopython
 *
 * \param a the first disc set whose contents should be swapped.
 * \param b the second disc set whose contents should be swapped.
 *
 * \ingroup surface
 */
template <std::semiregular T>
void swap(DiscSetTetData<T>& a, DiscSetTetData<T>& b) noexcept {
    a.swap(b);
}

/**
 * Stores data of type \a T for every normal or almost normal disc within a
 * particular normal or almost normal surface.
 *
 * This class is fully compatible with almost normal surfaces: any mention of
 * "normal discs" or "normal surfaces" in the class documentation includes the
 * almost normal case also.
 *
 * This class can only be used with _embedded_ normal surfaces.
 *
 * This class implements C++ move semantics and adheres to the C++ Swappable
 * requirement.  It is designed to avoid deep copies wherever possible,
 * even when passing or returning objects by value.
 *
 * \tparam T the type of data to store alongside each normal disc.
 *
 * \warning The class constructor will allocate memory according to the number
 * of normal discs.  If the normal coordinates are enormous then you may run
 * out of memory, and if they are so large that they cannot even be converted
 * to type `size_t` then the constructor will throw an IntegerOverflow
 * exception.
 *
 * \nopython
 *
 * \ingroup surface
 */
template <std::semiregular T>
class DiscSetSurfaceData {
    public:
        class DiscIterator;

    private:
        DiscSetTetData<T>** discSets;
            /**< The disc sets and associated data for each tetrahedron. */
        SnapshotRef<Triangulation<3>> triangulation_;
            /**< The triangulation in which the normal surface lives. */

    public:
        /**
         * Creates a new disc set corresponding to the discs of the
         * given normal surface.  The type \a T data for each disc will be
         * initialised using the default constructor.
         *
         * This disc set will be usable even if it outlives the given surface
         * and/or its underlying triangulation.  This is because it takes
         * a snapshot of the necessary information as it appears right now
         * (using Regina's snapshotting machinery, which only takes a
         * deep copy when absolutely necessary).
         *
         * \pre The given surface is embedded.
         *
         * \exception IntegerOverflow The given surface has normal coordinates
         * so large that the number of discs of some type cannot fit into a
         * native C++ `size_t`.  Note that in such a situation the necessary
         * type \a T data cannot possibly fit within memory.
         *
         * \param surface the normal surface whose discs we shall use.
         */
        DiscSetSurfaceData(const NormalSurface& surface) :
                triangulation_(surface.triangulation()) {
            size_t tot = triangulation_->size();
            if (tot) {
                discSets = new DiscSetTetData<T>*[tot];
                for (size_t index = 0; index < tot; index++)
                    discSets[index] = new DiscSetTetData<T>(surface, index);
            } else
                discSets = nullptr;
        }
        /**
         * Creates a new disc set corresponding to the discs of the given
         * normal surface.  The type \a T data for each disc will be
         * initialised to the given value.
         *
         * This disc set will be usable even if it outlives the given surface
         * and/or its underlying triangulation.  This is because it takes
         * a snapshot of the necessary information as it appears right now
         * (using Regina's snapshotting machinery, which only takes a
         * deep copy when absolutely necessary).
         *
         * \pre The given surface is embedded.
         *
         * \exception IntegerOverflow The given surface has normal coordinates
         * so large that the number of discs of some type cannot fit into a
         * native C++ `size_t`.  Note that in such a situation the necessary
         * type \a T data cannot possibly fit within memory.
         *
         * \param surface the normal surface whose discs we shall use.
         * \param initValue the value to assign to the data for each disc.
         */
        DiscSetSurfaceData(const NormalSurface& surface, const T& initValue) :
                triangulation_(surface.triangulation()) {
            size_t tot = triangulation_->size();
            if (tot) {
                discSets = new DiscSetTetData<T>*[tot];
                for (size_t index = 0; index < tot; index++)
                    discSets[index] = new DiscSetTetData<T>(
                        surface, index, initValue);
            } else
                discSets = nullptr;
        }

        /**
         * Creates a new copy of the given disc set.  This will copy
         * all of the associated type \a T data.
         *
         * \param src the disc set to copy.
         */
        DiscSetSurfaceData(const DiscSetSurfaceData& src) :
                triangulation_(src.triangulation_) {
            size_t tot = triangulation_->size();
            if (tot) {
                discSets = new DiscSetTetData<T>*[tot];
                for (size_t index = 0; index < tot; index++)
                    discSets[index] = new DiscSetTetData<T>(
                        *src.discSets[index]);
            } else
                discSets = nullptr;
        }

        /**
         * Moves the contents of the given disc set (including all of the
         * associated type \a T data) into this new disc set.
         * This is a fast (constant time) operation.
         *
         * \param src the disc set to move from.
         */
        DiscSetSurfaceData(DiscSetSurfaceData&& src) noexcept :
                discSets(src.discSets),
                triangulation_(std::move(src.triangulation_)) {
            src.discSets = nullptr;
        }

        /**
         * Destroys this set of discs and deallocates all associated memory.
         */
        ~DiscSetSurfaceData() {
            if (discSets) {
                size_t tot = countTetrahedra();
                for (size_t index = 0; index < tot; index++)
                    delete discSets[index];
                delete[] discSets;
            }
        }

        /**
         * Sets this to be a copy of the given disc set.  This will copy
         * all of the associated type \a T data.
         *
         * \param src the disc set to copy.
         * \return a reference to this disc set.
         */
        DiscSetSurfaceData& operator = (const DiscSetSurfaceData& src) {
            // The code below will break badly with self-assignment.
            if (std::addressof(src) == this)
                return *this;

            // Destroy the original data.
            // Note: we could optimise this if it is the same triangulation
            // (not deleting and reallocating the arrays).
            // However, we will leave this until if/when it actually matters.
            if (discSets) {
                size_t tot = countTetrahedra();
                for (size_t index = 0; index < tot; index++)
                    delete discSets[index];
                delete[] discSets;
            }

            triangulation_ = src.triangulation_;

            size_t tot = triangulation_->size();
            if (tot) {
                discSets = new DiscSetTetData<T>*[tot];
                for (size_t index = 0; index < tot; index++)
                    discSets[index] = new DiscSetTetData<T>(
                        *src.discSets[index]);
            } else
                discSets = nullptr;

            return *this;
        }

        /**
         * Moves the contents of the given disc set (including all of the
         * associated type \a T data) into this disc set.
         *
         * The running time of this operation is linear in the number of
         * tetrahedra from the _original_ triangulation (since the
         * underlying data for those tetrahedra will be destroyed immediately).
         *
         * \param src the disc set to move from.
         * \return a reference to this disc set.
         */
        DiscSetSurfaceData& operator = (DiscSetSurfaceData&& src) noexcept {
            // We destroy the original data now, since otherwise this
            // would require us to impose a constraint on the continued
            // lifespan of the original triangulation (which we need
            // during the destruction process).
            if (discSets) {
                size_t tot = countTetrahedra();
                for (size_t index = 0; index < tot; index++)
                    delete discSets[index];
                delete[] discSets;
            }

            discSets = src.discSets;
            triangulation_ = std::move(src.triangulation_);

            src.discSets = nullptr;
            return *this;
        }

        /**
         * Swaps the contents of this and the given disc set.
         *
         * \param other the disc set whose contents should be swapped with this.
         */
        void swap(DiscSetSurfaceData& other) noexcept {
            std::swap(discSets, other.discSets);
            triangulation_.swap(other.triangulation_);
        }

        /**
         * Determines whether this and the given set have the same
         * number of discs of each type in each tetrahedron, and contain the
         * same associated data for corresponding discs.
         *
         * This routine does not consider whether the two underlying
         * triangulations are the same; it merely compares the disc counts
         * and associated data within each set.  If the two disc sets
         * come from triangulations with different sizes, and/or
         * surfaces with different disc counts in one or more tetarhedra,
         * then this comparison will return `false`.
         *
         * \return `true` if and only if both sets are the same, as
         * described above.
         */
        bool operator == (const DiscSetSurfaceData& other) const
                requires std::equality_comparable<T> {
            if (triangulation_->size() != other.triangulation_->size())
                return false;
            for (size_t i = 0; i < triangulation_->size(); ++i)
                if ((*discSets[i]) != (*other.discSets[i]))
                    return false;
            return true;
        }

        /**
         * Returns the number of tetrahedra in the underlying triangulation.
         *
         * \return the number of tetrahedra.
         */
        size_t countTetrahedra() const {
            return triangulation_->size();
        }

        /**
         * Returns the number of discs of the given type inside the
         * given tetrahedron.
         *
         * \param tetIndex the index in the triangulation of the
         * tetrahedron to examine.
         * \param type the disc type to examine; this should be between 0 and 9
         * inclusive.  Disc types are outlined in the DiscSpec class notes.
         * \return the number of discs of the given type inside the
         * given tetrahedron.
         */
        size_t countDiscs(size_t tetIndex, int type) const {
            return discSets[tetIndex]->countDiscs(type);
        }

        /**
         * Returns a read-only reference to the type \a T data associated
         * with the given normal disc.
         *
         * \param disc the disc whose data we require; this must refer
         * to a disc within this disc set.
         * \return a reference to the type \a T data associated with the given
         * disc.
         */
        const T& data(const DiscSpec& disc) const {
            return discSets[disc.tetIndex]->data(disc.type, disc.number);
        }

        /**
         * Returns a read-write reference to the type \a T data associated
         * with the given normal disc.
         *
         * \param disc the disc whose data we require; this must refer
         * to a disc within this disc set.
         * \return a reference to the type \a T data associated with the given
         * disc.
         */
        T& data(const DiscSpec& disc) {
            return discSets[disc.tetIndex]->data(disc.type, disc.number);
        }

        /**
         * Determines which normal disc is adjacent to the given disc along
         * the given directed normal arc in the underlying normal surface.
         *
         * For a particular normal disc, a directed normal arc on its boundary
         * will be specified by a permutation \a p, where the arc cuts off
         * vertex `p[0]` and runs parallel to the directed edge from vertex
         * `p[1]` to `p[2]` of the enclosing tetrahedron.
         *
         * \param disc the given normal disc; this must be a disc in this
         * disc set.
         * \param arc identifies a directed normal arc on the boundary of the
         * given disc, as described above; this must indeed be an arc on the
         * boundary of the given disc, and it may point in either direction.
         * \return a pair `(adj, perm)`, where \a adj is the normal disc
         * adjacent to the given disc along the given arc, and \a perm
         * represents the same directed arc that was passed but expressed in
         * terms of the vertices of the adjacent tetrahedron.  This will be
         * \nullopt if there is no adjacent disc (i.e., if the given arc lies
         * on the triangulation boundary).
         */
        std::optional<std::pair<DiscSpec, Perm<4>>> adjacentDisc(
                const DiscSpec& disc, Perm<4> arc) const {
            const Tetrahedron<3>* tet = triangulation_->tetrahedron(
                disc.tetIndex);
            int arcFace = arc[3];
            if (tet->adjacentTetrahedron(arcFace) == nullptr)
                return std::nullopt;

            DiscSpec ans;
            ans.tetIndex = tet->adjacentTetrahedron(arcFace)->index();
            Perm<4> adjArc = tet->adjacentGluing(arcFace) * arc;

            size_t arcNumber = discSets[disc.tetIndex]->arcFromDisc(
                arc[0], disc.type, disc.number);
            std::tie(ans.type, ans.number) = discSets[ans.tetIndex]->
                discFromArc(adjArc[3], adjArc[0], arcNumber);

            return std::make_pair(ans, adjArc);
        }

        /**
         * Returns an iterator indicating the beginning of the range of all
         * normal discs in the underlying surface.
         *
         * These begin() and end() routines allow you to iterate through
         * all normal discs using a range-based `for` loop:
         *
         * \code{.cpp}
         * for (const DiscSpec& s : surfaceData) { ... }
         * \endcode
         *
         * \return the beginning of the range of all normal discs.
         */
        DiscIterator begin() const {
            return DiscIterator(*this);
        }
        /**
         * Returns an iterator indicating the end of the range of all
         * normal discs in the underlying surface.
         *
         * See begin() for further details.
         *
         * \return the end of the range of all normal discs.
         */
        DiscIterator end() const {
            DiscIterator ans(*this);
            ans.disc_.tetIndex = triangulation_->size();
            ans.disc_.type = 0;
            ans.disc_.number = 0;
            return ans;
        }

        /**
         * A forward iterator used for running through all normal discs in a
         * normal surface.
         *
         * For most iterator classes, Regina now uses specialisations of
         * std::iterator_traits to provide access to their associated types
         * (e.g., value_type).  However, this is not possible for
         * DiscSetSurfaceData::DiscIterator since DiscSetSurfaceData is
         * templated.  Therefore, for this iterator type, we continue to
         * provide these associated types directly as class members.
         */
        class DiscIterator {
            public:
                using value_type = DiscSpec;
                    /**< Indicates what type the iterator points to. */
                using iterator_category = std::forward_iterator_tag;
                    /**< Declares this to be a forward iterator type. */
                using difference_type = ptrdiff_t;
                    /**< The type obtained by subtracting iterators. */
                using pointer = const value_type*;
                    /**< A pointer to \a value_type. */
                using reference = const value_type&;
                    /**< A reference to \a value_type, as returned by the
                         dereference operator. */

            private:
                const DiscSetSurfaceData* discSet_;
                    /**< The disc set through which we are iterating. */
                DiscSpec disc_;
                    /**< The disc currently pointed to. */

            public:
                /**
                 * Creates a new uninitialised iterator.
                 * This iterator cannot be used or queried until either init()
                 * or the assignmemnt operator is called.
                 */
                DiscIterator() : discSet_(nullptr) {
                }
                /**
                 * Creates a new iterator pointing to the first disc in the
                 * given disc set.
                 *
                 * \param discSet the disc set used to initialise this iterator.
                 */
                DiscIterator(const DiscSetSurfaceData<T>& discSet) :
                        discSet_(&discSet), disc_(0, 0, 0) {
                    makeValid();
                }
                /**
                 * Creates a new copy of the given iterator.
                 */
                DiscIterator(const DiscIterator&) = default;

                /**
                 * Sets this to be a copy of the given iterator.
                 *
                 * \return a reference to this iterator.
                 */
                DiscIterator& operator = (const DiscIterator&) = default;

                /**
                 * Preincrement operator.
                 *
                 * \pre This iterator is not past-the-end.
                 *
                 * \return a reference to this iterator.
                 */
                DiscIterator& operator++() {
                    ++disc_.number;
                    makeValid();
                    return *this;
                }
                /**
                 * Postincrement operator.
                 *
                 * \pre This iterator is not past-the-end.
                 *
                 * \return a copy of this iterator before it was incremented.
                 */
                DiscIterator operator++(int) {
                    DiscIterator ans = *this;
                    ++disc_.number;
                    makeValid();
                    return ans;
                }
                /**
                 * Returns the normal disc that this iterator points to.
                 *
                 * \pre This iterator is not past-the-end.
                 *
                 * \return the current normal disc.
                 */
                const DiscSpec& operator *() const {
                    return disc_;
                }
                /**
                 * Determines if this iterator is dereferenceable or
                 * past-the-end.
                 *
                 * \return `true` if this iterator is dereferenceable, or
                 * `false` if it is past-the-end.
                 */
                operator bool() const {
                    return disc_.tetIndex != discSet_->countTetrahedra();
                }
                /**
                 * Determines if this and the given iterator are equal.
                 *
                 * Two iterators are considered equal only if (i) they were
                 * constructed from the same DiscSetSurface object (not two
                 * different DiscSetSurface objects with identical contents),
                 * and (ii) they point to the same normal disc within that set.
                 *
                 * \return `true` if and only if this and the given iterator
                 * are equal.
                 */
                bool operator == (const DiscIterator&) const = default;

            private:
                /**
                 * Ensures the data member \a disc_ points to a genuine
                 * normal disc within the underlying disc set, moving to the
                 * next disc type and/or tetrahedron if need be.  If there are
                 * no more discs available then this iterator will be made
                 * past-the-end.
                 *
                 * \pre Either this iterator is past-the-end (in which case
                 * this function does nothing), or this iterator refers to a
                 * genuine disc _type_ and the current disc number is at most
                 * (but possibly equal to) the number of discs of that type.
                 */
                void makeValid() {
                    if (disc_.tetIndex == discSet_->countTetrahedra())
                        return;

                    while (disc_.number == discSet_->countDiscs(
                            disc_.tetIndex, disc_.type)) {
                        disc_.number = 0;
                        ++disc_.type;
                        if (disc_.type == 10) {
                            disc_.type = 0;
                            ++disc_.tetIndex;
                            if (disc_.tetIndex == discSet_->countTetrahedra())
                                break;
                        }
                    }
                }

            friend class DiscSetSurfaceData<T>;
        };
};

/**
 * Swaps the contents of the two given disc sets.
 *
 * This global routine simply calls `DiscSetSurfaceData<T>::swap()`; it is
 * provided so that DiscSetSurfaceData meets the C++ Swappable requirements.
 *
 * \param a the first disc set whose contents should be swapped.
 * \param b the second disc set whose contents should be swapped.
 *
 * \ingroup surface
 */
template <std::semiregular T>
void swap(DiscSetSurfaceData<T>& a, DiscSetSurfaceData<T>& b) noexcept {
    a.swap(b);
}

} // namespace regina

#endif

