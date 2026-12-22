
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

#include <numeric>
#include "link/link.h"
#include "maths/sparsematrix.h"

/**
 * Uncomment the following definition to output timing details to stderr.
 */
// #define REGINA_TIMING_THETA

#ifdef REGINA_TIMING_THETA
#include <chrono>
#include <iostream>
#endif

namespace regina {

namespace {
    /// Converts `p(⋅)` into `p(x)` with no occurrence of \a y.
    Laurent<Integer, 2> T1(const Laurent<Integer>& p) {
        return Laurent<Integer, 2>::embed<0>(p);
    }
    Laurent<Integer, 2> T1(Laurent<Integer>&& p) {
        return Laurent<Integer, 2>::embed<0>(std::move(p));
    }

    /// Converts `p(⋅)` into `p(y)` with no occurrence of \a x.
    Laurent<Integer, 2> T2(const Laurent<Integer>& p) {
        return Laurent<Integer, 2>::embed<1>(p);
    }
    Laurent<Integer, 2> T2(Laurent<Integer>&& p) {
        return Laurent<Integer, 2>::embed<1>(std::move(p));
    }

    /// Converts `p(⋅)` into `p(xy)`.
    Laurent<Integer, 2> T3(const Laurent<Integer>& p) {
        return Laurent<Integer, 2>::diagonalise(p);
    }
    Laurent<Integer, 2> T3(Laurent<Integer>&& p) {
        return Laurent<Integer, 2>::diagonalise(std::move(p));
    }

    /// Converts `p(⋅)` and `q(⋅)` into `p(x) * q(y)`.
    Laurent<Integer, 2> T1T2(const Laurent<Integer>& p,
            const Laurent<Integer>& q) {
        return { p, q };
    }
    Laurent<Integer, 2> T1T2(Laurent<Integer>&& p, const Laurent<Integer>& q) {
        return { std::move(p), q };
    }
}

std::vector<long> Link::longRotations(StrandRef breakOpen) const {
    if (isEmpty())
        throw FailedPrecondition("longRotation() requires a non-empty knot");
    if (countComponents() > 1)
        throw FailedPrecondition("longRotation() only works with knots, "
            "not multiple component links");
    if (! isClassical())
        throw FailedPrecondition("longRotation() only works with classical "
            "knots, not virtual knots");

    if (size() == 0) {
        // We have a zero-crossing unknot.
        return { 0 }; // std::initializer_list constructor
    }

    if (! breakOpen) {
        // Choose an arbitrary crossing at which to break the knot open.
        breakOpen = crossings_.front()->upper();
    }

    // We need to assign rotation numbers so that, for any cycle in the
    // underlying graph (i.e., with no repeated crossing):
    //
    // - if the cycle uses the broken arc, then the adjusted sum of rotation
    //   numbers is 0;
    // - otherwise, the adjusted sum of rotation numbers is +1 or -1 according
    //   to whether we walk anticlockwise or clockwise around the boundary of
    //   the disc that the cycle bounds in the plane.
    //
    // Here "adjusted sum" means:
    //
    // - walking backwards along a directed arc means we subtract that arc's
    //   rotation number (instead of adding);
    // - when switching between forward vs backward traversal along arcs, we
    //   need to add or subtract half-turns according to how the two arcs
    //   enter or exit the crossing at which they meet.
    //
    // Our plan:
    //
    // - build a tree of arcs rooted at the _endpoint_ of the broken arc that
    //   acts as a spanning tree for the underlying graph, and where every path
    //   from the root to a leaf only traverses arcs in the forward direction;
    // - assign every arc of this tree a rotation number of 0, and also assign
    //   the broken arc a rotation number of 0;
    // - for every other arc, consider the cycle formed by traversing this arc
    //   and walking between its endpoints through the spanning tree, and
    //   assign that arc a rotation number of -1, 0, or +1 in order to satisfy
    //   the cycle sum criterion above.
    //
    // To do this, we need to know:
    //
    // - (i) for each node, whether the path from the root enters via the left
    //   or right incoming arc (or, for the root itself, whether the broken arc
    //   enters via the left or right incoming arc);
    // - (ii) for each node, the time at which we enter and exit the node in a
    //   left-to-right depth-first traversal of the tree, which we use to help
    //   determine whether one node is an ancestor of another, or if not,
    //   whether the path between them through the tree turns left or right at
    //   their common ancestor.

    size_t n = size();
    StrandRef next = breakOpen.next();

    FixedArray<uint8_t> done(n, 0); // number of outgoing arcs processed
    FixedArray<Crossing*> stack(n);
    stack.front() = next.crossing();
    auto top = stack.begin();

    FixedArray<bool> enterLeft(n);
    FixedArray<size_t> entryTime(n);
    FixedArray<size_t> exitTime(n);

    if (next.strand() == 0)
        enterLeft[next.crossing()->index()] = (next.crossing()->sign() < 0);
    else
        enterLeft[next.crossing()->index()] = (next.crossing()->sign() > 0);

    size_t time = 0;
    while (true) {
        Crossing* curr = *top;
        size_t currIndex = curr->index();
        switch (done[currIndex]) {
            case 0:
                // We are entering this crossing.
                entryTime[currIndex] = time++;
                // Fall through to the common code below for cases 0 and 1.
            case 1:
                // Follow the left (case 0) or right (case 1) outgoing arc.
                if (done[currIndex] == 0)
                    next = curr->next(curr->sign() > 0 ? 0 : 1);
                else
                    next = curr->next(curr->sign() > 0 ? 1 : 0);

                ++done[currIndex];
                {
                    size_t nextIdx = next.crossing()->index();
                    if (! done[nextIdx]) {
                        *(++top) = next.crossing();
                        if (next.strand() == 0)
                            enterLeft[nextIdx] = (next.crossing()->sign() < 0);
                        else
                            enterLeft[nextIdx] = (next.crossing()->sign() > 0);
                    }
                }
                break;
            default /* 2 */:
                // Time to exit this crossing.
                exitTime[currIndex] = time++;
                if (top == stack.begin())
                    goto allDone; // break out of the while loop, not the switch
                --top;
                break;
        }
    }
allDone:

    // Deduce the rotation numbers for all arcs, in order of strand ID.
    std::vector<long> ans(2 * n);
    auto it = ans.begin();
    for (auto c : crossings_)
        for (int s = 0; s < 2; ++s) {
            StrandRef src = c->strand(s);
            StrandRef dest = src.next();

            size_t destIdx = dest.crossing()->index();
            bool destEnterLeft;
            if (dest.strand() == 0)
                destEnterLeft = (dest.crossing()->sign() < 0);
            else
                destEnterLeft = (dest.crossing()->sign() > 0);

            // Is this arc part of the spanning tree, or equal to the arc at
            // which we broke the knot open?
            if (destEnterLeft == enterLeft[destIdx]) {
                *it++ = 0;
                continue;
            }

            // Is dest a (non-strict) ancestor of src in the tree?
            size_t srcIdx = src.crossing()->index();
            if (entryTime[destIdx] <= entryTime[srcIdx] &&
                    exitTime[srcIdx] <= exitTime[destIdx]) {
                // Yes.  The arc loops back around towards the root.
                *it++ = (destEnterLeft ? 1 : -1);
                continue;
            }

            bool srcExitLeft;
            if (src.strand() == 0)
                srcExitLeft = (src.crossing()->sign() > 0);
            else
                srcExitLeft = (src.crossing()->sign() < 0);

            // Is src a (strict) ancestor of dest in the tree?
            if (entryTime[srcIdx] < entryTime[destIdx] &&
                    exitTime[destIdx] < exitTime[srcIdx]) {
                // Yes.  The arc runs up away from the root, _possibly_
                // requiring a loop.
                if (srcExitLeft == destEnterLeft)
                    *it++ = 0;
                else
                    *it++ = (destEnterLeft ? 1 : -1);
                continue;
            }

            // This arc is not in the spanning tree, and is not the break point.
            // What we do now depends on the relative positions of src and dest
            // in the spanning tree.
            if (entryTime[srcIdx] < entryTime[destIdx]) {
                // The arc moves up and to the right over the tree.
                *it++ = (destEnterLeft ? 0 : -1);
            } else {
                // The arc moves up and to the left over the tree.
                *it++ = (destEnterLeft ? 1 : 0);
            }
        }

    return ans;
}

const Laurent<Integer, 2>& Link::theta() const {
    if (components_.size() != 1)
        throw FailedPrecondition("Regina can only compute theta "
            "polynomials for links with exactly one component");
    if (! isClassical())
        throw FailedPrecondition("Regina can only compute theta "
            "polynomials for classical knots, not virtual knots");

    if (theta_.has_value())
        return *theta_;

    if (size() == 0) {
        // We know theta(unknot) = 0.
        // Cache the Alexander polynomial while we're here also.
        alexander_ = Polynomial<Integer>{1};
        return *(theta_ = Laurent<Integer, 2>{});
    }

    // Choose an arbitrary crossing at which to break the knot open.
    StrandRef breakOpen = crossings_.front()->upper();

    // Build a map that numbers the arcs in order of traversal through the
    // corresponding long knot.  Here *breakOpen* is numbered both 0 (at the
    // end of the arc) and 2n (at the beginning of the arc); we store 0 here.
    size_t n = size();
    FixedArray<size_t> arcOrder(2 * n); // strand ID -> traversal order
    {
        StrandRef s = breakOpen;
        size_t step = 0;
        do {
            arcOrder[(s++).id()] = step++;
        } while (s != breakOpen);
    }

#ifdef REGINA_TIMING_THETA
    using namespace std::literals; // to enable syntax like 1ms
    auto stage0 = std::chrono::steady_clock::now();
#endif

    // Build the matrix A whose determinant yields (after appropriate
    // normalisation) the Alexander polynomial.  We intend to use the
    // sparseness of A: it contains at most three non-zero entries per row.
    auto a = SparseMatrix<Laurent<Integer>, 3>::identity(2 * n + 1);
    for (auto c : crossings_) {
        size_t i = arcOrder[c->upper().prev().id()];
        size_t j = arcOrder[c->lower().prev().id()];

        using L = Laurent<Integer>;

        // These two terms will only ever be seen once, so we can assign them
        // directly.
        a.set(i, i + 1, -L::monomial(c->sign()));
        a.set(j, j + 1, -L(1));

        // This term will only be seen once in this loop, but it could lie on
        // the main diagonal (if there is a trivial twist in the knot diagram).
        if (i == j + 1)
            a.set(i, j + 1, L::monomial(c->sign()));
        else
            a.set(i, j + 1, -L(1) + L::monomial(c->sign()));
    }

    // Now compute rotation numbers for arcs and extract the Alexander
    // polynomial.  Note that this differs from the polynomial returned by
    // alexander(), since the latter scales by powers of t and/or -1 to ensure
    // that all exponents are non-negative and the constant term is positive.
    //
    // Ad-hoc experimentation suggests that the Alexander computation here is
    // quite a bit slower than alexander(), mostly likely because the matrix
    // is twice as large in each dimension.
    //
    // We use Faddeev-Leverrier for the adjugate computation because the matrix
    // A is sparse and multiplication of Laurent polynomials is expensive.
    auto rot = longRotations(breakOpen);
    auto [adj, det] = a.adjugate();

    long shift = -(writhe() + std::reduce(rot.begin(), rot.end())) / 2;
    // The normalised Alexander polynomial is ∆ = (det * x^shift).

    // Do a sweep through adj/det to reduce to native integer representations
    // where we can.
    det.transform([](Integer& i, long) { i.tryReduce(); });
    for (size_t r = 0; r < adj.rows(); ++r)
        for (size_t c = 0; c < adj.columns(); ++c)
            adj(r, c).transform([](Integer& i, long) { i.tryReduce(); });

#ifdef REGINA_TIMING_THETA
    auto stage1 = std::chrono::steady_clock::now();
    std::cerr << "Stage 1 (adj/det): "
        << (stage1 - stage0) / 1ms << "ms" << std::endl;
#endif

    // We are trying to avoid denominators, so we do not compute F1, F2 and F3
    // directly.  See below for what we compute instead.

    // u[0,1,2] = {x,y,xy} - 1
    // v[0,1,2] = {x,y,xy}^(-1) - 1
    // w[0,1] = y^{1,-1} + 1
    // x[0,1] = y^{1,-1} - 2
    // d[0,1,2] = det({x,y,xy})
    static const Laurent<Integer> uBase(0, {-1,1}), vBase(-1, {1,-1});
    static const Laurent<Integer, 2> u[3] { T1(uBase), T2(uBase), T3(uBase) };
    static const Laurent<Integer, 2> v[3] { T1(vBase), T2(vBase), T3(vBase) };
    static const Laurent<Integer, 2> w[2] { T2({0, {1,1}}), T2({-1, {1,1}}) };
    static const Laurent<Integer, 2> x[2] { T2({0, {-2,1}}), T2({-1, {1,-2}}) };
    const Laurent<Integer, 2> d[3] { T1(det), T2(det), T3(det) };
    const Laurent<Integer, 2> d01 = d[0] * d[1];

    // sum1 = sum_{crossings c} 2 F_1(c) * (y-1) d[0] d[1] d[2]
    Laurent<Integer, 2> sum1bits[6];
    long writhe = 0;
    for (auto c : crossings_) {
        // TODO: We could do a bit more here to push expensive multiplications
        // outside the loop via more use of sum1bits[...]; however, we leave it
        // for now since the real bottleneck in this "accumulation stage" of
        // the algorithm is computing sum2, not sum1.
        size_t i = arcOrder[c->upper().prev().id()];
        size_t j = arcOrder[c->lower().prev().id()];
        if (c->sign() > 0) {
            ++writhe;
            sum1bits[0] += T2(adj(j, i)) *
                ( u[2] * T3(adj(j, i))
                - T3(adj(j, j)).shifted(0, 1)
                - u[1] * T3(adj(i, i)));
            sum1bits[0] += T2(adj(j, j)) * T3(adj(i, i)) * 2;
            sum1bits[0] -= T3(adj(j, j)) * T2(adj(i, i));
            sum1bits[1] += T3(adj(j, j)) * T1(adj(i, i));
            sum1bits[2] += T2(adj(j, i)) * T1(adj(i, i)).shifted(0, 1);
            sum1bits[2] -= T2(adj(j, j)) * T1(adj(i, i));
            sum1bits[3] -= T3(adj(i, i));

            sum1bits[4] += u[0].shifted(0, 1) * T1(adj(j, i)) *
                ( d[1] * T3(adj(j, j))
                + d[2] * ( T2(adj(j, i).shifted(1)) - T2(adj(j, j)) ));
            sum1bits[4] += u[2] * T3(adj(j, i)) *
                ( d01
                - d[1] * T1(adj(i, i)).shifted(0, 1)
                + d[0] * T2(adj(i, j))
                + d[0] * x[0] * T2(adj(j, j))
                - d[1] * ( u[0] * w[0] ) * T1(adj(j, i)));
        } else {
            --writhe;
            sum1bits[0] -= T2(adj(j, i)) *
                ( v[2] * T3(adj(j, i))
                - T3(adj(j, j)).shifted(0, -1)
                - v[1] * T3(adj(i, i)));
            sum1bits[0] -= T2(adj(j, j)) * T3(adj(i, i)) * 2;
            sum1bits[0] += T3(adj(j, j)) * T2(adj(i, i));
            sum1bits[1] -= T3(adj(j, j)) * T1(adj(i, i));
            sum1bits[2] -= T2(adj(j, i)) * T1(adj(i, i)).shifted(0, -1);
            sum1bits[2] += T2(adj(j, j)) * T1(adj(i, i));
            sum1bits[3] += T3(adj(i, i));

            sum1bits[5] += v[0].shifted(0, -1) * T1(adj(j, i)) *
                ( d[1] * T3(adj(j, j))
                + d[2] * ( T2(adj(j, i).shifted(-1)) - T2(adj(j, j)) ));
            sum1bits[5] += v[2] * T3(adj(j, i)) *
                ( d01
                - d[1] * T1(adj(i, i)).shifted(0, -1)
                + d[0] * T2(adj(i, j))
                + d[0] * x[1] * T2(adj(j, j))
                - d[1] * ( v[0] * w[1] ) * T1(adj(j, i)));
        }
    }
    Laurent<Integer, 2> sum1 = u[1] * d01 * d[2] * writhe +
        (u[1] * 2) * (d01 * sum1bits[3] +
            (d[0] * sum1bits[0] + d[1] * sum1bits[1] + d[2] * sum1bits[2])) +
        (std::move(sum1bits[4]) + std::move(sum1bits[5]).shifted(0, 1)) * 2;

#ifdef REGINA_TIMING_THETA
    auto stage2 = std::chrono::steady_clock::now();
    std::cerr << "Stage 2 (comb #1): "
        << (stage2 - stage1) / 1ms << "ms" << std::endl;
#endif

    // sum2 = sum_{crossings c0, c1} F_2(c0, c1) (y-1) d[0] d[1] d[2]
    Laurent<Integer, 2> sum2bits[4];
    for (auto c0 : crossings_) {
        size_t i0 = arcOrder[c0->upper().prev().id()];
        size_t j0 = arcOrder[c0->lower().prev().id()];
        for (auto c1 : crossings_) {
            size_t i1 = arcOrder[c1->upper().prev().id()];
            size_t j1 = arcOrder[c1->lower().prev().id()];

            const auto& p = adj(j1, i0);
            if (p.isZero())
                continue;
            const auto& q = adj(j0, i1);
            if (q.isZero())
                continue;

            #if 1
            if (c0->sign() > 0) {
                if (c1->sign() > 0) {
                    sum2bits[0].addProduct(
                        T1T2(p,
                            (adj(i1, i0) - p).shifted(1) +
                                adj(j1, j0) - adj(i1, j0)),
                        T3(q));
                } else {
                    sum2bits[1].addProduct(
                        T1T2(p,
                            ((adj(i1, i0) - p).shifted(1)
                                + adj(j1, j0) - adj(i1, j0)).shifted(1)),
                        T3(q));
                }
            } else {
                if (c1->sign() > 0) {
                    sum2bits[2].addProduct(
                        T1T2(p,
                            (adj(i1, i0) - p).shifted(-1)
                                + adj(j1, j0) - adj(i1, j0)),
                        T3(q));
                } else {
                    sum2bits[3].addProduct(
                        T1T2(p,
                            (adj(j1, j0) - adj(i1, j0)).shifted(1) +
                                adj(i1, i0) - p),
                        T3(q));
                }
            }
            #else
            if (c0->sign() > 0) {
                if (c1->sign() > 0) {
                    sum2bits[0].addProduct(T1T3(p, q),
                        (adj(i1, i0) - p).shifted(1) +
                            adj(j1, j0) - adj(i1, j0));
                } else {
                    sum2bits[1].addProduct(T1T3(p, q),
                        ((adj(i1, i0) - p).shifted(1)
                            + adj(j1, j0) - adj(i1, j0)).shifted(1));
                }
            } else {
                if (c1->sign() > 0) {
                    sum2bits[2].addProduct(T1T3(p, q),
                        (adj(i1, i0) - p).shifted(-1)
                            + adj(j1, j0) - adj(i1, j0));
                } else {
                    sum2bits[3].addProduct(T1T3(p, q),
                        (adj(j1, j0) - adj(i1, j0)).shifted(1) +
                            adj(i1, i0) - p);
                }
            }
            #endif
        }
    }
    Laurent<Integer, 2> sum2 =
        u[0] * ( u[2] * sum2bits[0] + v[2] * sum2bits[1]) +
        v[0] * ( u[2] * sum2bits[2] + v[2] * sum2bits[3]);

#ifdef REGINA_TIMING_THETA
    auto stage3 = std::chrono::steady_clock::now();
    std::cerr << "Stage 3 (comb #2): "
        << (stage3 - stage2) / 1ms << "ms" << std::endl;
#endif

    // sum3 = sum_{edges k} 2 F_3(k) * det, as a Laurent polynomial in T3 := xy
    Laurent<Integer> sum3;
    for (size_t id = 0; id < 2 * n; ++id)
        if (rot[id]) {
            size_t k = arcOrder[id];
            sum3 += (adj(k, k) * 2 - det) * rot[id];
            if (k == 0)
                sum3 += (adj(2 * n, 2 * n) * 2 - det) * rot[id];
        }

    // Next we compute comb = (y-1) θ.
    Laurent<Integer, 2> comb = std::move(sum1) +
        T3(std::move(sum3)) * u[1] * d01;
    for (auto it = comb.first(); it; ++it)
        if ((*it) % 2 != 0)
            throw ImpossibleScenario("theta(): coefficient parity error");
    comb /= 2;
    comb += std::move(sum2);
    comb.shift(2 * shift, 2 * shift);

    // Finally, we compute ans = comb / (y-1).
    Laurent<Integer, 2> ans;
    long needX, needY;
    Integer needCoeff;
    for (auto it = comb.first(); it; ++it) {
        if (needCoeff == 0) {
            needX = it.exp<0>();
            needY = it.exp<1>() + 1;
            needCoeff = -*it;
            ans.set(it.exp<0>(), it.exp<1>(), needCoeff);
        } else if (it.exp<0>() == needX) {
            for ( ; needY < it.exp<1>(); ++needY)
                ans.set(needX, needY, needCoeff);
            // Now it.exp<1>() == needY.
            needCoeff -= *it;
            if (needCoeff != 0)
                ans.set(needX, needY, needCoeff);
            ++needY;
        } else
            throw ImpossibleScenario("theta(): cannot divide by y-1");
    }
    if (needCoeff != 0)
        throw ImpossibleScenario("theta(): cannot divide by y-1");

#ifdef REGINA_TIMING_THETA
    auto stage4 = std::chrono::steady_clock::now();
    std::cerr << "Stage 4 (comb #3): "
        << (stage4 - stage3) / 1ms << "ms" << std::endl;
    std::cerr << "Total: "
        << (stage4 - stage0) / 1ms << "ms" << std::endl;
#endif

    if (! alexander_.has_value()) {
        // Stash away a copy of the Alexander polynomial, since we have just
        // computed it.  Here we normalise in the same way as alexander():
        // build a polynomial with all non-negative exponents whose constant
        // coefficient is positive.
        if (det.isZero()) {
            alexander_ = Polynomial<Integer>();
        } else {
            alexander_ = det.polynomial().first; // constant coefficient ≠ 0
            if ((*alexander_)[0] < 0)
                alexander_->negate();
        }
    }
    return *(theta_ = std::move(ans));
}

} // namespace regina

