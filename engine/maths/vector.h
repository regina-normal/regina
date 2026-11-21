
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

/*! \file maths/vector.h
 *  \brief Provides a fast and generic vector class.
 */

#ifndef __REGINA_VECTOR_H
#ifndef __DOXYGEN
#define __REGINA_VECTOR_H
#endif

#include <algorithm>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include "regina-core.h"
#include "concepts/core.h"
#include "concepts/io.h"
#include "concepts/iterator.h"
#include "core/output.h"
#include "maths/integer.h"
#include "utilities/intutils.h"
#include "utilities/tightencoding.h"

ENSURE_ESSENTIAL_REGINA_HEADERS

namespace regina {

class Rational;

/**
 * An optimised vector class of elements from a given ring T.
 * Various mathematical vector operations are available.
 *
 * This class is intended for serious computation, and as a result it has a
 * streamlined implementation with no virtual methods.  It can be subclassed,
 * but since there are no virtual methods, type information must generally
 * be known at compile time.  Nevertheless, in many respects, different
 * subclasses of Vector<T> can happily interact with one another.
 *
 * This class is written with bulky types in mind (such as arbitrary precision
 * integers), and so creations and operations are kept to a minimum.
 *
 * As of Regina 7.0, this class explicitly supports zero-length vectors.
 *
 * This class implements C++ move semantics and adheres to the C++ Swappable
 * requirement.  It is designed to avoid deep copies wherever possible,
 * even when passing or returning objects by value.
 *
 * \warning As of Regina 4.90, this class merges the old functionality of
 * NFastVector and the NVector hierarchy from Regina 4.6.  As a side-effect,
 * the hierarchy has been compressed into just one class (NVectorUnit,
 * NVectorMatrix and NVectorDense are gone), elements are always stored as
 * dense vectors, and functions are no longer virtual (since the storage
 * model is now fixed).  The virtual clone() method is gone completely
 * (since there are no longer virtual functions you should use the copy
 * constructor instead), and the old makeLinComb() method is also gone
 * (just use operator *= and addCopies()).
 *
 * \python Only the specific types `Vector<Integer>` and
 * `Vector<LargeInteger>` are available, under the names `VectorInt` and
 * `VectorLarge` respectively.
 *
 * \ingroup maths
 */
template <Ring T>
requires Writeable<T> && IntegerCompatible<T>
class Vector : public ShortOutput<Vector<T>>, public TightEncodable<Vector<T>> {
    public:
        /**
         * The type of element that is stored in this vector.
         */
        using value_type = T;

        /**
         * The type used for indexing into this vector.
         */
        using size_type = size_t;

        /**
         * A reference to an element of this vector.
         */
        using reference = T&;

        /**
         * A const reference to an element of this vector.
         */
        using const_reference = const T&;

        /**
         * The non-const iterator type for this vector.
         */
        using iterator = T*;

        /**
         * The const iterator type for this vector.
         */
        using const_iterator = const T*;

    protected:
        T* elts_;
            /**< The internal array containing all vector elements. */
        T* end_;
            /**< A pointer just beyond the end of the internal array.
                 The size of the vector can be computed as (end_ - elts_). */

    public:
        /**
         * Creates a new vector.
         *
         * All entries will be initialised using their default constructors.
         * In particular, this means that for Regina's own integer classes
         * (Integer, LargeInteger and NativeInteger), all entries will be
         * initialised to zero.
         *
         * \warning If \a T is a native C++ integer type (such as \c int
         * or \c long), then the elements will not be initialised
         * to any particular value.
         *
         * \param size the number of elements in the new vector.
         */
        inline Vector(size_t size) : elts_(new T[size]), end_(elts_ + size) {
        }
        /**
         * Creates a new vector and initialises every element to the
         * given value.
         *
         * \param size the number of elements in the new vector.
         * \param initValue the value to assign to every element of the
         * vector.
         */
        inline Vector(size_t size, const T& initValue) :
                elts_(new T[size]), end_(elts_ + size) {
            std::fill(elts_, end_, initValue);
        }
        /**
         * Creates a new vector containing a deep copy of the given sequence
         * of elements.
         *
         * The iterator type must be random access because this allows the
         * implementation to compute the sequence length in constant time.
         *
         * \python Instead of a pair of iterators, this routine takes
         * a Python list of coefficients.
         *
         * \param begin the beginning of the sequence of elements.
         * \param end a past-the-end iterator indicating the end of the
         * sequence of elements.
         */
        template <RandomAccessIteratorFor<T> Iterator>
        inline Vector(Iterator begin, Iterator end) :
                elts_(new T[end - begin]), end_(elts_ + (end - begin)) {
            std::copy(begin, end, elts_);
        }
        /**
         * Creates a new vector containing the given hard-coded elements.
         * This constructor can be used (for example) to create
         * hard-coded examples directly in C++ code.
         *
         * \nopython Instead, use the Python constructor that takes a list
         * of coefficients (which need not be constant).
         *
         * \param data the elements of the vector.
         */
        inline Vector(std::initializer_list<T> data) :
                elts_(new T[data.size()]), end_(elts_ + data.size()) {
            std::copy(data.begin(), data.end(), elts_);
        }
        /**
         * Creates a new vector that is a clone of the given vector.
         *
         * \param src the vector to clone.
         */
        inline Vector(const Vector& src) :
                elts_(new T[src.end_ - src.elts_]),
                end_(elts_ + (src.end_ - src.elts_)) {
            std::copy(src.elts_, src.end_, elts_);
        }
        /**
         * Creates a new clone of the given vector, which may hold objects of
         * a different type.
         *
         * This constructor is marked as explicit in the hope of avoiding
         * accidental (and unintentional) mixing of vector classes.
         *
         * \python Using this constructor, Python allows you to construct a
         * `VectorInt` from a `VectorLarge` or vice versa.
         *
         * \param src the vector to clone.
         */
        template <AssignableTo<T&> U>
        inline explicit Vector(const Vector<U>& src) :
                elts_(new T[src.size()]), end_(elts_ + src.size()) {
            std::copy(src.begin(), src.end(), elts_);
        }
        /**
         * Moves the given vector into this new vector.
         * This is a fast (constant time) operation.
         *
         * The vector that is passed (\a src) will no longer be usable.
         *
         * \param src the vector to move.
         */
        inline Vector(Vector&& src) noexcept :
                elts_(src.elts_), end_(src.end_) {
            src.elts_ = nullptr;
        }
        /**
         * Destroys this vector.
         */
        inline ~Vector() {
            delete[] elts_;
        }
        /**
         * Returns the number of elements in the vector.
         *
         * \python This is also used to implement the Python special
         * method __len__().
         *
         * \return the vector size.
         */
        inline size_t size() const {
            return end_ - elts_;
        }
        /**
         * Returns the element at the given index in the vector.
         * A constant reference to the element is returned; the element
         * may not be altered.
         *
         * \pre \c index is between 0 and size()-1 inclusive.
         *
         * \param index the vector index to examine.
         * \return the vector element at the given index.
         */
        inline const T& operator[](size_t index) const {
            return elts_[index];
        }
        /**
         * Gives write access to the element at the given index in the vector.
         *
         * \pre \c index is between 0 and size()-1 inclusive.
         *
         * \param index the vector index to access.
         * \return a reference to the vector element at the given index.
         */
        inline T& operator[](size_t index) {
            return elts_[index];
        }
        /**
         * Returns the first element of this vector.
         * A constant reference to the element is returned; the element may
         * not be altered.
         *
         * \pre This vector is non-empty.
         *
         * \return the first element.
         */
        inline const T& front() const {
            return *elts_;
        }
        /**
         * Gives write access to the first element of this vector.
         *
         * \pre This vector is non-empty.
         *
         * \nopython In Python, front() and back() are read-only.  To set the
         * first or last element, use the syntax `vector[index] = value`.
         *
         * \return a reference to the first element.
         */
        inline T& front() {
            return *elts_;
        }
        /**
         * Returns the last element of this vector.
         * A constant reference to the element is returned; the element may
         * not be altered.
         *
         * \pre This vector is non-empty.
         *
         * \return the last element.
         */
        inline const T& back() const {
            return *(end_ - 1);
        }
        /**
         * Gives write access to the last element of this vector.
         *
         * \pre This vector is non-empty.
         *
         * \nopython In Python, front() and back() are read-only.  To set the
         * first or last element, use the syntax `vector[index] = value`.
         *
         * \return a reference to the last element.
         */
        inline T& back() {
            return *(end_ - 1);
        }
        /**
         * Returns a C++ non-const iterator pointing to the first element of
         * this vector.
         *
         * The iterator range from begin() to end() runs through all the
         * elements of this vector in order from first to last.
         *
         * This is safe to use even if this vector has zero length (in
         * which case begin() and end() will be equal).
         *
         * \nopython For Python users, Vector implements the Python iterable
         * interface.  You can iterate over the elements of this vector in the
         * same way that you would iterate over any native Python container.
         *
         * \return an iterator pointing to the first element of this vector.
         */
        inline iterator begin() {
            return elts_;
        }
        /**
         * Returns a C++ const iterator pointing to the first element of
         * this vector.
         *
         * The iterator range from begin() to end() runs through all the
         * elements of this vector in order from first to last.
         *
         * This is safe to use even if this vector has zero length (in
         * which case begin() and end() will be equal).
         *
         * \nopython For Python users, Vector implements the Python iterable
         * interface.  You can iterate over the elements of this vector in the
         * same way that you would iterate over any native Python container.
         *
         * \return an iterator pointing to the first element of this vector.
         */
        inline const_iterator begin() const {
            return elts_;
        }
        /**
         * Returns a C++ non-const iterator pointing beyond the last element of
         * this vector.
         *
         * The iterator range from begin() to end() runs through all the
         * elements of this vector in order from first to last.
         *
         * This is safe to use even if this vector has zero length (in
         * which case begin() and end() will be equal).
         *
         * \nopython For Python users, Vector implements the Python iterable
         * interface.  You can iterate over the elements of this vector in the
         * same way that you would iterate over any native Python container.
         *
         * \return an iterator beyond the last element of this vector.
         */
        inline iterator end() {
            return end_;
        }
        /**
         * Returns a C++ const iterator pointing beyond the last element of
         * this vector.
         *
         * The iterator range from begin() to end() runs through all the
         * elements of this vector in order from first to last.
         *
         * This is safe to use even if this vector has zero length (in
         * which case begin() and end() will be equal).
         *
         * \nopython For Python users, Vector implements the Python iterable
         * interface.  You can iterate over the elements of this vector in the
         * same way that you would iterate over any native Python container.
         *
         * \return an iterator beyond the last element of this vector.
         */
        inline const_iterator end() const {
            return end_;
        }
#ifdef __APIDOCS
        /**
         * Returns a Python iterator over the elements of this vector.
         *
         * \nocpp For C++ users, Vector provides the usual begin() and end()
         * functions instead.  In particular, you can iterate over the elements
         * of this list in the usual way using a range-based `for` loop.
         *
         * \return an iterator over the elements of this vector.
         */
        auto __iter__() const;
#endif

        /**
         * Determines if this vector is equal to the given vector.
         *
         * It is safe to call this operator if this and the given vector have
         * different sizes (in which case the return value will be \c false).
         *
         * \param compare the vector with which this will be compared.
         * \return \c true if and only if the this and the given vector
         * are equal.
         */
        inline bool operator == (const Vector& compare) const {
            return std::equal(elts_, end_, compare.elts_, compare.end_);
        }
        /**
         * Sets this vector equal to the given vector.
         *
         * It does not matter if this and the given vector have different
         * sizes; if they do then this vector will be resized as a result.
         *
         * \param src the vector whose value shall be assigned to this
         * vector.
         * \return a reference to this vector.
         */
        inline Vector& operator = (const Vector& src) {
            // std::copy() exhibits undefined behaviour with self-assignment.
            if (std::addressof(src) == this)
                return *this;

            if (end_ - elts_ != src.end_ - src.elts_) {
                // Resize.  We currently do this always, for space
                // efficiency; possibly we could look into only doing
                // this if src is larger (for time efficiency).
                delete[] elts_;
                elts_ = new T[src.end_ - src.elts_];
                end_ = elts_ + (src.end_ - src.elts_);
            }
            std::copy(src.elts_, src.end_, elts_);
            return *this;
        }
        /**
         * Moves the given vector into this vector.
         * This is a fast (constant time) operation.
         *
         * It does not matter if this and the given vector have different
         * sizes; if they do then this vector will be resized as a result.
         *
         * The vector that is passed (\a src) will no longer be usable.
         *
         * \param src the vector to move.
         * \return a reference to this vector.
         */
        inline Vector& operator = (Vector&& src) noexcept {
            std::swap(elts_, src.elts_);
            end_ = src.end_;
            // Let src dispose of the original elements in its own destructor.
            return *this;
        }
        /**
         * Swaps the contents of this and the given vector.
         *
         * \param other the vector whose contents are to be swapped with this.
         */
        inline void swap(Vector& other) noexcept {
            std::swap(elts_, other.elts_);
            std::swap(end_, other.end_);
        }
        /**
         * Adds the given vector to this vector.
         * This vector will be changed directly.
         * This behaves correctly in the case where \a other is \c this.
         *
         * \pre This and the given vector have the same size.
         *
         * \param other the vector to add to this vector.
         * \return a reference to this vector.
         */
        inline Vector& operator += (const Vector& other) {
            T* e = elts_;
            const T* o = other.elts_;
            for ( ; e < end_; ++e, ++o)
                *e += *o;
            return *this;
        }
        /**
         * Subtracts the given vector from this vector.
         * This vector will be changed directly.
         * This behaves correctly in the case where \a other is \c this.
         *
         * \pre This and the given vector have the same size.
         *
         * \param other the vector to subtract from this vector.
         * \return a reference to this vector.
         */
        inline Vector& operator -= (const Vector& other) {
            T* e = elts_;
            const T* o = other.elts_;
            for ( ; e < end_; ++e, ++o)
                *e -= *o;
            return *this;
        }
        /**
         * Multiplies this vector by the given scalar.
         * This vector will be changed directly.
         *
         * \param factor the scalar with which this will be multiplied.
         * \return a reference to this vector.
         */
        inline Vector& operator *= (const T& factor) {
            if (factor == 1)
                return *this;
            for (T* e = elts_; e < end_; ++e)
                *e *= factor;
            return *this;
        }
        /**
         * Adds the given vector to this vector, and returns the result.
         * This vector will not be changed.
         *
         * \pre This and the given vector have the same size.
         *
         * \param other the vector to add to this vector.
         * \return the sum `this + other`.
         */
        inline Vector operator + (const Vector& other) const {
            Vector ans(size());

            const T* e = elts_;
            const T* o = other.elts_;
            T* res = ans.elts_;

            while (e < end_)
                (*res++) = (*e++) + (*o++);

            return ans;
        }
        /**
         * Subtracts the given vector from this vector, and returns the result.
         * This vector will not be changed.
         *
         * \pre This and the given vector have the same size.
         *
         * \param other the vector to subtract from this vector.
         * \return the difference `this - other`.
         */
        inline Vector operator - (const Vector& other) const {
            Vector ans(size());

            const T* e = elts_;
            const T* o = other.elts_;
            T* res = ans.elts_;

            while (e < end_)
                (*res++) = (*e++) - (*o++);

            return ans;
        }
        /**
         * Multiplies this vector by the given scalar, and returns the result.
         * This vector will not be changed.
         *
         * \param factor the scalar to multiply this vector by.
         * \return the product `this * factor`.
         */
        inline Vector operator * (const T& factor) const {
            if (factor == 1)
                return Vector(*this);

            Vector ans(size());

            const T* e = elts_;
            T* res = ans.elts_;

            while (e < end_)
                (*res++) = (*e++) * factor;

            return ans;
        }
        /**
         * Calculates the dot product of this vector and the given vector.
         *
         * \pre This and the given vector have the same size.
         *
         * \exception InvalidArgument This and the given vector do not have
         * the same size.
         *
         * \param other the vector with which this will be multiplied.
         * \return the dot product of this and the given vector.
         */
        inline T operator * (const Vector& other) const {
            if (size() != other.size())
                throw InvalidArgument("Incompatible vector sizes");

            T ans(0);

            const T* e = elts_;
            const T* o = other.elts_;
            if constexpr (HasAddProduct<T>) {
                for ( ; e < end_; ++e, ++o)
                    ans.addProduct(*e, *o);
            } else {
                for ( ; e < end_; ++e, ++o)
                    ans += (*e) * (*o);
            }

            return ans;
        }
        /**
         * Negates every element of this vector.
         */
        inline void negate() {
            if constexpr (Negatable<T>) {
                for (T* e = elts_; e < end_; ++e)
                    e->negate();
            } else {
                for (T* e = elts_; e < end_; ++e)
                    *e = -*e;
            }
        }
        /**
         * Returns the norm of this vector.
         * This is the dot product of the vector with itself.
         *
         * \return the norm of this vector.
         */
        inline T norm() const {
            T ans(0);
            if constexpr (HasAddProduct<T>) {
                for (const T* e = elts_; e < end_; ++e)
                    ans.addProduct(*e, *e);
            } else {
                for (const T* e = elts_; e < end_; ++e)
                    ans += (*e) * (*e);
            }
            return ans;
        }
        /**
         * Returns the sum of all elements of this vector.
         *
         * \return the sum of the elements of this vector.
         */
        inline T elementSum() const {
            T ans(0);
            for (const T* e = elts_; e < end_; ++e)
                ans += *e;
            return ans;
        }
        /**
         * Adds the given multiple of the given vector to this vector.
         * This behaves correctly in the case where \a other is \c this.
         *
         * \pre This and the given vector have the same size.
         *
         * \param other the vector a multiple of which will be added to
         * this vector.
         * \param multiple the multiple of \a other to be added to this
         * vector.
         */
        void addCopies(const Vector& other, const T& multiple) {
            if (multiple == 0)
                return;
            if (multiple == 1) {
                (*this) += other;
                return;
            }
            if (multiple == -1) {
                (*this) -= other;
                return;
            }
            T* e = elts_;
            const T* o = other.elts_;
            if constexpr (HasAddProduct<T>) {
                for ( ; e < end_; ++e, ++o)
                    e->addProduct(*o, multiple);
            } else {
                for ( ; e < end_; ++e, ++o)
                    *e += *o * multiple;
            }
        }
        /**
         * Subtracts the given multiple of the given vector to this vector.
         * This behaves correctly in the case where \a other is \c this.
         *
         * \pre This and the given vector have the same size.
         *
         * \param other the vector a multiple of which will be
         * subtracted from this vector.
         * \param multiple the multiple of \a other to be subtracted
         * from this vector.
         */
        void subtractCopies(const Vector& other, const T& multiple) {
            if (multiple == 0)
                return;
            if (multiple == 1) {
                (*this) -= other;
                return;
            }
            if (multiple == -1) {
                (*this) += other;
                return;
            }
            T* e = elts_;
            const T* o = other.elts_;
            for ( ; e < end_; ++e, ++o)
                *e -= *o * multiple;
        }
        /**
         * Determines whether this is the zero vector.
         *
         * \return \c true if and only if all elements of the vector are zero.
         */
        bool isZero() const {
            for (const T* e = elts_; e != end_; ++e)
                if (*e != 0)
                    return false;
            return true;
        }
        /**
         * Writes a short text representation of this object to the
         * given output stream.
         *
         * \nopython Use str() instead.
         *
         * \param out the output stream to which to write.
         */
        void writeTextShort(std::ostream& out) const {
            out << '(';
            for (const T* elt = elts_; elt != end_; ++elt)
                out << ' ' << *elt;
            out << " )";
        }
        /**
         * Writes the tight encoding of this vector to the given output
         * stream.  See the page on \ref tight "tight encodings" for details.
         *
         * \nopython Use tightEncoding() instead, which returns a string.
         *
         * \param out the output stream to which the encoded string will
         * be written.
         */
        void tightEncode(std::ostream& out) const
                requires InherentlyTightEncodable<T> {
            regina::detail::tightEncodeIndex(out, size());
            for (const T* elt = elts_; elt != end_; ++elt)
                elt->tightEncode(out);
        }

        /**
         * Reconstructs a vector from its given tight encoding.
         * See the page on \ref tight "tight encodings" for details.
         *
         * The tight encoding will be read from the given input stream.
         * If the input stream contains leading whitespace then it will be
         * treated as an invalid encoding (i.e., this routine will throw an
         * exception).  The input stream _may_ contain further data: if this
         * routine is successful then the input stream will be left positioned
         * immediately after the encoding, without skipping any trailing
         * whitespace.
         *
         * \exception InvalidInput The given input stream does not begin with
         * a tight encoding of a vector of elements of type \a T.
         *
         * \nopython Use tightDecoding() instead, which takes a string as
         * its argument.
         *
         * \param input an input stream that begins with the tight encoding
         * for a vector of element of type \a T.
         * \return the vector represented by the given tight encoding.
         */
        static Vector tightDecode(std::istream& input)
                requires InherentlyTightEncodable<T> {
            Vector ans(regina::detail::tightDecodeIndex<size_t>(input));
            for (T* elt = ans.elts_; elt != ans.end_; ++elt)
                *elt = T::tightDecode(input);
            return ans;
        }

        /**
         * Scales this vector down by the greatest common divisor of all
         * its elements.  The resulting vector will be the smallest
         * multiple of the original that maintains integral entries, and
         * these entries will have the same signs as the originals.
         *
         * In particular, if this vector is being used to represent a ray
         * emanating from the origin, then this routine reduces the ray to its
         * smallest possible integer representation.
         *
         * This routine poses no problem for vectors containing infinite
         * elements; such elements are simply ignored and left at
         * infinity.
         *
         * \return the integer by which this vector was divided (i.e.,
         * the gcd of its original elements).  This will be strictly positive.
         * If all of the elements of this vector are zero and/or infinity
         * (or if this vector has no elements at all), then this return value
         * will be 1.
         */
        T scaleDown() requires ReginaInteger<T> {
            T gcd; // Initialised to 0.
            for (const T* e = elts_; e != end_; ++e) {
                if (e->isInfinite() || (*e) == 0)
                    continue;
                gcd.gcdWith(*e); // Guaranteed non-negative result.
                if (gcd == 1)
                    return gcd;
            }
            if (gcd == 0) {
                // All elements must have been 0 or infinity.
                return 1;
            }
            for (T* e = elts_; e != end_; ++e)
                if ((! e->isInfinite()) && (*e) != 0) {
                    e->divByExact(gcd);
                    e->tryReduce();
                }
            return gcd;
        }

        /**
         * Returns the given unit vector.
         *
         * The vector will have length \a dimension.  The element
         * in position \a coordinate will be set to 1, and all other
         * elements will be set to 0.
         *
         * \param dimension the number of elements in the vector.
         * \param coordinate the coordinate position that should hold
         * the value 1; this must be between 0 and (\a dimension - 1)
         * inclusive.
         * \return the requested unit vector.
         */
        static Vector unit(size_t dimension, size_t coordinate) {
            if constexpr (RingTraits<T>::zeroInitialised) {
                Vector ans(dimension);
                ans[coordinate] = 1;
                return ans;
            } else {
                Vector ans(dimension, 0);
                ans[coordinate] = 1;
                return ans;
            }
        }
};

/**
 * Swaps the contents of the given vectors.
 *
 * This global routine simply calls Vector<T>::swap(); it is provided
 * so that Vector<T> meets the C++ Swappable requirements.
 *
 * \param a the first vector whose contents should be swapped.
 * \param b the second vector whose contents should be swapped.
 *
 * \ingroup maths
 */
template <Ring T>
inline void swap(Vector<T>& a, Vector<T>& b) noexcept {
    a.swap(b);
}

/**
 * Writes the given vector to the given output stream.
 * The vector will be written on a single line with elements separated
 * by a single space.  No newline will be written.
 *
 * \param out the output stream to which to write.
 * \param vector the vector to write.
 * \return a reference to \a out.
 *
 * \ingroup maths
 */
template <Ring T>
std::ostream& operator << (std::ostream& out, const Vector<T>& vector) {
    size_t size = vector.size();
    if (size == 0)
        return out;
    out << vector[0];
    for (size_t i=1; i<size; i++)
        out << ' ' << vector[i];
    return out;
}

/**
 * A vector of arbitrary-precision integers.
 *
 * This is the underlying vector class that Regina uses to store
 * angle structures.
 *
 * \python This instance of the Vector template class is made
 * available to Python.
 *
 * \ingroup maths
 */
using VectorInt = Vector<Integer>;

/**
 * A vector of arbitrary-precision integers that allows infinite elements.
 *
 * This is the underlying vector class that Regina uses to store
 * normal surfaces and hypersurfaces.
 *
 * \python This instance of the Vector template class is made
 * available to Python.
 *
 * \ingroup maths
 */
using VectorLarge = Vector<LargeInteger>;

} // namespace regina

#endif

