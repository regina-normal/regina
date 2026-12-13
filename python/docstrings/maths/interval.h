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

The main _application_ of this class is in computing properties of
normal surfaces (such as connectivity and two-sidedness) with a
running time that is logarithmic in the interval size *N* (and
polynomial in the number of isometries).

To count orbits of isometries, you would typically:

* create an IntervalIsometries object with an appropriate interval
  size *N*;

* indicate the subinterval isometries through successive calls to
  add();

* count the number of orbits by calling reduce() and collecting its
  return value, noting that reduce() may irreversibly modify the
  orbits and/or the overall interval size (but not the _number_ of
  orbits);

* dispose of the IntervalIsometries object entirely, since the
  modifications made by reduce() are sufficiently opaque that the
  object is of little further use.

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

// Docstring regina::python::doc::IntervalIsometries::__init
static constexpr const char __init[] =
R"doc(Creates an interval of the given size with no isometries at all.

The interval will be ``[0, N)``, containing *N* integers in total,
where *N* is the given argument.

Parameter ``bound``:
    the size of the new interval; this must be non-negative. It may be
    zero, in which case the interval will be empty.)doc";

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
identity map. It also does not matter whether ``a < b``, ``a == b`` or
``a > b``, and it does not matter whether the domain and range of this
isometry overlap; this routine will take care of any necessary
transformations required to put the isometry in canonical form.

Parameter ``a``:
    the (inclusive) lower bound of the first subinterval. This must
    satisfy ``0 ≤ a < bound()``.

Parameter ``b``:
    the (inclusive) lower bound of the second subinterval. This must
    satisfy ``0 ≤ b < bound()``.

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

// Docstring regina::python::doc::IntervalIsometries::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the given objects.

This global routine simply calls ``IntervalIsometries<T>::swap()``; it
is provided so that ``IntervalIsometries<T>`` meets the C++ Swappable
requirements.

Parameter ``a``:
    the first object whose contents should be swapped.

Parameter ``b``:
    the second object whose contents should be swapped.)doc";

// Docstring regina::python::doc::IntervalIsometries::naiveOrbits
static constexpr const char naiveOrbits[] =
R"doc(Uses a naive algorithm to count the number of orbits in this
collection of isometries, without changing the interval or the
isometries at all.

This routine has two major drawbacks:

* it is slow, with a running time that is polynomial (not logarithmic)
  in the interval size;

* it cannot handle enormous intervals, in that it will throw an
  exception if the interval size cannot fit into a native C++
  ``ssize_t``.

The underlying algorithm uses union-find, and processes
identifications between individual points one at a time (instead of
processing subintervals "in bulk").

Exception ``IntegerOverflow``:
    The interval size is too large to fit into a native C++
    ``ssize_t``.

Returns:
    the total number of orbits.)doc";

// Docstring regina::python::doc::IntervalIsometries::reduce
static constexpr const char reduce[] =
R"doc(Reduces this collection of isometries in a way that might change the
orbits and/or the overall interval size, but which will preserve the
total number of orbits.

This is the recommended method of counting orbits. Typically you would
call reduce(), collect the number of orbits from the return value, and
then dispose of this IntervalIsometries object entirely.

Unlike naiveOrbits(), this routine is fast (logarithmic in the overall
interval size, but polynomial in the number of subinterval isometries)
and can handle arbitrary precision integers. The cost of this routine
is that it is destructive (in that the orbits and/or the overall
interval size will change, and their original values cannot be
recovered).

It is safe to call reduce() multiple times (and it will return the
same number of orbits each time).

Returns:
    the total number of orbits.)doc";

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

