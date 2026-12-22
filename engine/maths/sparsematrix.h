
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

/*! \file maths/sparsematrix.h
 *  \brief Provides optimised representations of sparse matrices.
 */

#ifndef __REGINA_SPARSEMATRIX_H
#ifndef __DOXYGEN
#define __REGINA_SPARSEMATRIX_H
#endif

#include <algorithm>
#include "maths/matrix.h"

ENSURE_ESSENTIAL_REGINA_HEADERS

namespace regina {

/**
 * Represents a sparse matrix of elements of type \a T, with at most
 * \a density non-zero entries in each row.
 *
 * At present, this class is designed for _very_ sparse matrices, i.e., where
 * \a density takes a single-digit value.  In particular, it does not use
 * binary searches for setting or retrieving entries (which means such
 * operations are linear in \a density).  This may change in future versions
 * of Regina if/when larger densities are required.
 *
 * If you do have a genuinely sparse matrix, the advantage of this class is
 * that it offers both time and space improvements over the dense matrix class
 * `Matrix<T>`.  The disadvantage of this class is that it only offers limited
 * functionality compared to the more general `Matrix<T>`.
 *
 * Empty matrices (where one or both of the matrix dimensions are zero)
 * are explicitly supported.
 *
 * This class implements C++ move semantics and adheres to the C++ Swappable
 * requirement.  It is designed to avoid deep copies wherever possible,
 * even when passing or returning objects by value.  If a matrix is moved from
 * (via move construction or move assignment), it can later be reused by
 * assigning it a new value.
 *
 * \nopython
 *
 * \ingroup maths
 */
template <Ring T, int density>
requires Writeable<T> && (density > 0)
class SparseMatrix : public Output<SparseMatrix<T, density>> {
    public:
        /**
         * The type of element that is stored in this matrix.
         */
        using value_type = T;

    private:
        /**
         * A non-zero entry in a fixed column of some unknown row of the matrix.
         */
        struct RowEntry {
            size_t col; /**< The column of the matrix holding this entry. */
            T entry; /**< The entry itself. */

            /**
             * Determines whether this and the given entry refer to identical
             * values in identical columns.
             */
            bool operator == (const RowEntry&) const = default;
        };

        /**
         * An entire sparse row of the matrix.
         */
        struct Row {
            /**
             * The number of non-zero entries in this row.
             * This must be in the range `0..density` inclusive.
             */
            int size { 0 };

            /**
             * All non-zero entries in this row.  These are kept in sorted
             * order by column index.  All entries beyond the first \a size
             * are ignored and may take any value.
             */
            std::array<RowEntry, density> entries;

            /**
             * Creates a row filled with zeroes.
             */
            Row() {}

            /**
             * Creates a new deep copy of the given row.
             */
            Row(const Row& rhs) : size(rhs.size) {
                std::copy(rhs.entries.begin(), rhs.entries.begin() + rhs.size,
                    entries.begin());
            }

            /**
             * Moves the contents of the given row into this new row.
             */
            Row(Row&& rhs) : size(rhs.size) {
                std::move(rhs.entries.begin(), rhs.entries.begin() + rhs.size,
                    entries.begin());
            }

            /**
             * Sets this to be a deep copy of the given row.
             */
            Row& operator = (const Row& rhs) {
                if (std::addressof(rhs) == this)
                    return *this;

                size = rhs.size;
                std::copy(rhs.entries.begin(), rhs.entries.begin() + rhs.size,
                    entries.begin());
                return *this;
            }

            /**
             * Moves the contents of the given row into this row.
             */
            Row& operator = (Row&& rhs) {
                size = rhs.size;
                std::move(rhs.entries.begin(), rhs.entries.begin() + rhs.size,
                    entries.begin());
                return *this;
            }

            /**
             * Tests whether this and the given row hold identical entries in
             * the same columns.
             */
            bool operator == (const Row& rhs) const {
                return size == rhs.size &&
                    std::equal(entries.begin(), entries.begin() + size,
                        rhs.entries.begin());
            }
        };

        size_t rows_;
            /**< The number of rows in this matrix. */
        size_t cols_;
            /**< The number of columns in this matrix. */
        Row* data_;
            /**< The individual rows of this matrix.
                 For an empty matrix (where \a rows_ and/or \a cols_ is 0),
                 this _may_ be `null` (but this is not required).
                 For a matrix that has been moved out of and is in an invalid
                 (but re-assignable) state, this may also be `null` regardless
                 of the matrix dimensions; however, we still insist that if
                 \a data_ is non-null then the array it points to has capacity
                 at least \a rows_. */

    public:
        /**
         * Creates a new empty matrix.  The size of this matrix will be `0×0`.
         */
        SparseMatrix() : rows_(0), cols_(0), data_(nullptr) {
        }
        /**
         * Creates a new square matrix of the given size.  Both the number of
         * rows and the number of columns will be set to \a size.
         *
         * All entries will be initialised to zero.
         *
         * \param size the number of rows and columns in the new matrix.
         */
        SparseMatrix(size_t size) : rows_(size), cols_(size),
                data_(size ? new Row[size] : nullptr) {
        }
        /**
         * Creates a new matrix of the given size.
         *
         * All entries will be initialised to zero.
         *
         * \param rows the number of rows in the new matrix.
         * \param cols the number of columns in the new matrix.
         */
        SparseMatrix(size_t rows, size_t cols) : rows_(rows), cols_(cols),
                data_(rows && cols ? new Row[rows] : nullptr) {
        }
        /**
         * Creates a new matrix that is a clone of the given matrix.
         *
         * This constructor induces a deep copy of \a src.
         *
         * \param src the matrix to clone.
         */
        SparseMatrix(const SparseMatrix& src) :
                rows_(src.rows_), cols_(src.cols_) {
            if (src.rows_ && src.cols_) {
                data_ = new Row[src.rows_];
                std::copy(src.data_, src.data_ + src.rows_, data_);
            } else {
                data_ = nullptr;
            }
        }
        /**
         * Moves the given matrix into this new matrix.
         * This is a fast (constant time) operation.
         *
         * \param src the matrix to move.
         */
        SparseMatrix(SparseMatrix&& src) noexcept :
                rows_(src.rows_), cols_(src.cols_), data_(src.data_) {
            // If this leaves src in an invalid state, it will be with positive
            // size but null data (which makes it safe for re-assignment).
            src.data_ = nullptr;
        }
        /**
         * Destroys this matrix.
         */
        ~SparseMatrix() {
            delete[] data_;
        }

        /**
         * Copies the given matrix into this matrix.
         *
         * It does not matter if this and the given matrix have different
         * sizes; if they do then this matrix will be resized as a result.
         *
         * This operator induces a deep copy of \a src.
         *
         * \param src the matrix to copy.
         * \return a reference to this matrix.
         */
        SparseMatrix& operator = (const SparseMatrix& src) {
            // std::copy() exhibits undefined behaviour with self-assignment.
            if (std::addressof(src) == this)
                return *this;

            if (src.rows_ && src.cols_) {
                // We could keep data_ if rows_ is larger than we need.
                // For now don't worry; we assume matrices won't change size
                // very often.
                if (rows_ != src.rows_ || ! data_) {
                    delete[] data_;
                    data_ = new Row[src.rows_];
                }
                std::copy(src.data_, src.data_ + src.rows_, data_);
            } else {
                delete[] data_;
                data_ = nullptr;
            }
            rows_ = src.rows_;
            cols_ = src.cols_;
            return *this;
        }
        /**
         * Moves the given matrix into this matrix.
         * This is a fast (constant time) operation.
         *
         * It does not matter if this and the given matrix have different
         * sizes; if they do then this matrix will be resized as a result.
         *
         * \param src the matrix to move.
         * \return a reference to this matrix.
         */
        SparseMatrix& operator = (SparseMatrix&& src) noexcept {
            // If this leaves src in an invalid state, it will be with positive
            // size but null data (which makes is safe for re-assignment).
            // To ensure this, we must delete any previous data now (as
            // opposed to handing it over to src for deletion later).
            delete[] data_;
            rows_ = src.rows_;
            cols_ = src.cols_;
            data_ = src.data_;
            src.data_ = nullptr;
            return *this;
        }

        /**
         * Swaps the contents of this and the given matrix.
         *
         * \param other the matrix whose contents are to be swapped with this.
         */
        void swap(SparseMatrix& other) noexcept {
            std::swap(rows_, other.rows_);
            std::swap(cols_, other.cols_);
            std::swap(data_, other.data_);
        }

        /**
         * Returns the number of rows in this matrix.
         *
         * \return the number of rows.
         */
        size_t rows() const {
            return rows_;
        }
        /**
         * Returns the number of columns in this matrix.
         *
         * \return the number of columns.
         */
        size_t columns() const {
            return cols_;
        }

        /**
         * Returns a read-only reference to the entry at the given
         * row and column.  Rows and columns are numbered beginning at zero.
         *
         * Unlike the more general `Matrix<T>`, if you wish to _change_ an
         * element of a sparse matrix, you must use the separate routine set().
         *
         * \warning Changing the matrix may invalid any pre-existing references
         * to matrix elements (since changing the matrix may require moving
         * elements around in memory).  It is for this same reason that this
         * operator is read-only (unlike `Matrix<T>`, where this operator has
         * a read-write variant).
         *
         * \param row the row of the desired entry; this must be between
         * 0 and `rows()-1` inclusive.
         * \param column the column of the desired entry; this must be
         * between 0 and `columns()-1` inclusive.
         * \return a reference to the entry in the given row and column.
         */
        const T& operator () (size_t row, size_t column) const {
            auto& r = data_[row];
            for (int i = 0; i < r.size; ++i) {
                if (r.entries[i].col == column)
                    return r.entries[i].entry;
                else if (r.entries[i].col > column)
                    return RingTraits<T>::zero;
            }
            return RingTraits<T>::zero;
        }
        /**
         * Sets the entry at the given row and column.
         *
         * \warning This operation may invalid pre-existing references to
         * matrix elements (since it may require moving elements around in
         * memory).
         *
         * \exception InvalidArgument This operation would result in more
         * than \a density non-zero entries in the given row.
         *
         * \param row the row of the entry to set; this must be between
         * 0 and `rows()-1` inclusive.
         * \param column the column of the entry to set; this must be
         * between 0 and `columns()-1` inclusive.
         * \param value the new entry to place in the given row and column.
         */
        void set(size_t row, size_t column, T value) {
            auto& r = data_[row];
            int i;
            for (i = 0; i < r.size; ++i) {
                if (r.entries[i].col == column) {
                    if (value == RingTraits<T>::zero) {
                        std::move(r.entries.begin() + i + 1,
                            r.entries.begin() + r.size,
                            r.entries.begin() + i);
                        --r.size;
                    } else {
                        r.entries[i].entry = std::move(value);
                    }
                    return;
                } else if (r.entries[i].col > column) {
                    if (value != RingTraits<T>::zero) {
                        if (r.size == density)
                            throw InvalidArgument("SparseMatrix set operation "
                                "would result in too many non-zero entries "
                                "in the given row");
                        std::move_backward(r.entries.begin() + i,
                            r.entries.begin() + r.size,
                            r.entries.begin() + r.size + 1);
                        r.entries[i].col = column;
                        r.entries[i].entry = std::move(value);
                        ++r.size;
                    }
                    return;
                }
            }
            if (value != RingTraits<T>::zero) {
                if (i == density)
                    throw InvalidArgument("SparseMatrix set operation would "
                        "result in too many non-zero entries in the given row");
                auto& e = r.entries[r.size++];
                e.col = column;
                e.entry = std::move(value);
            }
        }

        /**
         * Determines whether this and the given matrix are identical.
         *
         * Two matrices are identical if and only if (i) their dimensions
         * are the same, and (ii) the corresponding elements of each
         * matrix are equal.
         *
         * Note that this routine can happily deal with two matrices of
         * different dimensions (in which case it will always return
         * \c false).
         *
         * This routine returns \c true if and only if the inequality operator
         * (!=) returns \c false.
         *
         * \param other the matrix to compare with this.
         * \return \c true if the matrices are equal as described above,
         * or \c false otherwise.
         */
        bool operator == (const SparseMatrix& other) const {
            // Note: we could have rows_ > 0 but data_ == null (if cols_ == 0).
            return rows_ == other.rows_ && cols_ == other.cols_ &&
                (cols_ == 0 || std::equal(data_, data_ + rows_, other.data_));
        }

        /**
         * Returns this matrix using a dense matrix representation.
         *
         * \return a copy of this matrix.
         */
        Matrix<T> dense() const {
            Matrix<T> ans(rows_, cols_);
            if constexpr (! RingTraits<T>::zeroInitialised)
                ans.fill(RingTraits<T>::zero);

            // Note: we could have rows_ > 0 but data_ == null (if cols_ == 0).
            if (rows_ && cols_) {
                Row* row = data_;
                for (size_t r = 0; r < rows_; ++r, ++row)
                    for (int i = 0; i < row->size; ++i)
                        ans(r, row->entries[i].col) = row->entries[i].entry;
            }
            return ans;
        }

        /**
         * Writes a short text representation of this object to the
         * given output stream.
         *
         * \param out the output stream to which to write.
         */
        void writeTextShort(std::ostream& out) const {
            if (rows_ && cols_) {
                out << '[';
                const Row* row = data_;
                for (size_t r = 0; r < rows_; ++r, ++row) {
                    if (r > 0)
                        out << ' ';
                    out << '[';
                    int idx = 0;
                    for (size_t c = 0; c < cols_; ++c) {
                        out << ' ';
                        if (idx < row->size && c == row->entries[idx].col)
                            out << row->entries[idx++].entry;
                        else
                            out << '0';
                    }
                    out << " ]";
                }
                out << ']';
            } else
                out << "(empty " << rows_ << 'x' << cols_ << " matrix)";
        }
        /**
         * Writes a detailed text representation of this object to the
         * given output stream.
         *
         * \param out the output stream to which to write.
         */
        void writeTextLong(std::ostream& out) const {
            if (rows_ && cols_) {
                const Row* row = data_;
                for (size_t r = 0; r < rows_; ++r, ++row) {
                    int idx = 0;
                    for (size_t c = 0; c < cols_; ++c) {
                        if (c > 0)
                            out << ' ';
                        if (idx < row->size && c == row->entries[idx].col)
                            out << row->entries[idx++].entry;
                        else
                            out << '0';
                    }
                    out << '\n';
                }
            } else
                out << "(empty " << rows_ << 'x' << cols_ << " matrix)\n";
        }

        /**
         * Returns an identity matrix of the given size.
         * The matrix returned will have \a size rows and \a size columns.
         *
         * \param size the number of rows and columns of the matrix to build.
         * \return an identity matrix of the given size.
         */
        static SparseMatrix identity(size_t size) {
            SparseMatrix ans(size);
            Row* row = ans.data_;
            for (size_t i = 0; i < size; ++i, ++row) {
                row->size = 1;
                row->entries.front().col = i;
                row->entries.front().entry = RingTraits<T>::one;
            }
            return ans;
        }

        /**
         * Turns this matrix into an identity matrix.
         * This matrix need not be square; after this routine it will have
         * `entry(r,c)` equal to 1 if `r == c` and 0 otherwise.
         */
        void makeIdentity() {
            // Note: we could have rows_ > 0 but data_ == null (if cols_ == 0).
            if (rows_ && cols_) {
                Row* row = data_;
                size_t i = 0;
                for (i = 0; i < rows_ && i < cols_; ++i, ++row) {
                    row->size = 1;
                    row->entries.front().col = i;
                    row->entries.front().entry = RingTraits<T>::one;
                }
                for ( ; i < rows_; ++i, ++row)
                    row->size = 0;
            }
        }

        /**
         * Determines whether this matrix is a square identity matrix.
         *
         * If this matrix is square, isIdentity() will return \c true if
         * and only if the matrix has ones in the main diagonal and zeroes
         * everywhere else.
         *
         * If this matrix is not square, isIdentity() will always return
         * \c false (even if makeIdentity() was called earlier).
         *
         * \return \c true if and only if this is a square identity matrix.
         */
        bool isIdentity() const {
            if (rows_ != cols_)
                return false;

            // Either the matrix is 0x0 or both dimensions are positive.
            const Row* row = data_;
            for (size_t i = 0; i < rows_; ++i, ++row) {
                if (row->size != 1 || row->entries.front().col != i ||
                        row->entries.front().entry != RingTraits<T>::one)
                    return false;
            }
            return true;
        }

        /**
         * Determines whether this is the zero matrix.
         *
         * \return \c true if and only if all entries in the matrix are zero.
         */
        bool isZero() const {
            // Note: we could have rows_ > 0 but data_ == null (if cols_ == 0).
            if (rows_ && cols_) {
                const Row* row = data_;
                for (size_t i = 0; i < rows_; ++i)
                    if ((row++)->size != 0)
                        return false;
            }
            return true;
        }

        /**
         * Multiplies this by the given dense matrix, and returns the result.
         * This matrix is not changed.
         *
         * \pre The number of columns in this matrix equals the number
         * of rows in the given matrix.
         *
         * \exception InvalidArgument The matrix dimensions are incompatible;
         * that is, `columns() ≠ rhs.rows()`.
         *
         * \param rhs the other matrix to multiply this matrix by.
         * \return the product matrix `this * rhs`.
         */
        Matrix<T> operator * (const Matrix<T>& rhs) const {
            if (cols_ != rhs.rows_)
                throw InvalidArgument("Incompatible matrix dimensions");

            Matrix<T> ans(rows_, rhs.cols_);

            if (cols_ == 0) {
                // We could have data_ == null, so do not try to access
                // individual rows.
                if constexpr (! RingTraits<T>::zeroInitialised)
                    ans.fill(RingTraits<T>::zero);
            } else {
                const Row* lhsRow = data_;
                T* dest = ans.data_;
                for (size_t r = 0; r < rows_; ++r, ++lhsRow) {
                    for (size_t c = 0; c < rhs.cols_; ++c) {
                        if constexpr (! RingTraits<T>::zeroInitialised)
                            *dest = RingTraits<T>::zero;
                        for (int i = 0; i < lhsRow->size; ++i) {
                            if constexpr (HasAddProduct<T>) {
                                dest->addProduct(lhsRow->entries[i].entry,
                                    rhs(lhsRow->entries[i].col, c));
                            } else {
                                const T& val = rhs(lhsRow->entries[i].col, c);
                                if (val != RingTraits<T>::zero)
                                    *dest += (lhsRow->entries[i].entry * val);
                            }
                        }
                        ++dest;
                    }
                }
            }
            return ans;
        }

        /**
         * Multiplies this matrix by the given column vector, and returns the
         * result.
         *
         * \pre The length of the vector \a v is precisely the number of
         * columns in this matrix.
         *
         * \exception InvalidArgument The matrix and vector dimensions are
         * incompatible; that is, `v.size() ≠ columns()`.
         *
         * \param v the vector to multiply this matrix by.
         * \return the product `this * v`, which will be a column vector with
         * length `rows()`.
         */
        Vector<T> operator * (const Vector<T>& v) const {
            if (cols_ != v.size())
                throw InvalidArgument("Incompatible matrix/vector dimensions");

            Vector<T> ans(rows_);

            if (cols_ == 0) {
                // We could have data_ == null, so do not try to access
                // individual rows.
                if constexpr (! RingTraits<T>::zeroInitialised)
                    std::fill(ans.begin(), ans.end(), RingTraits<T>::zero);
            } else {
                const Row* lhsRow = data_;
                for (auto& dest : ans) {
                    if constexpr (! RingTraits<T>::zeroInitialised)
                        dest = RingTraits<T>::zero;
                    for (int i = 0; i < lhsRow->size; ++i) {
                        if constexpr (HasAddProduct<T>) {
                            dest.addProduct(lhsRow->entries[i].entry,
                                v[lhsRow->entries[i].col]);
                        } else {
                            const T& val = v[lhsRow->entries[i].col];
                            if (val != RingTraits<T>::zero)
                                dest += (lhsRow->entries[i].entry * val);
                        }
                    }
                    ++lhsRow;
                }
            }

            return ans;
        }

        /**
         * Computes both the adjugate matrix and the determinant of this
         * matrix.  The adjugate `adj` and the determinant `det` of a square
         * matrix `M` satisfy the relation `M * adj = adj * M = det * I`,
         * where `I` is the identity matrix of the same size.
         *
         * For an empty matrix (of size `0×0`), the adjugate will likewise be
         * empty, and the determinant will be 1.
         *
         * \pre This is a square matrix.
         *
         * \exception FailedPrecondition This matrix is not square.
         *
         * \return a pair containing the adjugate matrix and the determinant.
         */
        std::pair<Matrix<T>, T> adjugate() const requires IntegralDomain<T> {
            if (rows_ != cols_)
                throw FailedPrecondition("The adjugate can only be "
                    "computed for a square matrix");
            if (rows_ == 0)
                return { 0 /* empty matrix */, RingTraits<T>::one };
            if (rows_ == 1) {
                if (data_->size == 0) {
                    // This is the 1x1 zero matrix.
                    return { Matrix<T>::identity(1), RingTraits<T>::zero };
                } else {
                    // This is a 1x1 non-zero matrix.
                    return { Matrix<T>::identity(1), data_->entries[0].entry };
                }
            }

            // We follow the implementation of the Faddeev-Leverrier algorithm
            // used in the (dense) Matrix class; the main advantage here is
            // that we get to use sparse matrix multiplication.
            Matrix<T> b;
            for (size_t k = 1; k < rows_; ++k) {
                if (k == 1)
                    b = dense();
                else
                    b = (*this) * b;

                auto c = b.trace() / k;
                // The following loop implements B -= c * I.
                auto pos = b.data_;
                for (size_t i = 0; i < rows_; ++i, pos += (rows_ + 1))
                    *pos -= c;
            }

            auto c = trace((*this), b) / rows_;
            if (rows_ % 2 == 0) {
                b.negate();
                if constexpr (Negatable<T>)
                    c.negate();
                else
                    c = -c;
            }
            return { std::move(b), std::move(c) };
        }

        /**
         * A diagnostic routine that ensures that the internal representation
         * of this matrix is valid.
         *
         * If Regina is working correctly, this routine should do nothing.
         * If the internal representation of this matrix is _not_ valid,
         * this routine will throw an exception.
         *
         * This routine is provided for use within Regina's various test suites.
         * End users should not need to call it at all.
         *
         * \exception ImpossibleScenario The internal state of this matrix is
         * invalid.
         */
        void validate() const {
            if (rows_ == 0 || cols_ == 0)
                return;

            if (! data_)
                throw ImpossibleScenario("Sparse matrix has positive "
                    "dimensions but a null row array");

            // We have non-zero size and non-null data.
            const Row* row = data_;
            for (size_t i = 0; i < rows_; ++i, ++row) {
                if (row->size > density)
                    throw ImpossibleScenario("Sparse matrix row has "
                        "too many entries");
                for (int idx = 0; idx < row->size; ++idx) {
                    if (idx > 0 && row->entries[idx - 1].col >=
                            row->entries[idx].col)
                        throw ImpossibleScenario("Sparse matrix row "
                            "does not use distinct increasing columns");
                    if (row->entries[idx].entry == RingTraits<T>::zero)
                        throw ImpossibleScenario("Sparse matrix explicitly "
                            "holds a zero entry");
                }
                if (row->size > 0 &&
                        row->entries[row->size - 1].col >= cols_)
                    throw ImpossibleScenario("Sparse matrix entry "
                        "has invalid column");
            }
        }

    private:
        /**
         * Returns the trace of the matrix product `lhs * rhs`.
         *
         * This routine is faster than computing `(lhs * rhs).trace()`, since
         * it only needs to evaluate the product along the main diagonal.
         *
         * \pre The dimensions of \a lhs are the same as the dimensions of the
         * transpose of \a rhs.  In other words, `lhs * rhs` is well-defined
         * and is a square matrix.
         *
         * \return the trace of `lhs * rhs`.
         */
        static T trace(const SparseMatrix& lhs, const Matrix<T>& rhs) {
            T ans;
            if constexpr (! RingTraits<T>::zeroInitialised)
                ans = RingTraits<T>::zero;

            // Note: lhs could have rows_ > 0 but data_ == null (if cols_ == 0).
            if (lhs.cols_) {
                const Row* lhsRow = lhs.data_;
                for (size_t k = 0; k < lhs.rows_; ++k, ++lhsRow) {
                    for (int i = 0; i < lhsRow->size; ++i) {
                        if constexpr (HasAddProduct<T>) {
                            ans.addProduct(lhsRow->entries[i].entry,
                                rhs(lhsRow->entries[i].col, k));
                        } else {
                            const T& val = rhs(lhsRow->entries[i].col, k);
                            if (val != RingTraits<T>::zero)
                                ans += (lhsRow->entries[i].entry * val);
                        }
                    }
                }
            }
            return ans;
        }
};

/**
 * Swaps the contents of the given matrices.
 *
 * This global routine simply calls `SparseMatrix<T, density>::swap()`; it is
 * provided so that `SparseMatrix<T, density>` meets the C++ Swappable
 * requirements.
 *
 * \param a the first matrix whose contents should be swapped.
 * \param b the second matrix whose contents should be swapped.
 *
 * \ingroup maths
 */
template <Ring T, int density>
inline void swap(SparseMatrix<T, density>& a, SparseMatrix<T, density>& b)
        noexcept {
    a.swap(b);
}

} // namespace regina

#endif
