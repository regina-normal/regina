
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

/*! \file maths/interval.h
 *  \brief Support for counting orbits of interval isometries.
 */

#ifndef __REGINA_INTERVAL_H
#ifndef __DOXYGEN
#define __REGINA_INTERVAL_H
#endif

#include "core/output.h"
#include "utilities/intutils.h"
#include "utilities/unionfind.h"
#include <vector>

ENSURE_ESSENTIAL_REGINA_HEADERS

namespace regina {

/**
 * This class describes an interval of consecutive integers `[0, N)`, along
 * with a collection of isometries between subintervals.  The main purpose of
 * this class is to count orbits of these isometries, following the algorithm
 * of Agol, Hass and Thurston.
 *
 * The main application of this class is in computing properties of normal
 * surfaces (such as connectivity and two-sidedness) with a running time that
 * is logarithmic in the interval size \a N (and polynomial in the number of
 * isometries).
 *
 * For an overview of the underlying algorithm, see: Ian Agol, Joel Hass and
 * William Thurston, "3-manifold knot genus is NP-complete", STOC 2002,
 * ACM Press, pp. 761-766.  For details, see: Ian Agol, Joel Hass and William
 * Thurston, "The computational complexity of knot genus and spanning area",
 * Trans. Amer. Math. Soc. 358 (2006), no. 9, 3821-3850.
 *
 * This class implements C++ move semantics and adheres to the C++ Swappable
 * requirement.  It is designed to avoid deep copies wherever possible,
 * even when passing or returning objects by value.
 *
 * \python The integer type \a T is taken to be `regina::Integer`.
 *
 * \ingroup maths
 */
template <AnyInteger T>
class IntervalIsometries : public Output<IntervalIsometries<T>> {
    private:
        /**
         * Holds a single non-trivial isometry between subintervals.
         * Here "non-trivial" means that the isometry is not the identity map.
         *
         * The isometry will be between the subintervals `[a, a + size)` and
         * `[b, b + size)`, and we insist that `a ≤ b` and that `size > 0`.
         *
         * The isometry may either be orientation-preserving (`a` maps to `b`
         * with an increasing map) or orientation-reversing (`a` maps to
         * `b + size - 1` with a decreasing map).
         */
        struct Isometry {
            /**
             * The lower bound of the first subinterval `[a, a + size)`.
             * We require that `a ≤ b`.
             */
            T a;

            /**
             * The lower bound of the second subinterval `[b, b + size)`.
             * We require that `a ≤ b`.
             */
            T b;

            /**
             * The size of each subinterval.  This must be strictly positive.
             */
            T size;

            /**
             * Indicates whether this isometry is orientation-preserving
             * (`inc == true`), or orientation-reversing (`inc == false`).
             * If `size == 1` then this must be `true` (to ensure a canonical
             * representation for the isometry), and if `a == b` then this must
             * be `false` (since otherwise the isometry would be trivial).
             */
            bool inc;

            /**
             * Determines whether this and the given isometry are identical.
             */
            bool operator == (const Isometry&) const = default;

            /**
             * Compares two isometries under a total order of all isometries.
             * This total order is subject to change in future versions of
             * Regina.
             *
             * This generates all of the usual comparison operators, including
             * `<`, `<=`, `>`, and `>=`.
             */
            std::strong_ordering operator <=> (const Isometry& rhs) const {
                if (auto c = a <=> rhs.a; c != 0)
                    return c;
                if (auto c = b <=> rhs.b; c != 0)
                    return c;
                if (auto c = size <=> rhs.size; c != 0)
                    return c;

                // Sort increasing maps before decreasing maps.
                using ordering = std::strong_ordering;
                if (inc)
                    return rhs.inc ? ordering::equal : ordering::less;
                else
                    return rhs.inc ? ordering::greater : ordering::equal;
            }

            void writeTextShort(std::ostream& out) const {
                out << '[' << a << ", " << (a + size) << ") ";
                if (inc)
                    out << "<=>";
                else
                    out << "<~>";
                out << " [" << b << ", " << (b + size) << ')';
            }
        };

        T bound_;
            /**< The upper bound for this interval. */
        std::vector<Isometry> iso_;
            /**< The collection of isometries between subintervals.
                 These may be stored in any order. */

    public:
        /**
         * Creates an interval with no isometries at all.
         *
         * The interval will be `[0, N)`, where \a N is the given argument.
         *
         * \param bound the upper bound for the new interval; this must be
         * non-negative.  It may be zero, in which case the interval will be
         * empty.
         */
        IntervalIsometries(T bound) : bound_(std::move(bound)) {
        }

        /**
         * Creates a new copy of the given object.
         */
        IntervalIsometries(const IntervalIsometries&) = default;

        /**
         * Moves the given object into this new object.
         * This is a fast (constant time) operation.
         */
        IntervalIsometries(IntervalIsometries&&) noexcept = default;

        /**
         * Returns the upper bound for this interval.
         *
         * Specifically, for the interval `[0, N)`, this routine returns the
         * integer \a N.
         *
         * For an empty interval, this routine returns zero.
         *
         * \return the upper bound for this interval.
         */
        const T& bound() const {
            return bound_;
        }

        /**
         * Sets this to be a copy of the given object.
         *
         * \return a reference to this vector.
         */
        IntervalIsometries& operator = (const IntervalIsometries&) = default;

        /**
         * Moves the given object into this object.
         * This is a fast (constant time) operation.
         *
         * \return a reference to this vector.
         */
        IntervalIsometries& operator = (IntervalIsometries&&) noexcept =
            default;

        /**
         * Adds a new isometry between two subintervals.
         *
         * Specifically, this adds an isometry between the subintervals
         * `[a, a + size)` and `[b, b + size)`.  If *inc* is `true` then
         * this will be an orientation-preserving isometry (i.e., an
         * increasing map); if *inc* is `false` then this will be
         * orientation-reversing (i.e., a decreasing map).
         *
         * This routine will harmlessly do nothing at all if you pass
         * (i) a non-positive *size*, (ii) a duplicate of an existing
         * isometry, or (iii) an identity map.
         *
         * \param a the (inclusive) lower bound of the first subinterval.
         * This must satisfy `0 ≤ a < bound()`.  It does not matter whether
         * \a a is less than, equal to, or greater than \a b.
         * \param b the (inclusive) lower bound of the second subinterval.
         * This must satisfy `0 ≤ b < bound()`.  It does not matter whether
         * \a a is less than, equal to, or greater than \a b.
         * \param size the size of each subinterval.  If this is positive,
         * then it must satisfy `max(a,b) + size ≤ bound()`.  (As explained
         * above, if *size* is non-positive then this routine will do nothing.)
         * \param inc `true` if this isometry is orientation-preserving
         * (i.e., an increasing map), or `false` if it is orientation-reversing
         * (i.e., a decreasing map).
         */
        void add(T a, T b, T size, bool inc) {
            if (size > 0) {
                if (size == 1)
                    inc = true; // true vs false give identical maps
                if (a < b)
                    iso_.emplace_back(a, b, size, inc);
                else if (a > b)
                    iso_.emplace_back(b, a, size, inc);
                else if (a == b && ! inc)
                    iso_.emplace_back(a, a, size, false);
            }
        }

        /**
         * Simplifies this collection of isometries.
         *
         * What "simple" means is subject to change in future versions of
         * Regina; currently this routine follows the Agol-Hass-Thurston orbit
         * counting algorithm.
         */
        void reduce() {
            // Note: our implementation of add() ensures that none of our
            // isometries are identity maps.

            // Trim orientation-reversing pairings where possible:
            for (Isometry& iso : iso_)
                if ((! iso.inc) && iso.b < iso.a + iso.size) {
                    // For an orientation-reversing isometry we know size > 1.
                    T overlap = iso.a + iso.size - iso.b;
                    // Fact: 0 < overlap ≤ size
                    T trim = (overlap + 1) / 2;
                    // Fact: 0 < trim = ceil(overlap/2) ≤ ceil(size/2) < size
                    iso.size -= trim; // => size > 0
                    iso.b += trim; // => b > a

                    // We could have just reduced the isometry to size 1.
                    if (iso.size == 1)
                        iso.inc = true;
                }
        }

        /**
         * Returns the number of orbits in this collection of isometries,
         * possibly modifying the isometries and/or the enclosing interval
         * in the process.
         *
         * \warning This routine is destructive: it might modify this object in
         * a mathematically significant way (as noted above), though any such
         * changes will preserve the orbit count.  Typically this would mean
         * that you should add your isometries first, then call countOrbits(),
         * and then discard this object entirely without attempting to use it
         * further.
         *
         * \return the total number of orbits.
         */
        T countOrbits() {
            reduce();

            // A basic union-find implementation.
            // Will throw an IntegerOverflow exception if bound_ is too large.
            static_assert(ArbitraryPrecisionInteger<T>);

            ssize_t n = bound_.template safeValue<ssize_t>();
            if (n <= 1)
                return n;

            UnionFind<ssize_t> uf(n);

            ssize_t ans = n;
            for (const auto& iso : iso_) {
                ssize_t size = iso.size.template safeValue<ssize_t>();
                ssize_t x = iso.a.template safeValue<ssize_t>();
                ssize_t y = iso.b.template safeValue<ssize_t>();
                if (iso.inc) {
                    for (ssize_t i = 0; i < size; ++i)
                        if (uf.join(x++, y++))
                            if (--ans == 1)
                                return 1;
                } else {
                    y += size;
                    for (ssize_t i = 0; i < size; ++i)
                        if (uf.join(x++, --y))
                            if (--ans == 1)
                                return 1;
                }
            }
            return ans;
        }

        /**
         * Writes a short text representation of this object to the given
         * output stream.
         *
         * \nopython Use str() instead.
         *
         * \param out the output stream to which to write.
         */
        void writeTextShort(std::ostream& out) const {
            if (bound_ == 0)
                out << "Empty interval";
            else {
                out << "[0, " << bound_ << "), ";
                if (iso_.empty())
                    out << "no non-trivial isometries";
                else if (iso_.size() == 1)
                    out << "1 non-trivial isometry";
                else
                    out << iso_.size() << " non-trivial isometries";
            }
        }

        /**
         * Writes a detailed text representation of this object to the given
         * output stream.
         *
         * \nopython Use detail() instead.
         *
         * \param out the output stream to which to write.
         */
        void writeTextLong(std::ostream& out) const {
            writeTextShort(out);
            if (bound_ == 0 || iso_.empty()) {
                out << std::endl;
            } else {
                out << ":\n";
                for (const auto& i : iso_) {
                    out << "  ";
                    i.writeTextShort(out);
                    out << std::endl;
                }
            }
        }

        /**
         * Swaps the contents of this and the given object.
         *
         * \param other the object whose contents are to be swapped with this.
         */
        inline void swap(IntervalIsometries& other) noexcept {
            std::swap(bound_, other.bound_);
            iso_.swap(other.iso_);
        }
};

/**
 * Swaps the contents of the given objects.
 *
 * This global routine simply calls `IntervalIsometries<T>::swap().; it is
 * provided so that `IntervalIsometries<T>` meets the C++ Swappable
 * requirements.
 *
 * \param a the first object whose contents should be swapped.
 * \param b the second object whose contents should be swapped.
 *
 * \ingroup maths
 */
template <AnyInteger T>
inline void swap(IntervalIsometries<T>& a, IntervalIsometries<T>& b) noexcept {
    a.swap(b);
}

} // namespace regina

#endif

