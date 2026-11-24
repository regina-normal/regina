/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by ../gendoc.sh.
 */

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

namespace regina::python::doc {


struct IntervalIsometries {

// Docstring regina::python::doc::IntervalIsometries::__class
static constexpr const char __class[] =
R"doc(This class describes an interval of consecutive integers ``[0, N)``,
along with a collection of isometries between subintervals. The main
purpose of this class is to count orbits of these isometries,
following the algorithm of Agol, Hass and Thurston.

The main application of this class is in computing properties of
normal surfaces (such as connectivity and two-sidedness) with a
running time that is logarithmic in the interval size *N* (and
polynomial in the number of isometries).

For an overview of the underlying algorithm, see: Ian Agol, Joel Hass
and William Thurston, "3-manifold knot genus is NP-complete", STOC
2002, ACM Press, pp. 761-766. For details, see: Ian Agol, Joel Hass
and William Thurston, "The computational complexity of knot genus and
spanning area", Trans. Amer. Math. Soc. 358 (2006), no. 9, 3821-3850.

This class implements C++ move semantics and adheres to the C++
Swappable requirement. It is designed to avoid deep copies wherever
possible, even when passing or returning objects by value.

Python:
    The integer type *T* is taken to be ``regina::Integer``.)doc";

// Docstring regina::python::doc::IntervalIsometries::__copy
static constexpr const char __copy[] = R"doc(Creates a new copy of the given object.)doc";

// Docstring regina::python::doc::IntervalIsometries::__eq
static constexpr const char __eq[] =
R"doc(Determines whether this and the given object describe the same
interval with the same subinterval isometries.

The order of isometries does not matter, and neither does the
direction in which each isometry was presented. So, for example, the
presentation ``[1, 3) <=> [3, 5), [3, 5) <=> [5, 7)`` will be
considered the same as the presentation ``[5, 7) <=> [3, 5), [3, 5)
<=> [1, 3)``.

However, two presentations described by genuinely different sets of
isometries will be considered different here, even if their orbits are
the same. So, for example, the presentation ``[1, 3) <=> [3, 5), [3,
5) <=> [5, 7)`` will be considered different from the presentation
``[1, 5) <=> [3, 7)``.

Parameter ``rhs``:
    the object to compare this with.

Returns:
    ``True`` if and only if this and given object have the same
    presentation in terms of interval isometries, as described above.)doc";

// Docstring regina::python::doc::IntervalIsometries::__init
static constexpr const char __init[] =
R"doc(Creates an interval with no isometries at all.

The interval will be ``[0, N)``, where *N* is the given argument.

Parameter ``bound``:
    the upper bound for the new interval; this must be non-negative.
    It may be zero, in which case the interval will be empty.)doc";

// Docstring regina::python::doc::IntervalIsometries::add
static constexpr const char add[] =
R"doc(Adds a new isometry between two subintervals.

Specifically, this adds an isometry between the subintervals ``[a, a +
size)`` and ``[b, b + size)``. If *inc* is ``True`` then this will be
an orientation-preserving isometry (i.e., an increasing map); if *inc*
is ``False`` then this will be orientation-reversing (i.e., a
decreasing map).

This routine will harmlessly do nothing at all if you pass (i) a non-
positive *size*, (ii) a duplicate of an existing isometry, or (iii) an
identity map.

Parameter ``a``:
    the (inclusive) lower bound of the first subinterval. This must
    satisfy ``0 ≤ a < bound()``. It does not matter whether *a* is
    less than, equal to, or greater than *b*.

Parameter ``b``:
    the (inclusive) lower bound of the second subinterval. This must
    satisfy ``0 ≤ b < bound()``. It does not matter whether *a* is
    less than, equal to, or greater than *b*.

Parameter ``size``:
    the size of each subinterval. If this is positive, then it must
    satisfy ``max(a,b) + size ≤ bound()``. (As explained above, if
    *size* is non-positive then this routine will do nothing.)

Parameter ``inc``:
    ``True`` if this isometry is orientation-preserving (i.e., an
    increasing map), or ``False`` if it is orientation-reversing
    (i.e., a decreasing map).)doc";

// Docstring regina::python::doc::IntervalIsometries::bound
static constexpr const char bound[] =
R"doc(Returns the upper bound for this interval.

Specifically, for the interval ``[0, N)``, this routine returns the
integer *N*.

For an empty interval, this routine returns zero.

Returns:
    the upper bound for this interval.)doc";

// Docstring regina::python::doc::IntervalIsometries::countOrbits
static constexpr const char countOrbits[] =
R"doc(Returns the number of orbits in this collection of isometries,
possibly modifying the isometries and/or the enclosing interval in the
process.

.. warning::
    This routine is destructive: it might modify this object in a
    mathematically significant way (as noted above), though any such
    changes will preserve the orbit count. Typically this would mean
    that you should add your isometries first, then call
    countOrbits(), and then discard this object entirely without
    attempting to use it further.

Returns:
    the total number of orbits.)doc";

// Docstring regina::python::doc::IntervalIsometries::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the given objects.

This global routine simply calls `IntervalIsometries<T>::swap().; it
is provided so that ``IntervalIsometries<T>`` meets the C++ Swappable
requirements.

Parameter ``a``:
    the first object whose contents should be swapped.

Parameter ``b``:
    the second object whose contents should be swapped.)doc";

// Docstring regina::python::doc::IntervalIsometries::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given object.

Parameter ``other``:
    the object whose contents are to be swapped with this.)doc";

}; // struct IntervalIsometries

} // namespace regina::python::doc

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif

