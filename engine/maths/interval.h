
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

#include "concepts/io.h"
#include "core/output.h"
#include "utilities/intutils.h"
#include "utilities/stringutils.h"
#include "utilities/unionfind.h"
#include <cassert>
#include <numeric>
#include <set>

ENSURE_ESSENTIAL_REGINA_HEADERS

namespace regina {

/**
 * This class describes an interval of consecutive integers `[0, N)`, along
 * with a collection of isometries between subintervals.  The main purpose of
 * this class is to count orbits of these isometries, following the algorithm
 * of Agol, Hass and Thurston.
 *
 * The main _application_ of this class is in computing properties of normal
 * surfaces (such as connectivity and two-sidedness) with a running time that
 * is logarithmic in the interval size \a N (and polynomial in the number of
 * isometries).
 *
 * To count orbits of isometries, you would typically:
 *
 * - create an IntervalIsometries object with an appropriate interval size \a N;
 *
 * - indicate the subinterval isometries through successive calls to add();
 *
 * - count the number of orbits by calling reduce() and collecting its return
 *   value, noting that reduce() may irreversibly modify the orbits and/or
 *   the overall interval size (but not the _number_ of orbits);
 *
 * - dispose of the IntervalIsometries object entirely, since the modifications
 *   made by reduce() are sufficiently opaque that the object is of little
 *   further use.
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
         * Holds a single non-trivial isometry `f(⋅)` between non-empty
         * subintervals, using a canonical representation.  By "non-trivial"
         * we mean that the isometry is not the identity map.
         *
         * The isometry will be between the subintervals `[a, a + size)` and
         * `[b, b + size)`; we call these the _domain_ and _range_ respectively.
         *
         * The isometry may _increasing_ (i.e., orientation-preserving), where
         * `a` maps to `b` and *f* is monotone increasing, or the isometry may
         * be _decreasing_ (i.e., orientation-reversing), where `a` maps to
         * `b + size - 1` and *f* is monotone decreasing.
         *
         * For all such maps, we require `size > 0` (i.e., the domain and range
         * must be non-empty) and `a < b` (giving a canonical choice of which
         * subintervals are the domain and range).  For decreasing maps, we
         * also require the domain and range to be disjoint with `size ≥ 2`
         * (which we discuss further below).  Some observations:
         *
         * - None of these are onerous requirements: an increasing map with
         *   `a == b` would be the identity, a decreasing map with overlapping
         *   domain and range (including the case `a == b`) can be trimmed to
         *   give an equivalent isometry with disjoint domain and range, and a
         *   decreasing map with size 1 can be viewed as an increasing map.
         *
         * - Together these requirements are enough to ensure `f(x) > x` for
         *   all \a x in the domain.
         */
        struct Isometry {
            /**
             * The lower bound of the domain `[a, a + size)`.
             */
            T a;

            /**
             * The lower bound of the range `[b, b + size)`.  For an increasing
             * map this must satisfy `b > a`, and for a decreasing map it must
             * satisfy `b ≥ a + size`.
             */
            T b;

            /**
             * The size of the domain and range.  For an increasing map this
             * must satisfy `size > 0`, and for a decreasing map it must
             * satisfy `size ≥ 2`.
             */
            T size;

            /**
             * Indicates whether this isometry is orientation-preserving
             * (`inc == true`), or orientation-reversing (`inc == false`).
             */
            bool inc;

            /**
             * Determines whether this and the given isometry are identical.
             */
            bool operator == (const Isometry&) const = default;

            /**
             * Determines whether this is a _periodic_ isometry; that is, an
             * orientation-preserving isometry whose domain and range are not
             * separated by any gap.
             */
            bool periodic() const {
                return inc && (b <= a + size);
            }

            /**
             * Compares two isometries under a total order of all isometries.
             *
             * In order of priority:
             *
             * - isometries with higher upper bounds on their ranges are sorted
             *   first;
             * - isometries involving larger subintervals are sorted first;
             * - isometries with smaller lower bounds on their domains are
             *   sorted first;
             * - increasing maps are sorted before decreasing maps.
             *
             * This generates all of the usual comparison operators, including
             * `<`, `<=`, `>`, and `>=`.
             */
            std::strong_ordering operator <=> (const Isometry& rhs) const {
                if (auto c = rhs.b + rhs.size <=> b + size; c != 0)
                    return c;
                if (auto c = rhs.size <=> size; c != 0)
                    return c;
                if (auto c = a <=> rhs.a; c != 0)
                    return c;

                using ordering = std::strong_ordering;
                if (inc)
                    return rhs.inc ? ordering::equal : ordering::less;
                else
                    return rhs.inc ? ordering::greater : ordering::equal;
            }

            void writeTextShort(std::ostream& out) const {
                // 128-bit integers may need special handling here.
                if constexpr (Writeable<T>)
                    out << '[' << a << ", " << (a + size) << ") ";
                else
                    out << '[' << toString(a) << ", "
                        << toString(a + size) << ") ";

                if (inc)
                    out << "<=>";
                else
                    out << "<~>";

                if constexpr (Writeable<T>)
                    out << " [" << b << ", " << (b + size) << ')';
                else
                    out << " [" << toString(b) << ", "
                        << toString(b + size) << ')';
            }
        };

        T bound_;
            /**< The upper bound for this interval. */
        std::set<Isometry> iso_;
            /**< The collection of isometries between subintervals. */

    public:
        /**
         * Creates an interval of the given size with no isometries at all.
         *
         * The interval will be `[0, N)`, containing \a N integers in total,
         * where \a N is the given argument.
         *
         * \param bound the size of the new interval; this must be non-negative.
         * It may be zero, in which case the interval will be empty.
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
         * \return a reference to this object.
         */
        IntervalIsometries& operator = (const IntervalIsometries&) = default;

        /**
         * Moves the given object into this object.
         * This is a fast (constant time) operation.
         *
         * \return a reference to this object.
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
         * isometry, or (iii) an identity map.  It also does not matter whether
         * `a < b`, `a == b` or `a > b`, and it does not matter whether the
         * domain and range of this isometry overlap; this routine will take
         * care of any necessary transformations required to put the isometry
         * in canonical form.
         *
         * \param a the (inclusive) lower bound of the first subinterval.
         * This must satisfy `0 ≤ a < bound()`.
         * \param b the (inclusive) lower bound of the second subinterval.
         * This must satisfy `0 ≤ b < bound()`.
         * \param size the size of each subinterval.  If this is positive,
         * then it must satisfy `max(a,b) + size ≤ bound()`.  (As explained
         * above, if *size* is non-positive then this routine will do nothing.)
         * \param inc `true` if this isometry is orientation-preserving
         * (i.e., an increasing map), or `false` if it is orientation-reversing
         * (i.e., a decreasing map).
         */
        void add(T a, T b, T size, bool inc) {
            if (size <= 0)
                return;

            auto cmp = (a <=> b);

            if (inc || size == 1) {
                if (cmp < 0)
                    iso_.emplace(std::move(a), std::move(b),
                        std::move(size), true);
                else if (cmp > 0)
                    iso_.emplace(std::move(b), std::move(a),
                        std::move(size), true);
                // If cmp == 0 then we have the identity map.
            } else {
                // We have a decreasing map of size ≥ 2.
                if (a > b) {
                    using std::swap;
                    swap(a, b);
                }

                // Now a ≤ b.  If the domain and range overlap (which includes
                // the case a == b), trim the isometry.
                if (b < a + size) {
                    // From above we have size ≥ 2.
                    T overlap = a + size - b;
                    // Fact: 0 < overlap ≤ size
                    T trim = (std::move(overlap) + 1) / 2;
                    // Fact: 0 < trim ≤ ceil(size/2) < size
                    size -= trim; // => size > 0
                    b += std::move(trim); // => b ≥ a + size > a
                }

                // We _could_ have just reduced the isometry to size 1.
                if (size == 1)
                    iso_.emplace(std::move(a), std::move(b), 1, true);
                else
                    iso_.emplace(std::move(a), std::move(b),
                        std::move(size), false);
            }
        }

        /**
         * Reduces this collection of isometries in a way that might change
         * the orbits and/or the overall interval size, but which will preserve
         * the total number of orbits.
         *
         * This is the recommended method of counting orbits.  Typically you
         * would call reduce(), collect the number of orbits from the return
         * value, and then dispose of this IntervalIsometries object entirely.
         *
         * Unlike naiveOrbits(), this routine is fast (logarithmic in the
         * overall interval size, but polynomial in the number of subinterval
         * isometries) and can handle arbitrary precision integers.  The cost
         * of this routine is that it is destructive (in that the orbits and/or
         * the overall interval size will change, and their original values
         * cannot be recovered).
         *
         * It is safe to call reduce() multiple times (and it will return the
         * same number of orbits each time).
         *
         * \return the total number of orbits.
         */
        T reduce() {
            // Note: our implementation of add() ensures that none of our
            // isometries are identity maps, and that all orientation-reversing
            // isometries are already trimmed.

            while (! iso_.empty()) {
                // Find all pairs of overlapping periodic pairings to merge.
                // Note that merging operations can never make iso_ empty.
                {
                    bool keepMerging = true;
                    while (keepMerging) {
                        keepMerging = false;

                        auto i1 = iso_.begin();
                        while (i1 != iso_.end()) {
start1:
                            if (! i1->periodic()) {
                                ++i1;
                                continue;
                            }
                            const T period1 = i1->b - i1->a;

                            auto i2 = std::next(i1);
                            while (i2 != iso_.end()) {
                                if (i2->b + i2->size <= i1->a) {
                                    // The intervals do not overlap, and because
                                    // of our sort order, none of the subsequent
                                    // *i2 will overlap with *i1 either.
                                    break;
                                }
                                if (! i2->periodic()) {
                                    ++i2;
                                    continue;
                                }
                                T period2 = i2->b - i2->a;

                                // The intervals can be merged iff the size
                                // of the intersection of both (domain U range)
                                // intervals is ≥ period1 + period2.
                                // Note: by our sort order,
                                // upper_bound(*i2) ≤ upper_bound(*i1).
                                if (i2->b + i2->size - std::max(i1->a, i2->a)
                                        < period1 + period2) {
                                    // We cannot merge *i1 with *i2.
                                    ++i2;
                                    continue;
                                }

                                // We can merge these!
                                keepMerging = true;

                                T lower = std::min(i1->a, i2->a);
                                if constexpr (CppInteger<T>)
                                    period2 = std::gcd(period1, period2);
                                else
                                    period2.gcdWith(period1);
                                Isometry comb {
                                    lower,
                                    static_cast<T>(lower + period2),
                                    static_cast<T>(i1->b + i1->size
                                        - lower - period2),
                                    true };

                                // Observe:
                                // - comb has the same upper bound as *i1;
                                // - its lower bound is ≤ that of *i1;
                                // - its period is ≤ that of *i1;
                                // - thus its subinterval size is ≥ that of *i1.
                                // All of this means that, according to our sort
                                // order, comb ≤ *i1.
                                auto res = iso_.insert(std::move(comb));
                                if (res.second) {
                                    iso_.erase(i1);
                                    iso_.erase(i2);
                                    // Roll back the iteration for i1 to the
                                    // newly-inserted comb.
                                    i1 = res.first;
                                    goto start1; // to avoid the ++i1 below
                                } else {
                                    // comb is already present in iso_.
                                    // If it appeared before *i1, it would have
                                    // already been merged with *i1 and *i2.
                                    // Therefore comb == *i1.
                                    assert(res.first == i1);
                                    // Continue the iteration for it2 from
                                    // where we left off.
                                    iso_.erase(i2++);
                                }
                            }
                            ++i1;
                        }
                    }
                }

                // At this point there are no more merge operations to make.
                // The next step is transmission by iso_.front().
                auto i = iso_.begin();
                const Isometry& max = *i;
                ++i;
                while (i != iso_.end()) {
                    if (i->b + i->size <= max.b) {
                        // This isometry, and all isometries after it, have
                        // ranges disjoint from the range of max.
                        break;
                    }
                    if (i->b < max.b) {
                        // This particular isometry has a range that is not
                        // completely contained in the range of max; however,
                        // subsequent isometries could still be suitable.
                        ++i;
                        continue;
                    }

                    // Transmit *i via max.
                    Isometry trans = *i;

                    if (max.inc) {
                        const T shift = max.b - max.a;
                        // The range can always be shifted at least once.
                        do
                            trans.b -= shift;
                        while (trans.b >= max.b);
                        // The domain might not be shiftable at all.
                        while (trans.a >= max.b)
                            trans.a -= shift;
                    } else {
                        // The range can be (shift+flip)ed exactly once.
                        trans.b = max.a + max.b + max.size
                            - trans.b - trans.size;
                        trans.inc = ! trans.inc;
                        // The domain can be (shift+flip)ed once or not at all.
                        if (trans.a >= max.b) {
                            trans.a = max.a + max.b + max.size
                                - trans.a - trans.size;
                            trans.inc = ! trans.inc;
                        }
                    }

                    // The following line might increment i to skip past trans
                    // (which we are about to insert); however, this does not
                    // matter since trans is not transmittable.
                    iso_.erase(i++);

                    // The following call to add() handles canonisation (e.g.,
                    // swapping domain and range, trimming, etc.) if needed.
                    add(std::move(trans.a), std::move(trans.b),
                        std::move(trans.size), trans.inc);

                }

                // At this point, all isometries after iso_.front() should
                // have ranges with a smaller upper bound than iso_.front().
                // Truncate iso_.front().
                auto next = std::next(iso_.begin());
                if (next == iso_.end()) {
                    // We can remove max completely.
                    bound_ -= max.size;
                } else {
                    T gap = max.b + max.size - next->b - next->size;
                    // We know that gap is strictly positive.
                    if (gap < max.size) {
                        // Truncate some but not all of max.
                        T shrunk = max.size - gap;
                        if (max.inc)
                            iso_.emplace(max.a, max.b, shrunk, true);
                        else
                            iso_.emplace(max.a + gap, max.b, shrunk,
                                shrunk == 1);
                        bound_ -= std::move(gap);
                    } else {
                        // Remove max completely.
                        bound_ -= max.size;
                    }
                }
                iso_.erase(iso_.begin());
            }

            return bound_;
        }

        /**
         * Uses a naive algorithm to count the number of orbits in this
         * collection of isometries, without changing the interval or the
         * isometries at all.
         *
         * This routine has two major drawbacks:
         *
         * - it is slow, with a running time that is polynomial (not
         *   logarithmic) in the interval size;
         *
         * - it cannot handle enormous intervals, in that it will throw an
         *   exception if the interval size cannot fit into a native C++
         *   `ssize_t`.
         *
         * The underlying algorithm uses union-find, and processes
         * identifications between individual points one at a time (instead of
         * processing subintervals "in bulk").
         *
         * \exception IntegerOverflow The interval size is too large to fit
         * into a native C++ `ssize_t`.
         *
         * \return the total number of orbits.
         */
        size_t naiveOrbits() const {
            ssize_t n;
            if constexpr (ArbitraryPrecisionInteger<T>) {
                n = bound_.template safeValue<ssize_t>();
            } else if constexpr (CppInteger<T>) {
                // We know via preconditions that bound_ >= 0.
                if constexpr (sizeof(T) > sizeof(ssize_t) ||
                        (sizeof(T) == sizeof(ssize_t) && UnsignedCppInteger<T>))
                    if (bound_ > static_cast<T>(
                            std::numeric_limits<ssize_t>::max()))
                        throw IntegerOverflow();
                n = static_cast<ssize_t>(bound_);
            } else {
                // T must be a regina::NativeInteger.
                // Again, we know via preconditions that bound_ >= 0.
                using Native = T::Native;
                if constexpr (sizeof(Native) > sizeof(ssize_t))
                    if (bound_ > static_cast<Native>(
                            std::numeric_limits<ssize_t>::max()))
                        throw IntegerOverflow();
                n = static_cast<ssize_t>(bound_.nativeValue());
            }
            if (n <= 1)
                return n;

            UnionFind<ssize_t> uf(n);

            ssize_t ans = n;
            for (const auto& iso : iso_) {
                // We should have 0 ≤ iso.a, iso.b, iso.size ≤ n, and so
                // all of the following values should fit within a ssize_t.
                ssize_t size, x, y;
                if constexpr (ArbitraryPrecisionInteger<T>) {
                    size = iso.size.template safeValue<ssize_t>();
                    x = iso.a.template safeValue<ssize_t>();
                    y = iso.b.template safeValue<ssize_t>();
                } else if constexpr (CppInteger<T>) {
                    size = static_cast<ssize_t>(iso.size);
                    x = static_cast<ssize_t>(iso.a);
                    y = static_cast<ssize_t>(iso.b);
                } else {
                    // T must be a regina::NativeInteger.
                    size = static_cast<ssize_t>(iso.size.nativeValue());
                    x = static_cast<ssize_t>(iso.a.nativeValue());
                    y = static_cast<ssize_t>(iso.b.nativeValue());
                }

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
                if constexpr (Writeable<T>) {
                    out << "[0, " << bound_ << "), ";
                } else {
                    // T is presumably a 128-bit integer.
                    out << "[0, " << toString(bound_) << "), ";
                }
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

