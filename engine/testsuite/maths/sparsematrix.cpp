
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

using regina::Integer;
using regina::SparseMatrix;

using M = SparseMatrix<Integer, 2>;

/**
 * Holds several test cases for working with integer matrices.
 *
 * These cases are deliberately non-static, so that the programmer has the
 * option to decide if/when they are rebuilt from scratch.
 */
struct SparseMatrixTests {
    M empty;
    M noRows { 0, 3 };
    M noCols { 3, 0 };
    M zero3 { 3 };
    M zero34 { 3, 4 };
    M zero43 { 4, 3 };
    M identity3 { M::identity(3) };
    M identity34 { 3, 4 };
    M identity43 { 4, 3 };
    M one { 1 };
    M minusOne { 1 };
    M two { 1 };
    M square2 { 2, 2 };
    M square3 { 3, 3 };
    M perm4 { 4, 4 };

    const std::array<std::reference_wrapper<const M>, 15> cases {
        std::cref(empty), std::cref(noRows), std::cref(noCols),
        std::cref(zero3), std::cref(zero34), std::cref(zero43),
        std::cref(identity3), std::cref(identity34), std::cref(identity43),
        std::cref(one), std::cref(minusOne), std::cref(two),
        std::cref(square2), std::cref(square3), std::cref(perm4)
    };

    SparseMatrixTests() {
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

namespace {
    void validate(const M& m, size_t rows, size_t columns) {
        EXPECT_NO_THROW({ m.validate(); });
        ASSERT_EQ(m.rows(), rows);
        ASSERT_EQ(m.columns(), columns);
    }

    void validateEmpty(const M& m) {
        validate(m, 0, 0);
        EXPECT_EQ(m, M());
    }

    void validateNoRows(const M& m, size_t columns) {
        validate(m, 0, columns);
        EXPECT_EQ(m, M(0, columns));
    }

    void validateNoColumns(const M& m, size_t rows) {
        validate(m, rows, 0);
        EXPECT_EQ(m, M(rows, 0));
    }

    void validateIdentity(const M& m, size_t size) {
        validate(m, size, size);
        for (size_t i = 0; i < size; ++i)
            for (size_t j = 0; j < size; ++j)
                EXPECT_EQ(m(i, j), i == j ? 1 : 0);
    }

    void validateZero(const M& m, size_t rows, size_t columns) {
        validate(m, rows, columns);
        for (size_t i = 0; i < rows; ++i)
            for (size_t j = 0; j < columns; ++j)
                EXPECT_EQ(m(i, j), 0);
    }

    void validate(const M& m, const M& expect) {
        validate(m, expect.rows(), expect.columns());
        for (size_t i = 0; i < m.rows(); ++i)
            for (size_t j = 0; j < m.columns(); ++j)
                EXPECT_EQ(m(i, j), expect(i, j));
    }

    void validate(const M& m, const regina::Matrix<Integer>& expect) {
        validate(m, expect.rows(), expect.columns());
        for (size_t i = 0; i < m.rows(); ++i)
            for (size_t j = 0; j < m.columns(); ++j)
                EXPECT_EQ(m(i, j), expect(i, j));
    }

    template <std::regular_invocable<size_t, size_t> ComputeEntry>
    void validate(const M& m, size_t rows, size_t columns,
            ComputeEntry&& expectedEntry) {
        validate(m, rows, columns);
        for (size_t i = 0; i < rows; ++i)
            for (size_t j = 0; j < columns; ++j)
                EXPECT_EQ(m(i, j), expectedEntry(i, j));
    }
} // anonymous namespace

TEST(SparseMatrixTest, construct) {
    validateEmpty(M());

    validateEmpty(M(0));
    validateEmpty(M(0, 0));
    validateNoRows(M(0, 3), 3);
    validateNoColumns(M(3, 0), 3);

    validateZero(M(1), 1, 1);
    validateZero(M(3), 3, 3);
    validateZero(M(3, 4), 3, 4);
    validateZero(M(4, 3), 4, 3);

    const SparseMatrixTests tests;
    for (const M& c : tests.cases) {
        SCOPED_TRACE_REGINA(c);
        {
            M x(c);
            validate(x, c);
            M y(std::move(x));
            validate(y, c);
        }
    }
}

TEST(SparseMatrixTest, assign) {
    const SparseMatrixTests tests;
    for (const M& c : tests.cases) {
        SCOPED_TRACE_REGINA(c);
        for (const M& d : tests.cases) {
            SCOPED_TRACE_REGINA(d);
            {
                M x(c);
                validate(x, c);
                x = d;
                validate(x, d);
            }
            {
                M x(c), y(d);
                validate(x, c);
                validate(y, d);
                x = std::move(y);
                validate(x, d);
            }
        }
    }
}

TEST(SparseMatrixTest, dimensions) {
    // This test is where we also perform basic validation on all of our
    // standard test cases.
    const SparseMatrixTests tests;

    validate(tests.empty, 0, 0);
    validate(tests.noRows, 0, 3);
    validate(tests.noCols, 3, 0);
    validate(tests.zero3, 3, 3);
    validate(tests.zero34, 3, 4);
    validate(tests.zero43, 4, 3);
    validate(tests.identity3, 3, 3);
    validate(tests.identity34, 3, 4);
    validate(tests.identity43, 4, 3);
    validate(tests.one, 1, 1);
    validate(tests.minusOne, 1, 1);
    validate(tests.two, 1, 1);
    validate(tests.square2, 2, 2);
    validate(tests.square3, 3, 3);
    validate(tests.perm4, 4, 4);
}

TEST(SparseMatrixTest, entry) {
    // This tests both read and write variants of entry().
    // We do not work very hard here, since entry() is already being
    // verified through many other tests in this suite.
    // We just verify that we can read and write from/to every cell in the
    // matrix.
    const size_t rows = 3;
    const size_t columns = 4;
    M m(rows, columns);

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

TEST(SparseMatrixTest, swap) {
    const SparseMatrixTests tests;
    for (const M& c : tests.cases) {
        SCOPED_TRACE_REGINA(c);
        for (const M& d : tests.cases) {
            SCOPED_TRACE_REGINA(d);
            {
                M x(c);
                M y(d);
                x.swap(y);
                validate(x, d);
                validate(y, c);
            }
            {
                M x(c);
                M y(d);
                swap(x, y);
                validate(x, d);
                validate(y, c);
            }
        }
    }
}

TEST(SparseMatrixTest, moveThenAssign) {
    const SparseMatrixTests tests;
    for (const M& c : tests.cases) {
        SCOPED_TRACE_REGINA(c);

        // Here *junk indicates the initial value of y.  The point of this
        // is to ensure that, when moving x into y, we don't end up with
        // unwanted residue from this junk living within x.
        //
        // We also allow junk to be cases.end() which means that y should be
        // default constructed (hence the awkward structure of this loop).
        auto junk = tests.cases.begin();
        while (true) {
            for (const M& d : tests.cases) {
                SCOPED_TRACE_REGINA(d);
                {
                    M x(c);
                    validate(x, c);
                    M y;
                    if (junk != tests.cases.end()) {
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
                    M x(c);
                    validate(x, c);
                    M y;
                    if (junk != tests.cases.end()) {
                        y = *junk;
                        validate(y, junk->get());
                    } else {
                        validateEmpty(y);
                    }

                    y = std::move(x);
                    x = M(d);
                    validate(x, d);
                    validate(y, c);
                }
            }

            if (junk == tests.cases.end())
                break;
            ++junk;
        }
    }
}

TEST(SparseMatrixTest, comparison) {
    const SparseMatrixTests tests;
    for (const M& c : tests.cases) {
        SCOPED_TRACE_REGINA(c);

        EXPECT_TRUE(c == c);
        EXPECT_TRUE(c == M(c));
        EXPECT_FALSE(c != c);
        EXPECT_FALSE(c != M(c));

        for (const M& d : tests.cases) {
            if (std::addressof(c) == std::addressof(d))
                continue;

            SCOPED_TRACE_REGINA(d);
            EXPECT_FALSE(c == d);
            EXPECT_TRUE(c != d);
        }
    }
}

TEST(SparseMatrixTest, dense) {
    const SparseMatrixTests tests;
    for (const M& c : tests.cases) {
        SCOPED_TRACE_REGINA(c);

        regina::Matrix<Integer> dense = c.dense();

        EXPECT_NO_THROW({ dense.validate(); });
        ASSERT_EQ(dense.rows(), c.rows());
        ASSERT_EQ(dense.columns(), c.columns());
        for (size_t i = 0; i < c.rows(); ++i)
            for (size_t j = 0; j < c.columns(); ++j)
                EXPECT_EQ(dense(i, j), c(i, j));
    }
}

TEST(SparseMatrixTest, output) {
    // Just test a handful of cases, to verify that things look ok.
    // Note that 0x0, 0xk and kx0 matrices are already tested elsewhere.
    const SparseMatrixTests tests;

    EXPECT_EQ(tests.empty.str(), "(empty 0x0 matrix)");
    EXPECT_EQ(tests.noRows.str(), "(empty 0x3 matrix)");
    EXPECT_EQ(tests.noCols.str(), "(empty 3x0 matrix)");
    EXPECT_EQ(tests.zero3.str(), "[[ 0 0 0 ] [ 0 0 0 ] [ 0 0 0 ]]");
    EXPECT_EQ(tests.zero34.str(), "[[ 0 0 0 0 ] [ 0 0 0 0 ] [ 0 0 0 0 ]]");
    EXPECT_EQ(tests.zero43.str(), "[[ 0 0 0 ] [ 0 0 0 ] [ 0 0 0 ] [ 0 0 0 ]]");
    EXPECT_EQ(tests.identity3.str(), "[[ 1 0 0 ] [ 0 1 0 ] [ 0 0 1 ]]");
    EXPECT_EQ(tests.identity34.str(),
        "[[ 1 0 0 0 ] [ 0 1 0 0 ] [ 0 0 1 0 ]]");
    EXPECT_EQ(tests.identity43.str(),
        "[[ 1 0 0 ] [ 0 1 0 ] [ 0 0 1 ] [ 0 0 0 ]]");
    EXPECT_EQ(tests.one.str(), "[[ 1 ]]");
    EXPECT_EQ(tests.minusOne.str(), "[[ -1 ]]");
    EXPECT_EQ(tests.two.str(), "[[ 2 ]]");
    EXPECT_EQ(tests.square2.str(), "[[ 1 2 ] [ -3 4 ]]");
    EXPECT_EQ(tests.square3.str(), "[[ 0 4 -5 ] [ 3 0 -2 ] [ 8 -7 0 ]]");
    EXPECT_EQ(tests.perm4.str(),
        "[[ 0 1 0 0 ] [ 0 0 0 1 ] [ 1 0 0 0 ] [ 0 0 1 0 ]]");

    EXPECT_EQ(tests.empty.detail(), "(empty 0x0 matrix)\n");
    EXPECT_EQ(tests.noRows.detail(), "(empty 0x3 matrix)\n");
    EXPECT_EQ(tests.noCols.detail(), "(empty 3x0 matrix)\n");
    EXPECT_EQ(tests.zero3.detail(), "0 0 0\n0 0 0\n0 0 0\n");
    EXPECT_EQ(tests.zero34.detail(), "0 0 0 0\n0 0 0 0\n0 0 0 0\n");
    EXPECT_EQ(tests.zero43.detail(), "0 0 0\n0 0 0\n0 0 0\n0 0 0\n");
    EXPECT_EQ(tests.identity3.detail(), "1 0 0\n0 1 0\n0 0 1\n");
    EXPECT_EQ(tests.identity34.detail(), "1 0 0 0\n0 1 0 0\n0 0 1 0\n");
    EXPECT_EQ(tests.identity43.detail(), "1 0 0\n0 1 0\n0 0 1\n0 0 0\n");
    EXPECT_EQ(tests.one.detail(), "1\n");
    EXPECT_EQ(tests.minusOne.detail(), "-1\n");
    EXPECT_EQ(tests.two.detail(), "2\n");
    EXPECT_EQ(tests.square2.detail(), "1 2\n-3 4\n");
    EXPECT_EQ(tests.square3.detail(), "0 4 -5\n3 0 -2\n8 -7 0\n");
    EXPECT_EQ(tests.perm4.detail(), "0 1 0 0\n0 0 0 1\n1 0 0 0\n0 0 1 0\n");
}

namespace {
    void verifyIdentityZero(size_t rows, size_t columns) {
        // This tests makeIdentity(), identity(), isIdentity(), and isZero().

        {
            M idSquare = M::identity(rows);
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
            M zero(rows, columns);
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
            M id(rows, columns);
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

            M alt(rows, columns); // leave entries unininitialised
            alt.makeIdentity();
            validate(alt, id);
        }
    }
} // anonymous namespace

TEST(SparseMatrixTest, identityZero) {
    verifyIdentityZero(0, 0);
    verifyIdentityZero(0, 3);
    verifyIdentityZero(3, 0);

    for (size_t i = 1; i <= 5; ++i) {
        // The case i == 3 is square (i == 6 - i).
        verifyIdentityZero(i, 6 - i);
    }
}

namespace {
    void verifyProduct(const M& lhs, const regina::Matrix<Integer>& rhs) {
        // This tests matrix-matrix and matrix-vector products.
        // It is assumed that lhs and rhs have compatible dimensions.

        regina::Matrix<Integer> prod = lhs * rhs;
        EXPECT_NO_THROW(prod.validate());
        EXPECT_EQ(prod, lhs.dense() * rhs);

        {
            auto ans = lhs * regina::Vector<Integer>(lhs.columns(), 0);
            EXPECT_EQ(ans.size(), lhs.rows());
            EXPECT_TRUE(ans.isZero());
        }
        for (size_t c = 0; c < rhs.columns(); ++c) {
            auto ans = lhs * rhs.columnVector(c);
            EXPECT_EQ(ans.size(), lhs.rows());
            EXPECT_EQ(ans, prod.columnVector(c));
        }

        EXPECT_THROW({ lhs * regina::Vector<Integer>(lhs.columns() + 1); },
            regina::InvalidArgument);
    }
} // anonymous namespace

TEST(SparseMatrixTest, product) {
    const SparseMatrixTests tests;
    for (const M& m : tests.cases) {
        for (const M& n : tests.cases) {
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
    void verifyAdjugate(const M& m) {
        ASSERT_EQ(m.rows(), m.columns());
        EXPECT_EQ(m.adjugate(), m.dense().adjugate());
    }
} // anonymous namespace

TEST(SparseMatrixTest, determinantAdjugate) {
    // Work through all of our usual square Matrix cases, and just a couple of
    // our usual non-square cases.
    const SparseMatrixTests tests;

    EXPECT_THROW({ tests.noRows.adjugate(); }, regina::FailedPrecondition);
    EXPECT_THROW({ tests.noCols.adjugate(); }, regina::FailedPrecondition);
    EXPECT_THROW({ tests.identity34.adjugate(); }, regina::FailedPrecondition);
    EXPECT_THROW({ tests.identity43.adjugate(); }, regina::FailedPrecondition);

    verifyAdjugate(tests.empty);
    verifyAdjugate(tests.zero3);
    verifyAdjugate(tests.identity3);
    verifyAdjugate(tests.one);
    verifyAdjugate(tests.minusOne);
    verifyAdjugate(tests.two);
    verifyAdjugate(tests.square2);
    verifyAdjugate(tests.square3);
    verifyAdjugate(tests.perm4);
}

