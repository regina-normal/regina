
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
#include "maths/sparsematrix.h"
#include "maths/vector.h"

#include "testhelper.h"

using regina::AnyInteger;
using regina::Matrix;

template <AnyInteger T> using Sparse = regina::SparseMatrix<T, 2>;

template <regina::AnyInteger T>
class SparseMatrixTest : public testing::Test {
    protected:
        Sparse<T> empty;
        Sparse<T> noRows { 0, 3 };
        Sparse<T> noCols { 3, 0 };
        Sparse<T> zero3 { 3 };
        Sparse<T> zero34 { 3, 4 };
        Sparse<T> zero43 { 4, 3 };
        Sparse<T> identity3 { Sparse<T>::identity(3) };
        Sparse<T> identity34 { 3, 4 };
        Sparse<T> identity43 { 4, 3 };
        Sparse<T> one { 1 };
        Sparse<T> minusOne { 1 };
        Sparse<T> two { 1 };
        Sparse<T> square2 { 2, 2 };
        Sparse<T> square3 { 3, 3 };
        Sparse<T> perm4 { 4, 4 };

        const std::array<std::reference_wrapper<const Sparse<T>>, 15> cases {
            std::cref(empty), std::cref(noRows), std::cref(noCols),
            std::cref(zero3), std::cref(zero34), std::cref(zero43),
            std::cref(identity3), std::cref(identity34), std::cref(identity43),
            std::cref(one), std::cref(minusOne), std::cref(two),
            std::cref(square2), std::cref(square3), std::cref(perm4)
        };

    public:
        SparseMatrixTest() {
            identity34.makeIdentity();
            identity43.makeIdentity();
            one.set(0, 0, 1);
            minusOne.set(0, 0, -1);
            two.set(0, 0, 2);

            square2.set(0, 0, 1);
            square2.set(0, 1, 2);
            square2.set(1, 0, -3);
            square2.set(1, 1, 4);

            square3.set(0, 1, 4);
            square3.set(0, 2, -5);
            square3.set(1, 0, 3);
            square3.set(1, 2, -2);
            square3.set(2, 0, 8);
            square3.set(2, 1, -7);

            perm4.set(0, 1, 1);
            perm4.set(1, 3, 1);
            perm4.set(2, 0, 1);
            perm4.set(3, 2, 1);
        }
};

/**
 * Holds several test cases for working with integer matrices.
 *
 * These cases are deliberately non-static, so that the programmer has the
 * option to decide if/when they are rebuilt from scratch.
 */
template <AnyInteger T>
struct SparseMatrixCases {
};

namespace {
    template <AnyInteger T>
    void validate(const Sparse<T>& m, size_t rows, size_t columns) {
        EXPECT_NO_THROW({ m.validate(); });
        ASSERT_EQ(m.rows(), rows);
        ASSERT_EQ(m.columns(), columns);
    }

    template <AnyInteger T>
    void validateEmpty(const Sparse<T>& m) {
        validate(m, 0, 0);
        EXPECT_EQ(m, Sparse<T>());
    }

    template <AnyInteger T>
    void validateNoRows(const Sparse<T>& m, size_t columns) {
        validate(m, 0, columns);
        EXPECT_EQ(m, Sparse<T>(0, columns));
    }

    template <AnyInteger T>
    void validateNoColumns(const Sparse<T>& m, size_t rows) {
        validate(m, rows, 0);
        EXPECT_EQ(m, Sparse<T>(rows, 0));
    }

    template <AnyInteger T>
    void validateIdentity(const Sparse<T>& m, size_t size) {
        validate(m, size, size);
        for (size_t i = 0; i < size; ++i)
            for (size_t j = 0; j < size; ++j)
                EXPECT_EQ(m(i, j), i == j ? 1 : 0);
    }

    template <AnyInteger T>
    void validateZero(const Sparse<T>& m, size_t rows, size_t columns) {
        validate(m, rows, columns);
        for (size_t i = 0; i < rows; ++i)
            for (size_t j = 0; j < columns; ++j)
                EXPECT_EQ(m(i, j), 0);
    }

    template <AnyInteger T>
    void validate(const Sparse<T>& m, const Sparse<T>& expect) {
        validate(m, expect.rows(), expect.columns());
        for (size_t i = 0; i < m.rows(); ++i)
            for (size_t j = 0; j < m.columns(); ++j)
                EXPECT_EQ(m(i, j), expect(i, j));
    }

    template <AnyInteger T>
    void validate(const Sparse<T>& m, const Matrix<T>& expect) {
        validate(m, expect.rows(), expect.columns());
        for (size_t i = 0; i < m.rows(); ++i)
            for (size_t j = 0; j < m.columns(); ++j)
                EXPECT_EQ(m(i, j), expect(i, j));
    }

    template <AnyInteger T, std::regular_invocable<size_t, size_t> ComputeEntry>
    void validate(const Sparse<T>& m, size_t rows, size_t columns,
            ComputeEntry&& expectedEntry) {
        validate(m, rows, columns);
        for (size_t i = 0; i < rows; ++i)
            for (size_t j = 0; j < columns; ++j)
                EXPECT_EQ(m(i, j), expectedEntry(i, j));
    }
} // anonymous namespace

using SparseMatrixIntegerTypes = ::testing::Types<regina::Integer, int>;
TYPED_TEST_SUITE(SparseMatrixTest, SparseMatrixIntegerTypes);

TYPED_TEST(SparseMatrixTest, construct) {
    validateEmpty(Sparse<TypeParam>());

    validateEmpty(Sparse<TypeParam>(0));
    validateEmpty(Sparse<TypeParam>(0, 0));
    validateNoRows(Sparse<TypeParam>(0, 3), 3);
    validateNoColumns(Sparse<TypeParam>(3, 0), 3);

    validateZero(Sparse<TypeParam>(1), 1, 1);
    validateZero(Sparse<TypeParam>(3), 3, 3);
    validateZero(Sparse<TypeParam>(3, 4), 3, 4);
    validateZero(Sparse<TypeParam>(4, 3), 4, 3);

    for (const Sparse<TypeParam>& c : this->cases) {
        SCOPED_TRACE_REGINA(c);
        {
            Sparse<TypeParam> x(c);
            validate(x, c);
            Sparse<TypeParam> y(std::move(x));
            validate(y, c);
        }
    }
}

TYPED_TEST(SparseMatrixTest, assign) {
    for (const Sparse<TypeParam>& c : this->cases) {
        SCOPED_TRACE_REGINA(c);
        for (const Sparse<TypeParam>& d : this->cases) {
            SCOPED_TRACE_REGINA(d);
            {
                Sparse<TypeParam> x(c);
                validate(x, c);
                x = d;
                validate(x, d);
            }
            {
                Sparse<TypeParam> x(c), y(d);
                validate(x, c);
                validate(y, d);
                x = std::move(y);
                validate(x, d);
            }
        }
    }
}

TYPED_TEST(SparseMatrixTest, dimensions) {
    // This test is where we also perform basic validation on all of our
    // standard test cases.
    validate(this->empty, 0, 0);
    validate(this->noRows, 0, 3);
    validate(this->noCols, 3, 0);
    validate(this->zero3, 3, 3);
    validate(this->zero34, 3, 4);
    validate(this->zero43, 4, 3);
    validate(this->identity3, 3, 3);
    validate(this->identity34, 3, 4);
    validate(this->identity43, 4, 3);
    validate(this->one, 1, 1);
    validate(this->minusOne, 1, 1);
    validate(this->two, 1, 1);
    validate(this->square2, 2, 2);
    validate(this->square3, 3, 3);
    validate(this->perm4, 4, 4);
}

TYPED_TEST(SparseMatrixTest, entry) {
    // This tests both read and write variants of entry().
    // We do not work very hard here, since entry() is already being
    // verified through many other tests in this suite.
    // We just verify that we can read and write from/to every cell in the
    // matrix.
    const size_t rows = 3;
    const size_t columns = 4;
    Sparse<TypeParam> m(rows, columns);

    for (size_t r = 0; r < rows; ++r) {
        EXPECT_EQ(m(r, 0), 0);
        EXPECT_EQ(m(r, 1), 0);
        EXPECT_EQ(m(r, columns - 1), 0);

        // Append (empty row):
        m.set(r, 0, 3 * r + 1);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 3 * r + 1);
        EXPECT_EQ(m(r, 1), 0);
        EXPECT_EQ(m(r, columns - 1), 0);

        // Append (non-empty row):
        m.set(r, columns - 1, 3 * r + 2);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 3 * r + 1);
        EXPECT_EQ(m(r, 1), 0);
        EXPECT_EQ(m(r, columns - 1), 3 * r + 2);

        // Throw on attempted insert:
        EXPECT_THROW({ m.set(r, 1, -1); }, regina::InvalidArgument);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 3 * r + 1);
        EXPECT_EQ(m(r, 1), 0);
        EXPECT_EQ(m(r, columns - 1), 3 * r + 2);

        // Erase (beginning of row):
        m.set(r, 0, 0);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 0);
        EXPECT_EQ(m(r, 1), 0);
        EXPECT_EQ(m(r, columns - 1), 3 * r + 2);

        // Insert:
        m.set(r, 1, 3 * r + 7);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 0);
        EXPECT_EQ(m(r, 1), 3 * r + 7);
        EXPECT_EQ(m(r, columns - 1), 3 * r + 2);

        // Erase (end of row):
        m.set(r, columns - 1, 0);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 0);
        EXPECT_EQ(m(r, 1), 3 * r + 7);
        EXPECT_EQ(m(r, columns - 1), 0);

        // Insert:
        m.set(r, 0, 3 * r + 9);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 3 * r + 9);
        EXPECT_EQ(m(r, 1), 3 * r + 7);
        EXPECT_EQ(m(r, columns - 1), 0);

        // Throw on attempted append:
        EXPECT_THROW({ m.set(r, columns - 1, -1); }, regina::InvalidArgument);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 3 * r + 9);
        EXPECT_EQ(m(r, 1), 3 * r + 7);
        EXPECT_EQ(m(r, columns - 1), 0);

        // Replace (beginning of row):
        m.set(r, 0, 3 * r + 11);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 3 * r + 11);
        EXPECT_EQ(m(r, 1), 3 * r + 7);
        EXPECT_EQ(m(r, columns - 1), 0);

        // Erase (end of row):
        m.set(r, 1, 0);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 3 * r + 11);
        EXPECT_EQ(m(r, 1), 0);
        EXPECT_EQ(m(r, columns - 1), 0);

        // Replace (end of row):
        m.set(r, columns - 1, 3 * r + 13);
        EXPECT_NO_THROW({ m.validate(); });
        EXPECT_EQ(m(r, 0), 3 * r + 11);
        EXPECT_EQ(m(r, 1), 0);
        EXPECT_EQ(m(r, columns - 1), 3 * r + 13);
    }
}

TYPED_TEST(SparseMatrixTest, swap) {
    for (const Sparse<TypeParam>& c : this->cases) {
        SCOPED_TRACE_REGINA(c);
        for (const Sparse<TypeParam>& d : this->cases) {
            SCOPED_TRACE_REGINA(d);
            {
                Sparse<TypeParam> x(c);
                Sparse<TypeParam> y(d);
                x.swap(y);
                validate(x, d);
                validate(y, c);
            }
            {
                Sparse<TypeParam> x(c);
                Sparse<TypeParam> y(d);
                swap(x, y);
                validate(x, d);
                validate(y, c);
            }
        }
    }
}

TYPED_TEST(SparseMatrixTest, moveThenAssign) {
    for (const Sparse<TypeParam>& c : this->cases) {
        SCOPED_TRACE_REGINA(c);

        // Here *junk indicates the initial value of y.  The point of this
        // is to ensure that, when moving x into y, we don't end up with
        // unwanted residue from this junk living within x.
        //
        // We also allow junk to be cases.end() which means that y should be
        // default constructed (hence the awkward structure of this loop).
        auto junk = this->cases.begin();
        while (true) {
            for (const Sparse<TypeParam>& d : this->cases) {
                SCOPED_TRACE_REGINA(d);
                {
                    Sparse<TypeParam> x(c);
                    validate(x, c);
                    Sparse<TypeParam> y;
                    if (junk != this->cases.end()) {
                        y = *junk;
                        validate(y, junk->get());
                    } else {
                        validateEmpty(y);
                    }

                    y = std::move(x);
                    x = d;
                    validate(x, d);
                    validate(y, c);
                }
                {
                    Sparse<TypeParam> x(c);
                    validate(x, c);
                    Sparse<TypeParam> y;
                    if (junk != this->cases.end()) {
                        y = *junk;
                        validate(y, junk->get());
                    } else {
                        validateEmpty(y);
                    }

                    y = std::move(x);
                    x = Sparse<TypeParam>(d);
                    validate(x, d);
                    validate(y, c);
                }
            }

            if (junk == this->cases.end())
                break;
            ++junk;
        }
    }
}

TYPED_TEST(SparseMatrixTest, comparison) {
    for (const Sparse<TypeParam>& c : this->cases) {
        SCOPED_TRACE_REGINA(c);

        EXPECT_TRUE(c == c);
        EXPECT_TRUE(c == Sparse<TypeParam>(c));
        EXPECT_FALSE(c != c);
        EXPECT_FALSE(c != Sparse<TypeParam>(c));

        for (const Sparse<TypeParam>& d : this->cases) {
            if (std::addressof(c) == std::addressof(d))
                continue;

            SCOPED_TRACE_REGINA(d);
            EXPECT_FALSE(c == d);
            EXPECT_TRUE(c != d);
        }
    }
}

TYPED_TEST(SparseMatrixTest, dense) {
    for (const Sparse<TypeParam>& c : this->cases) {
        SCOPED_TRACE_REGINA(c);

        Matrix<TypeParam> dense = c.dense();

        EXPECT_NO_THROW({ dense.validate(); });
        ASSERT_EQ(dense.rows(), c.rows());
        ASSERT_EQ(dense.columns(), c.columns());
        for (size_t i = 0; i < c.rows(); ++i)
            for (size_t j = 0; j < c.columns(); ++j)
                EXPECT_EQ(dense(i, j), c(i, j));
    }
}

TYPED_TEST(SparseMatrixTest, output) {
    // Just test a handful of cases, to verify that things look ok.
    // Note that 0x0, 0xk and kx0 matrices are already tested elsewhere.

    EXPECT_EQ(this->empty.str(), "(empty 0x0 matrix)");
    EXPECT_EQ(this->noRows.str(), "(empty 0x3 matrix)");
    EXPECT_EQ(this->noCols.str(), "(empty 3x0 matrix)");
    EXPECT_EQ(this->zero3.str(), "[[ 0 0 0 ] [ 0 0 0 ] [ 0 0 0 ]]");
    EXPECT_EQ(this->zero34.str(), "[[ 0 0 0 0 ] [ 0 0 0 0 ] [ 0 0 0 0 ]]");
    EXPECT_EQ(this->zero43.str(), "[[ 0 0 0 ] [ 0 0 0 ] [ 0 0 0 ] [ 0 0 0 ]]");
    EXPECT_EQ(this->identity3.str(), "[[ 1 0 0 ] [ 0 1 0 ] [ 0 0 1 ]]");
    EXPECT_EQ(this->identity34.str(),
        "[[ 1 0 0 0 ] [ 0 1 0 0 ] [ 0 0 1 0 ]]");
    EXPECT_EQ(this->identity43.str(),
        "[[ 1 0 0 ] [ 0 1 0 ] [ 0 0 1 ] [ 0 0 0 ]]");
    EXPECT_EQ(this->one.str(), "[[ 1 ]]");
    EXPECT_EQ(this->minusOne.str(), "[[ -1 ]]");
    EXPECT_EQ(this->two.str(), "[[ 2 ]]");
    EXPECT_EQ(this->square2.str(), "[[ 1 2 ] [ -3 4 ]]");
    EXPECT_EQ(this->square3.str(), "[[ 0 4 -5 ] [ 3 0 -2 ] [ 8 -7 0 ]]");
    EXPECT_EQ(this->perm4.str(),
        "[[ 0 1 0 0 ] [ 0 0 0 1 ] [ 1 0 0 0 ] [ 0 0 1 0 ]]");

    EXPECT_EQ(this->empty.detail(), "(empty 0x0 matrix)\n");
    EXPECT_EQ(this->noRows.detail(), "(empty 0x3 matrix)\n");
    EXPECT_EQ(this->noCols.detail(), "(empty 3x0 matrix)\n");
    EXPECT_EQ(this->zero3.detail(), "0 0 0\n0 0 0\n0 0 0\n");
    EXPECT_EQ(this->zero34.detail(), "0 0 0 0\n0 0 0 0\n0 0 0 0\n");
    EXPECT_EQ(this->zero43.detail(), "0 0 0\n0 0 0\n0 0 0\n0 0 0\n");
    EXPECT_EQ(this->identity3.detail(), "1 0 0\n0 1 0\n0 0 1\n");
    EXPECT_EQ(this->identity34.detail(), "1 0 0 0\n0 1 0 0\n0 0 1 0\n");
    EXPECT_EQ(this->identity43.detail(), "1 0 0\n0 1 0\n0 0 1\n0 0 0\n");
    EXPECT_EQ(this->one.detail(), "1\n");
    EXPECT_EQ(this->minusOne.detail(), "-1\n");
    EXPECT_EQ(this->two.detail(), "2\n");
    EXPECT_EQ(this->square2.detail(), "1 2\n-3 4\n");
    EXPECT_EQ(this->square3.detail(), "0 4 -5\n3 0 -2\n8 -7 0\n");
    EXPECT_EQ(this->perm4.detail(), "0 1 0 0\n0 0 0 1\n1 0 0 0\n0 0 1 0\n");
}

namespace {
    template <AnyInteger T>
    void verifyIdentityZero(size_t rows, size_t columns) {
        // This tests makeIdentity(), identity(), isIdentity(), and isZero().

        {
            Sparse<T> idSquare = Sparse<T>::identity(rows);
            validateIdentity(idSquare, rows);
            EXPECT_TRUE(idSquare.isIdentity());
            for (size_t i = 0; i < rows; ++i)
                for (size_t j = 0; j < rows; ++j) {
                    idSquare.set(i, j, i == j ? 0 : 1);
                    EXPECT_FALSE(idSquare.isIdentity());
                    idSquare.set(i, j, i == j ? 1 : 0);
                    EXPECT_TRUE(idSquare.isIdentity());
                }
        }

        {
            Sparse<T> zero(rows, columns);
            EXPECT_TRUE(zero.isZero());
            for (size_t i = 0; i < rows; ++i)
                for (size_t j = 0; j < columns; ++j) {
                    zero.set(i, j, 1);
                    EXPECT_FALSE(zero.isZero());
                    zero.set(i, j, 0);
                    EXPECT_TRUE(zero.isZero());
                }
        }

        {
            Sparse<T> id(rows, columns);
            if (columns > 0)
                for (size_t i = 0; i < rows; ++i) {
                    id.set(i, 0, 2);
                    id.set(i, columns - 1, 3);
                }
            EXPECT_EQ(id.isIdentity(), rows == 0 && columns == 0);
            id.makeIdentity();
            validate(id, rows, columns, [](size_t r, size_t c) {
                return r == c ? 1 : 0;
            });
            EXPECT_EQ(id.isIdentity(), rows == columns);
            EXPECT_EQ(id.isZero(), rows == 0 || columns == 0);

            Sparse<T> alt(rows, columns); // leave entries unininitialised
            alt.makeIdentity();
            validate(alt, id);
        }
    }
} // anonymous namespace

TYPED_TEST(SparseMatrixTest, identityZero) {
    verifyIdentityZero<TypeParam>(0, 0);
    verifyIdentityZero<TypeParam>(0, 3);
    verifyIdentityZero<TypeParam>(3, 0);

    for (size_t i = 1; i <= 5; ++i) {
        // The case i == 3 is square (i == 6 - i).
        verifyIdentityZero<TypeParam>(i, 6 - i);
    }
}

namespace {
    template <AnyInteger T>
    void verifyProduct(const Sparse<T>& lhs, const Matrix<T>& rhs) {
        // This tests matrix-matrix and matrix-vector products.
        // It is assumed that lhs and rhs have compatible dimensions.

        Matrix<T> prod = lhs * rhs;
        EXPECT_NO_THROW(prod.validate());
        EXPECT_EQ(prod, lhs.dense() * rhs);

        {
            auto ans = lhs * regina::Vector<T>(lhs.columns(), 0);
            EXPECT_EQ(ans.size(), lhs.rows());
            EXPECT_TRUE(ans.isZero());
        }
        for (size_t c = 0; c < rhs.columns(); ++c) {
            auto ans = lhs * rhs.columnVector(c);
            EXPECT_EQ(ans.size(), lhs.rows());
            EXPECT_EQ(ans, prod.columnVector(c));
        }

        EXPECT_THROW({ lhs * regina::Vector<T>(lhs.columns() + 1); },
            regina::InvalidArgument);
    }
} // anonymous namespace

TYPED_TEST(SparseMatrixTest, product) {
    for (const Sparse<TypeParam>& m : this->cases) {
        for (const Sparse<TypeParam>& n : this->cases) {
            if (m.columns() == n.rows()) {
                EXPECT_NO_THROW({ verifyProduct(m, n.dense()); });
            } else {
                EXPECT_THROW({ m * n.dense(); }, regina::InvalidArgument);
            }

            if (m.columns() == n.columns()) {
                EXPECT_NO_THROW({ verifyProduct(m, n.dense().transpose()); });
            } else {
                EXPECT_THROW({ m * n.dense().transpose(); },
                    regina::InvalidArgument);
            }
        }
    }
}

namespace {
    template <AnyInteger T>
    requires regina::IntegralDomain<T>
    void verifyAdjugate(const Sparse<T>& m) {
        ASSERT_EQ(m.rows(), m.columns());
        EXPECT_EQ(m.adjugate(), m.dense().adjugate());
    }
} // anonymous namespace

TYPED_TEST(SparseMatrixTest, determinantAdjugate) {
    // Work through all of our usual square Matrix cases, and just a couple of
    // our usual non-square cases.

    // We can test adjugates for regina::Integer, but not native C++ integeri
    // types.
    if constexpr (regina::IntegralDomain<TypeParam>) {
        EXPECT_THROW({ this->noRows.adjugate(); },
            regina::FailedPrecondition);
        EXPECT_THROW({ this->noCols.adjugate(); },
            regina::FailedPrecondition);
        EXPECT_THROW({ this->identity34.adjugate(); },
            regina::FailedPrecondition);
        EXPECT_THROW({ this->identity43.adjugate(); },
            regina::FailedPrecondition);

        verifyAdjugate(this->empty);
        verifyAdjugate(this->zero3);
        verifyAdjugate(this->identity3);
        verifyAdjugate(this->one);
        verifyAdjugate(this->minusOne);
        verifyAdjugate(this->two);
        verifyAdjugate(this->square2);
        verifyAdjugate(this->square3);
        verifyAdjugate(this->perm4);
    }
}

