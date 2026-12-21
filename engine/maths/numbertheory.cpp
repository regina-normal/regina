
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
#include <functional>
#include <numeric> // for std::gcd()
#include "maths/numbertheory.h"

namespace regina {

long reducedMod(long k, long modBase) {
    if (modBase <= 0)
        throw InvalidArgument(
            "reducedMod() requires modBase to be strictly positive");

    long ans = k % modBase;
    if (ans < 0) {
        if ((ans + modBase) <= (-ans))
            return (ans + modBase);
    } else if (-(ans - modBase) < ans)
        return (ans - modBase);
    return ans;
}

namespace {
    /**
     * Implements gcdWithLongCoeffs(x, LONG_MIN) if first is `true`, or
     * gcdWithLongCoeffs(LONG_MIN, x) if first is `false`.
     *
     * \pre `x ≠ LONG_MIN` and `x ≠ 0`.
     */
    template <bool first>
    std::tuple<long, long, long> gcdWithLongMin(long x) {
        static constexpr long HALF_MIN = LONG_MIN >> 1;
        if constexpr (first) {
            if (! (x & 1)) {
                // x is even, so we can just halve everything and compute gcd
                // without overflow.
                auto ans = gcdWithCoeffs(x >> 1, HALF_MIN);
                std::get<0>(ans) <<= 1;
                return ans;
            }

            // x is odd, which means we know gcd == 1.
            //
            // Compute gcd(x, HALF_MIN) and try to repair the result.

            auto small = gcdWithCoeffs(x, HALF_MIN);

            // Now we have (remembering a == x and b == LONG_MIN):
            //   u⋅a + v⋅b/2 = 1  (*)
            //   -|LONG_MIN| < -|a| < v⋅sign(b) ≤ 0
            //   0 < u⋅sign(a) ≤ |b|/2 = |HALF_MIN|
            //
            // To repair the equation (*), we need to keep v in this range;
            // however, the upper bound for |u| will double.
            //
            // Note: once we obtain (*), then one of the two range inequalities
            // holds iff the other holds.

            if (! (std::get<2>(small) & 1)) {
                // v is even, so we can repair (*) simply by halving v.
                // This keeps both u,v within their required ranges.
                std::get<2>(small) >>= 1;
            } else {
                // v is odd.  We can modify (u,v) -> (u,v) ± (-HALF_MIN,x)
                // to get a new solution where v is even.
                if (x > 0) {
                    // Currently |HALF_MIN| ≥ u > 0 and |x| > v ≥ 0.
                    // Adding (-HALF_MIN,x) will put u in its final range.
                    // Once we halve v, this will put v in its final range
                    // also; however, we have to operate on v in a way that
                    // avoids overflow before the halving.
                    std::get<1>(small) -= HALF_MIN;
                    std::get<2>(small) = static_cast<long>(
                        (static_cast<unsigned long>(std::get<2>(small)) +
                         static_cast<unsigned long>(x)) >> 1);
                } else {
                    // Currently -|HALF_MIN| ≤ u < 0 and |x| > v ≥ 0.
                    // Adding (HALF_MIN,-x) will put u in its final range.
                    // Once we halve v, this will put v in its final range
                    // also; however, we have to operate on v in a way that
                    // avoids overflow before the halving.
                    std::get<1>(small) += HALF_MIN;
                    std::get<2>(small) = static_cast<long>(
                        (static_cast<unsigned long>(std::get<2>(small)) +
                         static_cast<unsigned long>(-x)) >> 1);
                }
            }
            return small;
        } else {
            if (! (x & 1)) {
                // x is even, so we can just halve everything and compute gcd
                // without overflow.
                auto ans = gcdWithCoeffs(HALF_MIN, x >> 1);
                std::get<0>(ans) <<= 1;
                return ans;
            }

            // x is odd, which means we know gcd == 1.
            //
            // Compute gcd(HALF_MIN, x) and try to repair the result.

            auto small = gcdWithCoeffs(HALF_MIN, x);

            // Now we have (remembering a == LONG_MIN and b == x):
            //   u⋅a/2 + v⋅b = 1  (*)
            //   -|HALF_MIN| = -|a|/2 < v⋅sign(b) ≤ 0
            //   0 < u⋅sign(a) ≤ |b| < |LONG_MIN|
            //
            // To repair the equation (*), we need to keep u in this range;
            // however, the lower bound for |v| will double.
            //
            // Note: once we obtain (*), then one of the two range inequalities
            // holds iff the other holds.

            if (! (std::get<1>(small) & 1)) {
                // u is even, so we can repair (*) simply by halving u.
                // This keeps both u,v within their required ranges.
                std::get<1>(small) >>= 1;
            } else {
                // u is odd.  We can modify (u,v) -> (u,v) ± (x,-HALF_MIN)
                // to get a new solution where u is even.
                if (x > 0) {
                    // Currently -|x| ≤ u < 0 and -|HALF_MIN| < v ≤ 0.
                    // Adding (-x,HALF_MIN) will put v in its final range.
                    // Once we halve u, this will put u in its final range
                    // also; however, we have to operate on u in a way that
                    // avoids overflow before the halving.
                    std::get<2>(small) += HALF_MIN;
                    std::get<1>(small) = -static_cast<long>(
                        (static_cast<unsigned long>(-std::get<1>(small)) +
                         static_cast<unsigned long>(x)) >> 1);
                } else {
                    // Currently -|x| ≤ u < 0 and |HALF_MIN| > v ≥ 0.
                    // Adding (x,-HALF_MIN) will put v in its final range.
                    // Once we halve u, this will put u in its final range
                    // also; however, we have to operate on u in a way that
                    // avoids overflow before the halving.
                    std::get<2>(small) -= HALF_MIN;
                    std::get<1>(small) = -static_cast<long>(
                        (static_cast<unsigned long>(-std::get<1>(small)) +
                         static_cast<unsigned long>(-x)) >> 1);
                }
            }
            return small;
        }
    }
}

std::tuple<long, long, long> gcdWithCoeffs(long a, long b) {
    if (a == 0) {
        if (b > 0)
            return { b, 0, 1 };
        else if (b == 0)
            return { 0, 0, 0 };
        else if (b == LONG_MIN)
            throw IntegerOverflow();
        else
            return { -b, 0, -1 };
    } else if (b == 0) {
        if (a > 0)
            return { a, 1, 0 };
        else if (a == LONG_MIN)
            throw IntegerOverflow();
        else
            return { -a, -1, 0 };
    } else if (a == LONG_MIN) {
        if (b == LONG_MIN)
            throw IntegerOverflow();
        else
            return gcdWithLongMin<false>(b);
    } else if (b == LONG_MIN) {
        return gcdWithLongMin<true>(a);
    }

    // From here, a and b are both non-zero and not LONG_MIN, which means we
    // can safely negate a and/or b; moreover, none of the intermediate
    // integers in the computation will ever overflow since their absolute
    // values are bounded above by abs(a) and abs(b).

    bool negA, negB;
    if (a < 0) {
        negA = true;
        a = -a;
    } else
        negA = false;
    if (b < 0) {
        negB = true;
        b = -b;
    } else
        negB = false;

    if (a == b)
        return { a, negA ? -1 : 1, 0 };

    // At this point, a and b are strictly positive and not equal.
    // When returning, we must remember to negate u and/or v if negA and/or
    // negB is true.

    long u = 1;
    long v = 0;
    long uu = 0;
    long vv = 1;
    while (b != 0) {
        // At each stage:
        //   a != b and a != 0;
        //   gcd(a, b) = gcd(a_orig, b_orig);
        //   u*(a_orig) + v*(b_orig) = a;
        //   uu*(a_orig) + vv*(b_orig) = b;
        //   u*vv - uu*v = ±1;
        //   (u,v), (uu,vv), (u,uu), (v,vv) are all coprime pairs with
        //       opposite signs (we treat 0 as negative for this purpose).
        //
        // Moreover, if we treat magnitude as distance from 1/2 (so that
        // ... > |-1| > |0| == |1| < |2| < ...), then at every stage
        // we have |u| ≤ |uu| and |v| ≤ |vv|; futhermore, the magnitudes
        // |u|, |uu|, |v| and |vv| are non-decreasing in each loop iteration.

        long q = a / b;

        // (u,uu) <- (uu, u - q*uu)
        long tmp = u;
        u = uu;
        uu = tmp - (q * uu);

        // (v,vv) <- (vv, v - q*vv)
        tmp = v;
        v = vv;
        vv = tmp - (q * vv);

        // (a,b) <- (b, a % b)
        tmp = a;
        a = b;
        b = tmp % b;
    }

    // At this point:
    //   a = gcd = u*(a_orig) + v*(b_orig);
    //   (uu, vv) = ±(b_orig, -a_orig)/gcd.
    //
    // So: the equations above mean we have one of the following two scenarios:
    //
    // 1: (uu, vv) = (-b_orig, a_orig)/gcd.
    //    The magnitude result above then gives
    //    -a_orig/gcd < v ≤ 0 < u ≤ b_orig/gcd + 1,
    //    and the relation u*a_orig + v*b_orig = gcd then forces
    //    -a_orig/gcd < v ≤ 0 < u ≤ b_orig/gcd.
    //
    // 2: (uu, vv) = (b_orig, -a_orig)/gcd.
    //    The magnitude result above then gives
    //    -b_orig/gcd < u ≤ 0 < v ≤ a_orig/gcd + 1,
    //    and the relation u*a_orig + v*b_orig = gcd then forces
    //    -b_orig/gcd < u ≤ 0 < v ≤ a_orig/gcd.
    //
    // Our final aim is -a_orig/gcd < v ≤ 0 < u ≤ b_orig/gcd, which
    // is easy from here:

    if (u <= 0) {
        u += uu; // adds (b_orig / gcd)
        v += vv; // subtracts (a_orig / gcd)
    }

    return { a, negA ? -u : u, negB ? -v : v };
}

long modularInverse(long n, long k) {
    if (n <= 0)
        throw InvalidArgument(
            "modularInverse(n, k) requires n to be strictly positive");
    if (n == 1)
        return 0;

    // Compute (d, u, v).
    // This should never throw, since n is neither LONG_MIN nor 0.
    auto ans = gcdWithCoeffs(n, k % n);

    // GCD should equal 1, so u*n + k*v = 1.
    if (std::get<0>(ans) != 1)
        throw InvalidArgument(
            "modularInverse(n, k) requires n and k to be coprime");

    // Inverse is v; note that -n < (+/-)v <= 0.
    // Since n >= 2 now and (n,k) = 1, we know v != 0.
    return (std::get<2>(ans) > 0 ? std::get<2>(ans) : std::get<2>(ans) + n);
}

} // namespace regina

