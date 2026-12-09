/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by ../gendoc.sh.
 */

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

namespace regina::python::doc {


// Docstring regina::python::doc::discOrientationFollowsEdge
inline constexpr const char discOrientationFollowsEdge[] =
R"doc(Determines whether or not the natural boundary orientation of a normal
disc of the given type follows the given directed normal arc. Natural
boundary orientation is defined by arrays regina::triDiscArcs,
regina::quadDiscArcs and regina::octDiscArcs.

Octagonal almost normal discs are also supported by this routine.

Precondition:
    The given normal arc lies on a normal or almost normal disc of the
    given type.

Parameter ``discType``:
    the normal disc type under consideration; this should be between 0
    and 9 inclusive, as described by the DiscSpec class notes.

Parameter ``vertex``:
    the vertex about which the normal arc runs.

Parameter ``edgeStart``:
    the start vertex of the edge to which the normal arc is parallel.

Parameter ``edgeEnd``:
    the end vertex of the edge to which the normal arc is parallel.)doc";

// Docstring regina::python::doc::numberDiscsAwayFromVertex
inline constexpr const char numberDiscsAwayFromVertex[] =
R"doc(Determines whether or not normal discs of the given type are numbered
away from the given vertex.

Octagonal almost normal discs are also supported by this routine.

Parameter ``discType``:
    the normal disc type under consideration; this should be between 0
    and 9 inclusive, as described by the DiscSpec class notes.

Parameter ``vertex``:
    the vertex under consideration; this should be between 0 and 3
    inclusive.

Returns:
    ``True`` if normal discs of the given type are numbered away from
    the given vertex, or ``False`` if they are numbered towards the
    given vertex.)doc";

struct DiscSetSurfaceData {

// Docstring regina::python::doc::DiscSetSurfaceData::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the two given disc sets.

This global routine simply calls ``DiscSetSurfaceData<T>::swap()``; it
is provided so that DiscSetSurfaceData meets the C++ Swappable
requirements.

Parameter ``a``:
    the first disc set whose contents should be swapped.

Parameter ``b``:
    the second disc set whose contents should be swapped.)doc";

}; // struct DiscSetSurfaceData

struct DiscSpec {

// Docstring regina::python::doc::DiscSpec::__class
static constexpr const char __class[] =
R"doc(Specifies a single normal or almost normal disc within a normal or
almost normal surface.

There are 10 disc _types_ within each tetrahedron. In contrast to the
flexibility offered by DiscType, here in DiscSpec we insist on a fixed
numbering scheme:

* disc types 0-3 represent triangle types 0-3 respectively;

* disc types 4-6 represent quadrilateral types 0-2 respectively;

* disc types 7-9 represent octagon types 0-2 respectively.

For each disc type within each tetrahedron, the individual discs are
numbered from 0 upwards:

* triangular discs are numbered outwards from the vertex they
  surround;

* quadrilateral and octagonal discs are numbered outwards away from
  vertex 0 of the tetrahedron.

A major limitation of DiscSpec is that, unlike the NormalSurface
class, it does _not_ use arbitrary precision integers: instead the
number of discs of each type within each tetrahedron is assumed to fit
inside a native ``size_t``. This is because the purpose of this class
is to support algorithms that iterate through all discs in a surface
(e.g., naïve orientability testing, or triangulation of normal
hypersurfaces). In such applications, if you have more discs than can
fit inside a ``size_t`` then your algorithm has no chance of finishing
within any practical time or memory bounds.

This class is fully compatible with almost normal surfaces: any
mention of "normal discs" or "normal surfaces" in the class
documentation includes the almost normal case also.

This class can only be used with _embedded_ normal surfaces.

These objects are small enough to pass by value and swap with
std::swap(), with no need for any specialised move operations or swap
functions.

Precondition:
    The number of normal discs of a particular type in a particular
    tetrahedron can be represented by a native ``size_t``.)doc";

// Docstring regina::python::doc::DiscSpec::__copy
static constexpr const char __copy[] = R"doc(Creates a new clone of the given disc specifier.)doc";

// Docstring regina::python::doc::DiscSpec::__default
static constexpr const char __default[] = R"doc(Creates a new uninitialised disc specifier.)doc";

// Docstring regina::python::doc::DiscSpec::__eq
static constexpr const char __eq[] =
R"doc(Determines if this and the given disc specifier contain identical
information.

Returns:
    ``True`` if and only if this and the given disc specifier contain
    identical information.)doc";

// Docstring regina::python::doc::DiscSpec::__init
static constexpr const char __init[] =
R"doc(Creates a new disc specifier containing the given values.

Parameter ``newTetIndex``:
    the index in the triangulation of the tetrahedron containing the
    disc.

Parameter ``newType``:
    the disc type; this is between 0 and 9 inclusive, as described in
    the *DiscSpec* class notes.

Parameter ``newNumber``:
    specifies which disc of the particular type in the particular
    tetrahedron is being referred to; discs are numbered as described
    in the *DiscSpec* class notes.)doc";

}; // struct DiscSpec

} // namespace regina::python::doc

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif

