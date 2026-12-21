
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

#include "maths/integer.h"
#include "maths/polynomial.h"
#include "maths/rational.h"
#include "utilities/stringutils.h"

#include "testhelper.h"

using regina::Integer;
using regina::Polynomial;
using regina::Rational;

namespace {
    const std::array<const Polynomial<Integer>, 17> integerCases {
        Polynomial<Integer>{} /* sets the type for the initialiser list */,
        {1}, {2}, {-1}, {0, 1}, {0, 0, 1},
        {-3, 2}, {4, 3, 6},
        {1, -1, 1}, {0, 1, -1, 1}, {0, 0, 1, -1, 1}, {1, -1, 1, -1, 1},
        {-1, 0, 0, 0, 1}, {-2, 0, 0, 0, 3}, {0, 2, 4, -2, 2},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}
    };

    const std::array<const Polynomial<Rational>, 22> rationalCases {
        Polynomial<Rational>{} /* sets the type for the initialiser list */,
        {1}, {2}, {{2,3}}, {-1}, {{-3,2}}, {0, 1}, {0, 0, 1},
        {-3, 2}, {4, 3, 6},
        {1, -1, 1}, {0, 1, -1, 1}, {0, 0, 1, -1, 1}, {1, -1, 1, -1, 1},
        {-1, 0, 0, 0, 1}, {-2, 0, 0, 0, 3}, {0, 2, 4, -2, 2},
        {{7,2}, {-3,5}, {4,3}},
        {0, {7,2}, {-3,5}, {4,3}},
        {0, 0, {7,2}, {-3,5}, {4,3}},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}
    };
}

class PolynomialTest : public testing::Test {
    protected:
        Polynomial<Integer> zero {};
        Polynomial<Integer> one { 1 };
        Polynomial<Integer> two { 2 };
        Polynomial<Integer> a { 1, -1, 1 };
        Polynomial<Integer> b { 0, 1, -1, 1 };
        Polynomial<Integer> c { 0, 0, 1, -1, 1 };
        Polynomial<Integer> d { 1, -1, 1, -1, 1 };
        Polynomial<Integer> e { 0, 2, 4, -2, 2 };

        template <typename T>
        static void verifyEqual(const Polynomial<T>& result,
                const Polynomial<T>& expect) {
            SCOPED_TRACE_REGINA(result);
            SCOPED_TRACE_REGINA(expect);

            EXPECT_EQ(result, expect);
            EXPECT_FALSE(result != expect);
            EXPECT_EQ(result.str(), expect.str());
            EXPECT_EQ(result.isZero(), expect.isZero());
            EXPECT_EQ(result.degree(), expect.degree());
        }

        template <typename T>
        static void verifyEqual(const Polynomial<T>& result,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(result);

            Polynomial<T> expect(coeffs);
            SCOPED_TRACE_REGINA(expect);

            verifyEqual(result, expect);
            if (coeffs.size() == 0) {
                EXPECT_TRUE(result.isZero());
                EXPECT_EQ(result.degree(), 0);
            } else {
                EXPECT_FALSE(result.isZero());
                EXPECT_EQ(result.degree() + 1, coeffs.size());
            }
        }

        template <typename T>
        void verifyPlus(const Polynomial<T>& x, const Polynomial<T>& y,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(x);
            SCOPED_TRACE_REGINA(y);

            verifyEqual(x + y, coeffs);
            verifyEqual((x + zero) + y, coeffs);
            verifyEqual(x + (y + zero), coeffs);
            verifyEqual((x + zero) + (y + zero), coeffs);

            verifyEqual(y + x, coeffs);
            verifyEqual((y + zero) + x, coeffs);
            verifyEqual(y + (x + zero), coeffs);
            verifyEqual((y + zero) + (x + zero), coeffs);

            {
                Polynomial<T> z(x);
                verifyEqual(z += y, coeffs);
            }
            {
                Polynomial<T> z(x);
                verifyEqual(z += (y + zero), coeffs);
            }
            {
                Polynomial<T> z(y);
                verifyEqual(z += x, coeffs);
            }
            {
                Polynomial<T> z(y);
                verifyEqual(z += (x + zero), coeffs);
            }
        }

        template <typename T>
        void verifyMinus(const Polynomial<T>& x, const Polynomial<T>& y,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(x);
            SCOPED_TRACE_REGINA(y);

            verifyEqual(x - y, coeffs);
            verifyEqual((x + zero) - y, coeffs);
            verifyEqual(x - (y + zero), coeffs);
            verifyEqual((x + zero) - (y + zero), coeffs);

            {
                Polynomial<T> z(x);
                verifyEqual(z -= y, coeffs);
            }
            {
                Polynomial<T> z(x);
                verifyEqual(z -= (y + zero), coeffs);
            }

            verifyPlus(x, -y, coeffs);
            {
                Polynomial<T> z(y);
                z.negate();
                verifyPlus(x, z, coeffs);
            }
        }

        template <typename T>
        void verifyMult(const Polynomial<T>& x, const T& y,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(x);
            SCOPED_TRACE_REGINA(y);

            verifyEqual(x * y, coeffs);
            verifyEqual((x + zero) * y, coeffs);
            verifyEqual(y * x, coeffs);
            verifyEqual(y * (x + zero), coeffs);
            {
                Polynomial<T> z(x);
                verifyEqual(z *= y, coeffs);
            }
        }

        template <typename T, regina::CppInteger U>
        void verifyMult(const Polynomial<T>& x, U y,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(x);
            SCOPED_TRACE_INTEGER(y);

            verifyEqual(x * y, coeffs);
            verifyEqual((x + zero) * y, coeffs);
            verifyEqual(y * x, coeffs);
            verifyEqual(y * (x + zero), coeffs);
            {
                Polynomial<T> z(x);
                verifyEqual(z *= y, coeffs);
            }

            verifyMult(x, T(y), coeffs);
        }

        template <typename T>
        void verifyDiv(const Polynomial<T>& x, const T& y,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(x);
            SCOPED_TRACE_REGINA(y);

            verifyEqual(x / y, coeffs);
            verifyEqual((x + zero) / y, coeffs);
            {
                Polynomial<T> z(x);
                verifyEqual(z /= y, coeffs);
            }
        }

        template <typename T, regina::CppInteger U>
        void verifyDiv(const Polynomial<T>& x, U y,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(x);
            SCOPED_TRACE_INTEGER(y);

            verifyEqual(x / y, coeffs);
            verifyEqual((x + zero) / y, coeffs);
            {
                Polynomial<T> z(x);
                verifyEqual(z /= y, coeffs);
            }

            verifyDiv(x, T(y), coeffs);
        }

        template <typename T>
        void verifyMult(const Polynomial<T>& x, const Polynomial<T>& y,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(x);
            SCOPED_TRACE_REGINA(y);

            verifyEqual(x * y, coeffs);
            verifyEqual((x + zero) * y, coeffs);
            verifyEqual(x * (y + zero), coeffs);
            verifyEqual((x + zero) * (y + zero), coeffs);

            verifyEqual(y * x, coeffs);
            verifyEqual((y + zero) * x, coeffs);
            verifyEqual(y * (x + zero), coeffs);
            verifyEqual((y + zero) * (x + zero), coeffs);

            {
                Polynomial<T> z(x);
                verifyEqual(z *= y, coeffs);
            }
            {
                Polynomial<T> z(x);
                verifyEqual(z *= (y + zero), coeffs);
            }
            {
                Polynomial<T> z(y);
                verifyEqual(z *= x, coeffs);
            }
            {
                Polynomial<T> z(y);
                verifyEqual(z *= (x + zero), coeffs);
            }
        }

        template <typename T>
        void verifyDiv(const Polynomial<T>& x, const Polynomial<T>& y,
                std::initializer_list<T> coeffs) {
            SCOPED_TRACE_REGINA(x);
            SCOPED_TRACE_REGINA(y);

            verifyEqual(x / y, coeffs);
            verifyEqual((x + zero) / y, coeffs);
            verifyEqual(x / (y + zero), coeffs);
            verifyEqual((x + zero) / (y + zero), coeffs);

            {
                Polynomial<T> z(x);
                verifyEqual(z /= y, coeffs);
            }
            {
                Polynomial<T> z(x);
                verifyEqual(z /= (y + zero), coeffs);
            }
        }
};

TEST_F(PolynomialTest, set) {
    Polynomial<Integer> x { 1, 2, 1 };

    verifyEqual<Integer>(x, {1, 2, 1});
    x.set(1, 3);
    verifyEqual<Integer>(x, {1, 3, 1});
    x.set(2, 0);
    verifyEqual<Integer>(x, {1, 3});
    x.set(1, 0);
    verifyEqual<Integer>(x, {1});
    x.set(1, 0);
    verifyEqual<Integer>(x, {1});
    x.set(0, 0);
    verifyEqual<Integer>(x, {});
    x.set(0, 0);
    verifyEqual<Integer>(x, {});
    x.set(2, 1);
    verifyEqual<Integer>(x, {0, 0, 1});
}

TEST_F(PolynomialTest, arithmetic) {
    verifyEqual<Integer>(zero, {});

    verifyEqual<Integer>(-zero, {});
    verifyEqual<Integer>(-a, {-1, 1, -1});
    verifyEqual<Integer>(-c, {0, 0, -1, 1, -1});

    verifyPlus<Integer>(zero, zero, {});
    verifyPlus<Integer>(a, zero, {1, -1, 1});
    verifyPlus<Integer>(a, b, {1, 0, 0, 1});
    verifyPlus<Integer>(b, d, {1, 0, 0, 0, 1});
    verifyPlus<Integer>(c, d, {1, -1, 2, -2, 2});

    verifyMinus<Integer>(zero, zero, {});
    verifyMinus<Integer>(a, zero, {1, -1, 1});
    verifyMinus<Integer>(zero, a, {-1, 1, -1});
    verifyMinus<Integer>(a, b, {1, -2, 2, -1});
    verifyMinus<Integer>(b, d, {-1, 2, -2, 2, -1});
    verifyMinus<Integer>(c, d, {-1, 1});
    verifyMinus<Integer>(d, c, {1, -1});
    verifyMinus<Integer>(a, a, {});

    verifyMult<Integer>(zero, 0, {});
    verifyMult<Integer>(zero, 1, {});
    verifyMult<Integer>(zero, 2, {});
    verifyMult<Integer>(a, 0, {});
    verifyMult<Integer>(a, 1, {1, -1, 1});
    verifyMult<Integer>(a, -1, {-1, 1, -1});
    verifyMult<Integer>(a, 2, {2, -2, 2});

    verifyDiv<Integer>(zero, 1, {});
    verifyDiv<Integer>(zero, 2, {});
    verifyDiv<Integer>(a, 1, {1, -1, 1});
    verifyDiv<Integer>(a, -1, {-1, 1, -1});
    verifyDiv<Integer>(e, 2, {0, 1, 2, -1, 1});

    verifyMult<Integer>(zero, zero, {});
    verifyMult<Integer>(zero, a, {});
    verifyMult<Integer>(a, b, {0, 1, -2, 3, -2, 1});

    verifyDiv<Integer>(zero, one, {});
    verifyDiv<Integer>(zero, a, {});
    verifyDiv<Integer>(a, one, {1, -1, 1});
    verifyDiv<Integer>(a, -one, {-1, 1, -1});
    verifyDiv<Integer>(e, two, {0, 1, 2, -1, 1});
    verifyDiv<Integer>(a, a, {1});
    verifyDiv<Integer>(b, a, {0, 1});
    verifyDiv<Integer>(c, a, {0, 0, 1});
    verifyDiv<Integer>(c, b, {0, 1});
    verifyDiv<Integer>(d, a, {0, 0, 1}); // leaves remainder
    verifyDiv<Integer>(e, a, {2, 0, 2}); // leaves remainder
    verifyDiv<Integer>(e * d, d, {0, 2, 4, -2, 2});

    {
        Polynomial<Integer> x(a);
        verifyEqual<Integer>(x + x, {2, -2, 2});
        verifyEqual<Integer>(x += x, {2, -2, 2});
    }
    {
        Polynomial<Integer> x(a);
        verifyEqual<Integer>(x - x, {});
        verifyEqual<Integer>(x -= x, {});
    }
    {
        Polynomial<Integer> x = {1, 0, 1};
        verifyEqual<Integer>(x * x, {1, 0, 2, 0, 1});
        verifyEqual<Integer>(x *= x, {1, 0, 2, 0, 1});
    }
    {
        Polynomial<Integer> x(a);
        verifyEqual<Integer>(x / x, {1});
        verifyEqual<Integer>(x /= x, {1});
    }
}

namespace {
    template <regina::CoefficientDomain T>
    void verifyDivisionAlg(const Polynomial<T>& x,
            const Polynomial<T>& divisor) {
        auto [q, r] = x.divisionAlg(divisor);

        EXPECT_EQ(x, q * divisor + r);
        if (! r.isZero())
            EXPECT_LT(r.degree(), divisor.degree());
    }
}

TEST_F(PolynomialTest, divisionAlg) {
    for (const auto& x : rationalCases) {
        SCOPED_TRACE_REGINA(x);
        for (const auto& y : rationalCases) {
            if (y.isZero())
                continue;
            SCOPED_TRACE_REGINA(y);
            verifyDivisionAlg(x, y);
        }
        verifyDivisionAlg(x, x);
    }

    for (const auto& x : integerCases) {
        SCOPED_TRACE_REGINA(x);
        // TODO: Test cases where the quotient [x/y] exists over the integers.
        #if 0
        for (const auto& y : integerCases) {
            if (y.isZero())
                continue;
            SCOPED_TRACE_REGINA(y);
            verifyDivisionAlg(x, y);
        }
        #endif
        verifyDivisionAlg(x, x);
    }
}

namespace {
    template <regina::Field T>
    void verifyGcd(const Polynomial<T>& x, const Polynomial<T>& y) {
        auto [d, u, v] = x.gcdWithCoeffs(y);

        if (x.isZero() && y.isZero()) {
            EXPECT_TRUE(d.isZero());
            EXPECT_TRUE(u.isZero());
            EXPECT_TRUE(v.isZero());
            return;
        }

        ASSERT_FALSE(d.isZero());
        EXPECT_TRUE(d.isMonic());

        auto [qx, rx] = x.divisionAlg(d);
        auto [qy, ry] = y.divisionAlg(d);

        EXPECT_TRUE(rx.isZero());
        EXPECT_TRUE(ry.isZero());
        EXPECT_EQ(qx * d, x);
        EXPECT_EQ(qy * d, y);
        EXPECT_EQ(u * x + v * y, d);
    }
}

TEST_F(PolynomialTest, gcd) {
    for (const auto& x : rationalCases) {
        SCOPED_TRACE_REGINA(x);
        for (const auto& y : rationalCases) {
            SCOPED_TRACE_REGINA(y);
            verifyGcd(x, y);
        }
        verifyGcd(x, x);
    }
}
