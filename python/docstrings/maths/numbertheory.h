/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by ../gendoc.sh.
 */

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

namespace regina::python::doc {


// Docstring regina::python::doc::gcdWithCoeffs
inline constexpr const char gcdWithCoeffs[] =
R"doc(Calculates the greatest common divisor of two given integers and finds
the smallest coefficients with which these integers combine to give
their gcd. This routine is not recursive.

Note that the given integers need not be non-negative. However, the
gcd returned is guaranteed to be non-negative. As a special case,
``gcd(0,0)`` is considered to be zero.

If *d* is the gcd of *a* and *b*, then this routine returns the tuple
``(d,u,v)``, where *u* and *v* are coefficients for which:

* ``u⋅a + v⋅b = d``;

* ``-|a|/d < v⋅sign(b) ≤ 0 < u⋅sign(a) ≤ |b|/d``.

In the special case where one of the given integers is zero, the
corresponding coefficient will also be zero and the other coefficient
will be 1 or -1 so that ``u⋅a + v⋅b = d`` still holds. If both given
integers are zero, both of the coefficients will be set to zero.

Regarding overflow:

* If one of *a* or *b* is ``LONG_MIN`` and the other is either
  ``LONG_MIN`` or zero, then this routine cannot return the correct
  answer since the gcd in this case is ``|LONG_MIN|`` (which is
  outside the range of a C++ ``long``). In such a scenario, this
  routine will throw an exception.

* In all other cases, including when one of *a* or *b* is ``LONG_MIN``
  but the other is neither ``LONG_MIN`` nor zero, this routine
  guarantees to return the correct answers.

Exception ``IntegerOverflow``:
    The gcd that should be returned is ``|LONG_MIN|``, which is
    outside the range of a C++ ``long``.

Parameter ``a``:
    the first integer to compute the gcd of.

Parameter ``b``:
    the second integer to compute the gcd of.

Returns:
    a tuple containing: the greatest common divisor of *a* and *b*;
    the final coefficient of *a*; and the final coefficient of *b*.)doc";

// Docstring regina::python::doc::modularInverse
inline constexpr const char modularInverse[] =
R"doc(Calculates the multiplicative inverse of one integer modulo another.
Specifically, this computes the inverse of *k* modulo *n*, and returns
a result between 0 and ``n - 1`` inclusive.

Note that ``n == 1`` _is_ allowed, and will return 0 for any *k*.

Precondition:
    *n* is strictly positive;

Precondition:
    *n* and *k* are coprime.

Exception ``InvalidArgument``:
    Either *n* is zero or negative, or the given arguments are not
    coprime.

Parameter ``n``:
    the modular base in which to work.

Parameter ``k``:
    the number whose multiplicative inverse should be found.

Returns:
    the inverse *v* for which ``k * v == 1 (mod n)``.)doc";

// Docstring regina::python::doc::reducedMod
inline constexpr const char reducedMod[] =
R"doc(Reduces *k* modulo *modBase* to give the smallest possible absolute
value. For instance, ``reducedMod(4,10) = 4`` but ``reducedMod(6,10) =
-4``. In the case of a tie, the positive solution is taken.

Precondition:
    *modBase* is strictly positive.

Exception ``InvalidArgument``:
    The argument *modBase* is zero or negative.

Parameter ``k``:
    the number to reduce modulo *modBase*.

Parameter ``modBase``:
    the modular base in which to work.)doc";

} // namespace regina::python::doc

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif

