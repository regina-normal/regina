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

Precondition:
    The given normal arc lies on a normal disc of the given type.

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

This global routine simply calls DiscSetSurfaceData::swap(); it is
provided so that DiscSetSurfaceData meets the C++ Swappable
requirements.

Parameter ``a``:
    the first disc set whose contents should be swapped.

Parameter ``b``:
    the second disc set whose contents should be swapped.)doc";

}; // struct DiscSetSurfaceData

struct DiscSetTet {

// Docstring regina::python::doc::DiscSetTet::__class
static constexpr const char __class[] =
R"doc(Represents a set of normal discs inside a single tetrahedron. The
numbers of discs of each type are stored in this structure, so
querying them is fast regardless of the underlying normal surface
coordinate system used.

This class can only be used with _embedded_ normal surfaces.

These objects are small enough to pass by value and swap with
std::swap(), with no need for any specialised move operations or swap
functions.

.. warning::
    This class converts the number of normal discs of a given type
    from LargeInteger to ``size_t``. If there are so many normal discs
    that this is impossible, the class constructor will throw an
    exception.)doc";

// Docstring regina::python::doc::DiscSetTet::__copy
static constexpr const char __copy[] =
R"doc(Creates a new copy of the given set of normal discs.

Parameter ``src``:
    the disc set to copy.)doc";

// Docstring regina::python::doc::DiscSetTet::__eq
static constexpr const char __eq[] =
R"doc(Determines whether this and the given set have the same number of
discs of each type.

This routine does not consider whether the two underlying tetrahedra
are the same; it merely compares the ten disc counts in each set.

Returns:
    ``True`` if and only if both sets are the same, as described
    above.)doc";

// Docstring regina::python::doc::DiscSetTet::__init
static constexpr const char __init[] =
R"doc(Creates a new set of normal discs corresponding to the discs of the
given normal surface that lie within the given tetrahedron.

Precondition:
    The given surface is embedded.

Exception ``IntegerOverflow``:
    The given surface has normal coordinates that are so large that
    the number of discs of some type cannot fit into a native C++
    ``size_t``.

Parameter ``surface``:
    the normal surface whose discs we shall use.

Parameter ``tetIndex``:
    the index in the triangulation of the tetrahedron that our discs
    must lie in; this must be between 0 and ``tri.size()-1``
    inclusive, where ``tri`` is the triangulation containing the given
    normal surface.)doc";

// Docstring regina::python::doc::DiscSetTet::__init_2
static constexpr const char __init_2[] =
R"doc(Creates a new set of normal discs where the number of discs of each
type is explicitly given.

Parameter ``tri0``:
    the number of triangular discs surrounding vertex 0.

Parameter ``tri1``:
    the number of triangular discs surrounding vertex 1.

Parameter ``tri2``:
    the number of triangular discs surrounding vertex 2.

Parameter ``tri3``:
    the number of triangular discs surrounding vertex 3.

Parameter ``quad0``:
    the number of quadrilateral discs of type 0.

Parameter ``quad1``:
    the number of quadrilateral discs of type 1.

Parameter ``quad2``:
    the number of quadrilateral discs of type 2.

Parameter ``oct0``:
    the number of octahedral discs of type 0.

Parameter ``oct1``:
    the number of octahedral discs of type 1.

Parameter ``oct2``:
    the number of octahedral discs of type 2.)doc";

// Docstring regina::python::doc::DiscSetTet::arcFromDisc
static constexpr const char arcFromDisc[] =
R"doc(Determines which normal arc of a given type on a given face of this
tetrahedron corresponds to the given normal disc.

Precondition:
    The given normal disc actually meets a normal arc of the given
    type on the given face.

Parameter ``arcFace``:
    the face of this tetrahedron containing the normal arc (between 0
    and 3 inclusive).

Parameter ``arcVertex``:
    the vertex of this tetrahedron about which the normal arc runs
    (between 0 and 3 inclusive); *arcFace* and *arcVertex* should not
    be the same.

Parameter ``discType``:
    the disc type of the given normal disc; this should be between 0
    and 9 inclusive, as described in the DiscSpec class notes.

Parameter ``discNumber``:
    indicates which normal disc of the given disc type is referred to
    (between 0 and ``nDiscs(discType)-1`` inclusive).

Returns:
    the number of the normal arc of the given type that belongs to the
    given normal disc. Arcs of a given type (where *arcFace* and
    *arcVertex* together define the arc type) are numbered starting at
    0 from the tetrahedron vertex outwards.)doc";

// Docstring regina::python::doc::DiscSetTet::discFromArc
static constexpr const char discFromArc[] =
R"doc(Determines which normal disc in this tetrahedron meets the given
normal arc on the given face.

Precondition:
    The given normal arc actually exists in the normal surface with
    which this *DiscSetTet* object was created.

Parameter ``arcFace``:
    the face of this tetrahedron containing the normal arc (between 0
    and 3 inclusive).

Parameter ``arcVertex``:
    the vertex of this tetrahedron about which the normal arc runs
    (between 0 and 3 inclusive); *arcFace* and *arcVertex* should not
    be the same.

Parameter ``arcNumber``:
    indicates which normal arc of the given type is referred to. Arcs
    of a given type (where *arcFace* and *arcVertex* together define
    the arc type) are numbered starting at 0 from the tetrahedron
    vertex outwards.

Returns:
    a pair (*discType*, *discNumber*), where *discType* gives the disc
    type of the normal disc that meets the given normal arc (between 0
    and 9 inclusive), and *discNumber* indicates which normal disc of
    the returned disc type (``discType``) meets the given normal arc
    (between 0 and ``nDiscs(discType)-1`` inclusive).)doc";

// Docstring regina::python::doc::DiscSetTet::nDiscs
static constexpr const char nDiscs[] =
R"doc(Determines the number of discs of the given type inside this
tetrahedron.

Parameter ``type``:
    the disc type to examine; this should be between 0 and 9
    inclusive. Disc types are outlined in the DiscSpec class notes

Returns:
    the number of discs of the given type inside this tetrahedron.)doc";

}; // struct DiscSetTet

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
(e.g., naïve orientability or two-sidedness testing, or triangulation
of normal hypersurfaces). In such applications, if you have more discs
than can fit inside a ``size_t`` then your algorithm has no chance of
finishing within any practical time or memory bounds.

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

