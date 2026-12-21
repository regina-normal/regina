/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by ../gendoc.sh.
 */

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

namespace regina::python::doc {


struct Polynomial {

// Docstring regina::python::doc::Polynomial::__add
static constexpr const char __add[] =
R"doc(Adds the two given polynomials.

This operator ``+`` is sometimes faster than using ``+=``, since it
has more flexibility to avoid an internal deep copy.

Parameter ``lhs``:
    the first polynomial to add.

Parameter ``rhs``:
    the second polynomial to add.

Returns:
    the sum of both polynomials.)doc";

// Docstring regina::python::doc::Polynomial::__array
static constexpr const char __array[] =
R"doc(Returns the given coefficient of this polynomial.

Python:
    Python users can also use this operator to _set_ cofficients; that
    is, you can write ``poly[exp] = value``. However, when _getting_ a
    coefficient this operator will return by value (to enforce
    constness), which means for example you cannot write something
    like ``poly[exp].negate()``.

Parameter ``exp``:
    the exponent of the term whose coefficient should be returned.
    This must be between 0 and degree() inclusive.

Returns:
    the coefficient of the given term.)doc";

// Docstring regina::python::doc::Polynomial::__class
static constexpr const char __class[] =
R"doc(Represents a single-variable polynomial with coefficients of type *T*.
All exponents in the polynomial must be non-negative (so you can
represent ``2+3x`` but not ``1+1/x``).

The underlying storage method for this class is dense (i.e., all
coefficients are explicitly stored, including zero coefficients).

This class implements C++ move semantics and adheres to the C++
Swappable requirement. It is designed to avoid deep copies wherever
possible, even when passing or returning objects by value.

Python:
    The C++ types ``Polynomial<Integer>`` and ``Polynomial<Rational>``
    are available using the Python names ``PolynomialInt`` and
    ``PolynomialRational`` respectively. The alias ``Polynomial`` is
    also provided for the type ``Polynomial<Rational>``.

Template parameter ``T``:
    the coefficient type. A typical coefficient type would be Integer
    or Rational. Note that native C++ integer types are _not_
    supported (since they have no zero-initialising default
    constructor).)doc";

// Docstring regina::python::doc::Polynomial::__copy
static constexpr const char __copy[] =
R"doc(Creates a new copy of the given polynomial.

This constructor induces a deep copy of *value*.

A note for developers: even though this routine is identical to the
templated copy constructor, it must be declared and implemented
separately. Otherwise the compiler might create its own (incorrect)
copy constructor automatically.

Parameter ``value``:
    the polynomial to clone.)doc";

// Docstring regina::python::doc::Polynomial::__default
static constexpr const char __default[] = R"doc(Creates the zero polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__div
static constexpr const char __div[] =
R"doc(Divides the given polynomial by the given scalar constant.

This uses the division operator ``/=`` for the coefficient type *T*.

The scalar is simply of type *T*; we use the identical type
Polynomial<T>::Coefficient here to assist with C++ template type
matching.

Precondition:
    The argument *scalar* is non-zero.

Parameter ``poly``:
    the polynomial to divide by the given scalar.

Parameter ``scalar``:
    the scalar factor to divide by.

Returns:
    the quotient of the given polynomial by the given scalar.)doc";

// Docstring regina::python::doc::Polynomial::__div_2
static constexpr const char __div_2[] =
R"doc(Divides the given polynomial by the given scalar constant.

This uses the division operator ``/=`` for the coefficient type *T*.

The extent to which this constructor can handle large native integer
types without overflow will depend on how well such integer types are
supported by the coefficient type *T*.

Python:
    It is assumed that the type *IntType* is ``long``.

Precondition:
    The argument *scalar* is non-zero.

Parameter ``poly``:
    the polynomial to divide by the given scalar.

Parameter ``scalar``:
    the scalar factor to divide by.

Returns:
    the quotient of the given polynomial by the given scalar.)doc";

// Docstring regina::python::doc::Polynomial::__div_3
static constexpr const char __div_3[] =
R"doc(Divides the two given polynomials.

More precisely: suppose there exist polynomials *q* and *r* with
coefficients of type *T* for which ``lhs = q.rhs + r``, and where *r*
has smaller degree than *rhs*. Then we call *q* the _quotient_, and
*r* the _remainder_.

This routine returns the quotient *q*, and discards the remainder. If
you need to keep the remainder also, then call
Polynomial::divisionAlg() instead.

Coefficients are divided using the operator ``/=`` on type *T*.

If your coefficient type *T* is not a field (e.g., if *T* is Integer),
you must be sure to know in advance that the quotient exists (see the
precondition below). Otherwise the behaviour of this routine is
undefined.

Precondition:
    The second polynomial *rhs* is non-zero.

Precondition:
    The quotient as defined above exists. If *T* is a field type
    (e.g., if *T* is Rational) then this is true automatically. If not
    (e.g., if *T* is Integer) then this requires some prior knowledge
    about the arguments.

Parameter ``lhs``:
    the polynomial to divide by *rhs*.

Parameter ``rhs``:
    the polynomial that we will divide *lhs* by.

Returns:
    the quotient, as described above.)doc";

// Docstring regina::python::doc::Polynomial::__eq
static constexpr const char __eq[] =
R"doc(Tests whether this and the given polynomial are equal.

Parameter ``rhs``:
    the polynomial to compare with this.

Returns:
    ``True`` if and only if this and the given polynomial are equal.)doc";

// Docstring regina::python::doc::Polynomial::__eq_2
static constexpr const char __eq_2[] =
R"doc(Tests whether this polynomial is equal to the given constant.

Parameter ``constant``:
    the value to compare this polynomial against.

Returns:
    ``True`` if and only if this polynomial is equal to the given
    constant.)doc";

// Docstring regina::python::doc::Polynomial::__eq_3
static constexpr const char __eq_3[] =
R"doc(Tests whether this polynomial is equal to the given integer constant.

The extent to which this operator can handle large native integer
types without overflow will depend on how well such integer types are
supported by the coefficient type *T*.

Python:
    It is assumed that the type *IntType* is ``long``.

Parameter ``constant``:
    the integer to compare this polynomial against.

Returns:
    ``True`` if and only if this polynomial is equal to the given
    integer constant.)doc";

// Docstring regina::python::doc::Polynomial::__iadd
static constexpr const char __iadd[] =
R"doc(Adds the given polynomial to this.

The given polynomial need not have the same degree as this. Note that
the degree of this polynomial might change as a result of this
operation.

.. warning::
    This routine may trigger a deep copy (currently this happens when
    *other* has higher degree than this). Consider using the binary
    ``+`` operator instead, which is better able to avoid this deep
    copy where possible.

Parameter ``other``:
    the polynomial to add to this.

Returns:
    a reference to this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__idiv
static constexpr const char __idiv[] =
R"doc(Divides this polynomial by the given constant.

This uses the division operator ``/=`` for the coefficient type *T*.

Precondition:
    The argument *scalar* is non-zero.

Parameter ``scalar``:
    the scalar factor to divide by.

Returns:
    a reference to this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__idiv_2
static constexpr const char __idiv_2[] =
R"doc(Divides this polynomial by the given integer constant.

This uses the division operator ``/=`` for the coefficient type *T*.

The extent to which this operator can handle large native integer
types without overflow will depend on how well such integer types are
supported by the coefficient type *T*.

Precondition:
    The argument *scalar* is non-zero.

Python:
    It is assumed that the type *IntType* is ``long``.

Parameter ``scalar``:
    the scalar factor to divide by.

Returns:
    a reference to this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__idiv_3
static constexpr const char __idiv_3[] =
R"doc(Divides this by the given polynomial.

More precisely: suppose there exist polynomials *q* and *r* with
coefficients of type *T* for which ``this = q.other + r``, and where
*r* has smaller degree than *other*. Then we call *q* the _quotient_,
and *r* the _remainder_.

This routine replaces this polynomial with the quotient *q*, and
discards the remainder. If you need to keep the remainder also, then
call divisionAlg() instead.

Coefficients are divided using the operator ``/=`` on type *T*.

If your coefficient type *T* is not a field (e.g., if *T* is Integer),
you must be sure to know in advance that the quotient exists (see the
precondition below). Otherwise the behaviour of this routine is
undefined.

Precondition:
    The given polynomial is not the zero polynomial.

Precondition:
    The quotient as defined above exists. If *T* is a field type
    (e.g., if *T* is Rational) then this is true automatically. If not
    (e.g., if *T* is Integer) then this requires some prior knowledge
    about the arguments.

Parameter ``other``:
    the polynomial to divide this by.

Returns:
    a reference to this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__imul
static constexpr const char __imul[] =
R"doc(Multiplies this polynomial by the given constant.

Parameter ``scalar``:
    the scalar factor to multiply by.

Returns:
    a reference to this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__imul_2
static constexpr const char __imul_2[] =
R"doc(Multiplies this polynomial by the given integer constant.

The extent to which this operator can handle large native integer
types without overflow will depend on how well such integer types are
supported by the coefficient type *T*.

Python:
    It is assumed that the type *IntType* is ``long``.

Parameter ``scalar``:
    the scalar factor to multiply by.

Returns:
    a reference to this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__imul_3
static constexpr const char __imul_3[] =
R"doc(Multiplies this by the given polynomial.

Parameter ``other``:
    the polynomial to multiply this by.

Returns:
    a reference to this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__init
static constexpr const char __init[] =
R"doc(Creates a new polynomial from the given sequence of coefficients. The
coefficients should be given in order from the constant coefficient to
the leading coefficient.

There is no problem if the leading coefficient (i.e., the last
coefficient in the sequence) is zero. An empty sequence will be
treated as the zero polynomial.

This constructor induces a deep copy of the given range.

The iterator type must be random access because this allows the
implementation to compute the sequence length in constant time.

Python:
    Instead of a pair of iterators, this routine takes a Python list
    of coefficients.

Parameter ``begin``:
    the beginning of the sequence of coefficients.

Parameter ``end``:
    a past-the-end iterator indicating the end of the sequence of
    coefficients.)doc";

// Docstring regina::python::doc::Polynomial::__init_2
static constexpr const char __init_2[] =
R"doc(Creates a new polynomial with a single constant term, equal to the
given value.

There is no problem if the given value is zero.

Parameter ``constant``:
    the value of this new constant polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__init_3
static constexpr const char __init_3[] =
R"doc(Creates a new polynomial with a single integer constant term.

There is no problem if the given constant is zero (though you can also
construct the zero polynomial by passing no arguments at all).

The extent to which this constructor can handle large native integer
types without overflow will depend on how well such integer types are
supported by the coefficient type *T*.

Python:
    It is assumed that the type *IntType* is ``long``.

Parameter ``constant``:
    the value of this new polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__isub
static constexpr const char __isub[] =
R"doc(Subtracts the given polynomial from this.

The given polynomial need not have the same degree as this. Note that
the degree of this polynomial might change as a result of this
operation.

Parameter ``other``:
    the polynomial to subtract from this.

Returns:
    a reference to this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__iter__
static constexpr const char __iter__[] =
R"doc(Returns a Python iterator that provides read-only access to all
coefficients of this polynomial.

The iterator range runs through all coefficients of this polynomial,
including zeroes, in order from the constant coefficient to the
leading coefficient. If this is the zero polynomial then the iterator
range will be empty.

To enforce read-only access, Python iterators will return coefficients
by value, not by reference. If you wish to modify coefficients then
you will need to call different routines, such as set().

Returns:
    an iterator over all coefficients of this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::__mul
static constexpr const char __mul[] =
R"doc(Multiplies the given polynomial by the given scalar constant.

The scalar is simply of type *T*; we use the identical type
Polynomial<T>::Coefficient here to assist with C++ template type
matching.

Parameter ``poly``:
    the polynomial to multiply by.

Parameter ``scalar``:
    the scalar to multiply by.

Returns:
    the product of the given polynomial and scalar.)doc";

// Docstring regina::python::doc::Polynomial::__mul_2
static constexpr const char __mul_2[] =
R"doc(Multiplies the given polynomial by the given scalar constant.

The extent to which this constructor can handle large native integer
types without overflow will depend on how well such integer types are
supported by the coefficient type *T*.

Python:
    It is assumed that the type *IntType* is ``long``.

Parameter ``poly``:
    the polynomial to multiply by.

Parameter ``scalar``:
    the scalar to multiply by.

Returns:
    the product of the given polynomial and scalar.)doc";

// Docstring regina::python::doc::Polynomial::__mul_3
static constexpr const char __mul_3[] =
R"doc(Multiplies the given polynomial by the given scalar constant.

The scalar is simply of type *T*; we use the identical type
Polynomial<T>::Coefficient here to assist with C++ template type
matching.

Parameter ``scalar``:
    the scalar to multiply by.

Parameter ``poly``:
    the polynomial to multiply by.

Returns:
    the product of the given polynomial and scalar.)doc";

// Docstring regina::python::doc::Polynomial::__mul_4
static constexpr const char __mul_4[] =
R"doc(Multiplies the given polynomial by the given scalar constant.

The extent to which this constructor can handle large native integer
types without overflow will depend on how well such integer types are
supported by the coefficient type *T*.

Python:
    It is assumed that the type *IntType* is ``long``.

Parameter ``scalar``:
    the scalar to multiply by.

Parameter ``poly``:
    the polynomial to multiply by.

Returns:
    the product of the given polynomial and scalar.)doc";

// Docstring regina::python::doc::Polynomial::__mul_5
static constexpr const char __mul_5[] =
R"doc(Multiplies the two given polynomials.

Parameter ``lhs``:
    the first polynomial to multiply.

Parameter ``rhs``:
    the second polynomial to multiply.

Returns:
    the product of both polynomials.)doc";

// Docstring regina::python::doc::Polynomial::__sub
static constexpr const char __sub[] =
R"doc(Returns the negative of the given polynomial.

Parameter ``arg``:
    the polynomial to negate.

Returns:
    the negative of *arg*.)doc";

// Docstring regina::python::doc::Polynomial::__sub_2
static constexpr const char __sub_2[] =
R"doc(Subtracts the two given polynomials.

This operator ``-`` is sometimes faster than using ``-=``, since it
has more flexibility to avoid an internal deep copy.

Parameter ``lhs``:
    the polynomial to sutract *rhs* from.

Parameter ``rhs``:
    the polynomial to subtract from *lhs*.

Returns:
    the difference of the two given polynomials.)doc";

// Docstring regina::python::doc::Polynomial::degree
static constexpr const char degree[] =
R"doc(Returns the degree of this polynomial. This is the largest exponent
with a non-zero coefficient.

For the purposes of this class, the zero polynomial is considered to
have degree zero.

Returns:
    the degree of this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::divisionAlg
static constexpr const char divisionAlg[] =
R"doc(Divides this by the given divisor, and returns both the quotient and
the remainder.

More precisely: suppose there exist polynomials *q* and *r* with
coefficients of type *T* for which ``this = q.divisor + r``, and where
*r* has smaller degree than *divisor*. Then this routine returns the
pair (*q*, *r*); that is, the _quotient_ and the _remainder_.

If you do not need the remainder (e.g., if you know in advance that
*divisor* divides into this polynomial exactly), then you can use the
division operator ``/=`` instead, which will be a little faster.

If your coefficient type *T* is not a field (e.g., if *T* is Integer),
you must be sure to know in advance that the quotient exists (see the
precondition below). Otherwise the behaviour of this routine is
undefined.

Coefficients are divided using the operator ``/=`` on type *T*.

Precondition:
    The given divisor is not the zero polynomial.

Precondition:
    The quotient as defined above exists. If *T* is a field type
    (e.g., if *T* is Rational) then this is true automatically. If not
    (e.g., if *T* is Integer) then this requires some prior knowledge
    about the arguments.

Parameter ``divisor``:
    the polynomial to divide this by.

Returns:
    a pair holding the quotient and remainder, as described above.)doc";

// Docstring regina::python::doc::Polynomial::gcdWithCoeffs
static constexpr const char gcdWithCoeffs[] =
R"doc(Calculates the greatest common divisor of this and the given
polynomial, and finds a linear combination of these polynomials that
gives this gcd.

If *d* is the gcd of *this* and *other*, then this routine returns the
tuple ``(d,u,v)``, where *d* is a monic polynomial, and *u* and *v*
are polynomials for which ``u⋅this + v⋅other = d``.

As a special case, if both this and the given polynomial are zero,
then this routine will return the tuple ``(0, 0, 0)``.

Parameter ``other``:
    the polynomial whose greatest common divisor with this polynomial
    we should compute.

Returns:
    a tuple containing: the greatest common divisor of *this* and
    *other*; the final coefficient of *this*; and the final
    coefficient of *other*.)doc";

// Docstring regina::python::doc::Polynomial::gcdWithCoeffs_2
static constexpr const char gcdWithCoeffs_2[] =
R"doc(Deprecated function that calculates the greatest common divisor of
this and the given polynomial, finds a linear combination of these
polynomials that gives this gcd, and returns its results via reference
arguments.

The greatest common divisor will be a monic polynomial. The
polynomials returned in *u* and *v* will satisfy ``u⋅this + v⋅other =
gcd``.

As a special case, if both this and *other* are zero, then this
routine will set ``gcd = u = v = 0``.

.. deprecated::
    You should use the variant of gcdWithCoeffs() that returns its
    results by value: ``auto [gcd, u, v] =
    poly.gcdWithCoeffs(other)``.

Parameter ``other``:
    the polynomial whose greatest common divisor with this polynomial
    we should compute.

Parameter ``gcd``:
    a polynomial whose contents will be destroyed and replaced with
    the greatest common divisor *d*, as described above.

Parameter ``u``:
    a polynomial whose contents will be destroyed and replaced with
    *u*, as described above.

Parameter ``v``:
    a polynomial whose contents will be destroyed and replaced with
    *v*, as described above.)doc";

// Docstring regina::python::doc::Polynomial::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the given polynomials.

This global routine simply calls Polynomial<T>::swap(); it is provided
so that Polynomial<T> meets the C++ Swappable requirements.

Parameter ``a``:
    the first polynomial whose contents should be swapped.

Parameter ``b``:
    the second polynomial whose contents should be swapped.)doc";

// Docstring regina::python::doc::Polynomial::init
static constexpr const char init[] = R"doc(Sets this to become the zero polynomial.)doc";

// Docstring regina::python::doc::Polynomial::initExp
static constexpr const char initExp[] =
R"doc(Sets this to become the polynomial ``x^d`` for the given degree *d*.

Parameter ``degree``:
    the new degree of this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::isMonic
static constexpr const char isMonic[] =
R"doc(Returns whether this polynomial is monic. A _monic_ polynomial is a
non-zero polynomial whose leading coefficient is one.

Returns:
    ``True`` if and only if this is monic.)doc";

// Docstring regina::python::doc::Polynomial::isZero
static constexpr const char isZero[] =
R"doc(Returns whether this is the zero polynomial.

Returns:
    ``True`` if and only if this is the zero polynomial.)doc";

// Docstring regina::python::doc::Polynomial::leading
static constexpr const char leading[] =
R"doc(Returns the leading coefficient of this polynomial. If this is the
zero polynomial, then the leading coefficient will be zero.

Python:
    This routine returns by value, not by reference, since constness
    is important here and Python cannot enforce it otherwise.

Returns:
    the leading coefficient of this polynomial.)doc";

// Docstring regina::python::doc::Polynomial::negate
static constexpr const char negate[] = R"doc(Negates this polynomial. This polynomial is changed directly.)doc";

// Docstring regina::python::doc::Polynomial::set
static constexpr const char set[] =
R"doc(Changes the given coefficient of this polynomial.

It is fine to set the leading coefficient to zero, though note that
degree() will now return a smaller value as a result.

It is also fine to set a coefficient whose exponent is larger than the
current degree; this time degree() will now return a larger value
(unless the given coefficient is zero). Such an operation is
expensive, however, since it will require deallocating and
reallocating the full list of coefficients.

Python:
    This set() routine is available, but you can also set coefficients
    directly using syntax of the form ``p[exp] = value``.

Parameter ``exp``:
    the exponent of the term whose coefficient should be changed.

Parameter ``value``:
    the new value of this coefficient.)doc";

// Docstring regina::python::doc::Polynomial::shift
static constexpr const char shift[] =
R"doc(Multiplies this polynomial by ``x^s`` for some integer *s*. This
polynomial will be changed directly.

If *s* is negative and this polynomial has lower-degree terms of the
form ``x^k`` where ``k < |s|``, then these lower-degree terms will
simply disappear.

Parameter ``s``:
    the power of *x* to multiply by.)doc";

// Docstring regina::python::doc::Polynomial::shifted
static constexpr const char shifted[] =
R"doc(Returns the product of this polynomial with ``x^s`` for some integer
*s*. This polynomial will not be changed.

If *s* is negative and this polynomial has lower-degree terms of the
form ``x^k`` where ``k < |s|``, then these lower-degree terms will
simply be omitted from the result.

Parameter ``s``:
    the power of *x* to multiply by.

Returns:
    the product of this with ``x^s``.)doc";

// Docstring regina::python::doc::Polynomial::str
static constexpr const char str[] =
R"doc(Returns this polynomial as a human-readable string, using the given
variable name instead of ``x``.

.. note::
    There is also the usual variant of str() which takes no arguments;
    that variant is inherited from the Output class.

Parameter ``variable``:
    the symbol to use for the variable in this polynomial. This may be
    ``None``, in which case the default variable ``x`` will be used.

Returns:
    this polynomial as a human-readable string.)doc";

// Docstring regina::python::doc::Polynomial::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given polynomial. This is a fast
(constant time) operation.

This and the given polynomial do not need to have the same degree.

Parameter ``other``:
    the polynomial whose contents should be swapped with this.)doc";

// Docstring regina::python::doc::Polynomial::utf8
static constexpr const char utf8[] =
R"doc(Returns this polynomial as a human-readable string using unicode
characters, using the given variable name instead of ``x``.

This is similar to the output from str(), except that it uses unicode
characters to make the output more pleasant to read. In particular, it
makes use of superscript digits for exponents.

The string is encoded in UTF-8.

.. note::
    There is also the usual variant of utf8() which takes no
    arguments; that variant is inherited from the Output class.

Parameter ``variable``:
    the symbol to use for the variable in this polynomial. This may be
    ``None``, in which case the default variable ``x`` will be used.

Returns:
    this polynomial as a unicode-enabled human-readable string.)doc";

}; // struct Polynomial

} // namespace regina::python::doc

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif

