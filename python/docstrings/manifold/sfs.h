/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by ../gendoc.sh.
 */

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

namespace regina::python::doc {


struct SFSFibre {

// Docstring regina::python::doc::SFSFibre::__class
static constexpr const char __class[] =
R"doc(Represents an exceptional (*alpha*, *beta*) fibre in a Seifert fibred
space.

The first parameter *alpha* must be strictly positive, and the two
parameters *alpha* and *beta* must be coprime.

Note that we allow regular fibres with *alpha* = 1, and we do not
impose range limits on *beta* (thus *beta* may be negative, or it may
be larger than *alpha*). This is to allow more flexibility in routines
such as SFSpace::insertFibre().

These objects are small enough to pass by value and swap with
std::swap(), with no need for any specialised move operations or swap
functions.)doc";

// Docstring regina::python::doc::SFSFibre::__cmp
static constexpr const char __cmp[] =
R"doc(Compares two exceptional fibres. Fibres are ordered first by *alpha*
and then by *beta*.

This generates all of the usual comparison operators, including ``<``,
``<=``, ``>``, and ``>=``.

Python:
    This spaceship operator ``x <=> y`` is not available, but the
    other comparison operators that it generates _are_ available.

Returns:
    the result of the comparison between this and the given fibre.)doc";

// Docstring regina::python::doc::SFSFibre::__copy
static constexpr const char __copy[] = R"doc(Creates a new exceptional fibre that is a clone of the given fibre.)doc";

// Docstring regina::python::doc::SFSFibre::__default
static constexpr const char __default[] = R"doc(Creates a new uninitialised exceptional fibre.)doc";

// Docstring regina::python::doc::SFSFibre::__eq
static constexpr const char __eq[] =
R"doc(Determines if this and the given exceptional fibre are identical. This
requires both fibres to have the same values for *alpha* and the same
values for *beta*.

Returns:
    ``True`` if and only if this and the given fibre are identical.)doc";

// Docstring regina::python::doc::SFSFibre::__init
static constexpr const char __init[] =
R"doc(Creates a new exceptional fibre with the given parameters.

Parameter ``alpha``:
    the first parameter (the index) of this exceptional fibre; this
    must be strictly positive.

Parameter ``beta``:
    the second parameter of this exceptional fibre; this must have no
    common factors with the first parameter *alpha*.)doc";

}; // struct SFSFibre

struct SFSPartialReflector {

// Docstring regina::python::doc::SFSPartialReflector::__class
static constexpr const char __class[] =
R"doc(Represents a partial reflector boundary in the base orbifold of a
Seifert fibred space.

In other words, this is a boundary component of the base orbifold
which contains some number of reflector arcs, interspersed with
ordinary boundary arcs.

For flexibility, we allow the number of reflector arcs to be zero,
which just corresponds to an ordinary puncture in the base orbifold.

These objects are small enough to pass by value and swap with
std::swap(), with no need for any specialised move operations or swap
functions.)doc";

// Docstring regina::python::doc::SFSPartialReflector::__cmp
static constexpr const char __cmp[] =
R"doc(Compares two partial reflector boundaries.

Partial reflectors are ordered first by whether they are twisted, with
untwisted partial reflectors ordered before twisted ones, and then by
the number of reflector arcs.

This generates all of the usual comparison operators, including ``<``,
``<=``, ``>``, and ``>=``.

Python:
    This spaceship operator ``x <=> y`` is not available, but the
    other comparison operators that it generates _are_ available.

Returns:
    the result of the comparison between this and the given partial
    reflector.)doc";

// Docstring regina::python::doc::SFSPartialReflector::__copy
static constexpr const char __copy[] =
R"doc(Creates a new partial reflector boundary that is a clone of the given
partial reflector.)doc";

// Docstring regina::python::doc::SFSPartialReflector::__default
static constexpr const char __default[] =
R"doc(Creates a new untwisted partial reflector boundary with exactly one
reflector arc.)doc";

// Docstring regina::python::doc::SFSPartialReflector::__eq
static constexpr const char __eq[] =
R"doc(Determines if this and the given partial reflector boundary are
identical.

This requires that this partial reflector is twisted if and only if
the given one is twisted, and also that the two partial reflectors
have the same numbers of reflector arcs.

Returns:
    ``True`` if and only if this and the given partial reflector
    boundary are identical.)doc";

// Docstring regina::python::doc::SFSPartialReflector::__init
static constexpr const char __init[] =
R"doc(Creates a new partial reflector boundary with the given properties.

Parameter ``twisted``:
    ``True`` if the partial reflector boundary should be twisted, or
    ``False`` if it should be untwisted.

Parameter ``reflectorArcs``:
    the number of reflector arcs in the partial reflector boundary.)doc";

}; // struct SFSPartialReflector

struct SFSpace {

// Docstring regina::python::doc::SFSpace::__class
static constexpr const char __class[] =
R"doc(Represents a general Seifert fibred space, which may be orientable or
non-orientable.

Punctures, reflector circles, and partial reflectors (that is,
boundary components with reflector arcs) in the base orbifold are all
supported.

Any Seifert fibred space can be placed into one of the eight bundle
types ``o``, ``o1``, ``o2``, ``n``, ``n1``, ``n2``, ``n3`` and ``n4``,
as detailed in "On the complexity of non-orientable Seifert fibre
spaces", A. Cattabriga, S. Matveev, M. Mulazzani, and T. Nasybullov,
Indiana University Mathematics Journal, 69(2):pp. 421-451, 2020. These
bundle types describe a canonical circle bundle associated to the
Seifert fibred space, obtained by deleting small regular
neighbourhoods of the following:

* each exceptional fibre (these correspond to cone points in the base
  orbifold);

* each exceptional torus or Klein bottle (these correspond,
  respectively, to untwisted or twisted reflector circles in the base
  orbifold);

* each exceptional annulus (these correspond to reflector arcs in the
  base orbifold);

* if the obstruction *b* is nonzero, a single ``(1,b)`` fibre.

For brevity, the documentation for this class often uses the following
non-standard terminology when discussing these bundle types:

* We refer to the base surface of the canonical circle bundle as the
  _core surface_.

* If the core surface is orientable with ``g`` handles and ``n``
  boundary components, then we fix ``2g + n`` standard generators for
  the first homology, with ``2g`` _handle generators_ and ``n``
  _boundary generators_.

* If the core surface is non-orientable with ``g`` crosscaps and ``n``
  boundary components, then we fix ``g + n`` standard generators for
  the first homology, with ``g`` _crosscap generators_ and ``n``
  _boundary generators_.

The bundle type specifies whether the core surface is orientable, and
how many of its generators give fibre-reversing paths in the
3-manifold.

When describing punctures, reflector circles, and partial reflectors,
a _twisted_ boundary is one that gives a fibre-reversing path, and an
_untwisted_ boundary is one around which the direction of fibres is
preserved.

Exceptional fibres are sorted first by *alpha* (the index) and then by
*beta*. Partial reflectors are sorted first by whether they are
twisted (with the untwisted ones ordered before the twisted ones), and
then by the number of reflector arcs. The obstruction constant *b* is
stored separately, though in output routines such as name() and
structure() it is merged in with the exceptional fibres. Specifically,
it is merged in with the *beta* of the final exceptional fibre
(replacing it with ``beta + b.alpha``), or if there are no exceptional
fibres then it is presented as a single (1,b) fibre.

The optional ``Manifold<3>`` routine isHyperbolic() is implemented
always for this class. The optional routines
``Manifold<3>::homology()`` and ``Manifold<3>::construct()`` are only
implemented in some cases: homology() is implemented if and only if
the base orbifold has no punctures and no reflector arcs (but
reflector circles are allowed), and construct() is implemented if and
only if the Seifert fibred space is orientable.

This class implements C++ move semantics and adheres to the C++
Swappable requirement. It is designed to avoid deep copies wherever
possible, even when passing or returning objects by value. Note,
however, that SFSpace still requires a non-trivial (but constant
sized) amount of data to be copied even in a move operation.

.. warning::
    The parameter reduction algorithm, as implemented by
    ``SFSpace::reduce()``, has changed in Regina 8.0. Consequently,
    you may see different names reported for Seifert fibred spaces
    and/or graph manifolds, and ``reduce()`` may give you a different
    representation of your space from earlier versions of Regina.

.. warning::
    In Regina 7.4.1 and earlier, instead of the eight bundle types
    described above, Seifert fibred spaces were placed into one of
    eleven classes as follows:

    * If the base orbifold had no punctures or reflector circles, then
      the Seifert fibred space was placed into one of the six classes
      ``o1``, ``o2``, ``n1``, ``n2``, ``n3`` and ``n4``, as detailed
      on page 88 of "Seifert Manifolds", Peter Orlik, Springer-Verlag,
      1972 (but see the related warning in the Class enumeration
      notes). These old classes are essentially equivalent to the
      corresponding new bundle types.

    * If the base orbifold had punctures and/or reflector circles,
      then the Seifert fibred space was placed into one of five
      simplified classes ``bo1``, ``bo2``, ``bn1``, ``bn2`` and
      ``bn3``. These classes were not standard terminology (i.e., they
      were created explicitly for Regina), and generally they did not
      provide enough information to uniquely identify the 3-manifold.

Author:
    B.B., Alex He)doc";

// Docstring regina::python::doc::SFSpace::__cmp
static constexpr const char __cmp[] =
R"doc(Compares representations of two Seifert fibred spaces according to an
aesthetic ordering.

The only purpose of this routine is to implement a consistent ordering
of Seifert fibred space representations. The specific ordering used is
purely aesthetic on the part of the author, and is subject to change
in future versions of Regina.

It does not matter whether the two spaces are homeomorphic; this
routine compares the specific _representations_ of these spaces (and
so in particular, different representations of the same Seifert fibred
space will be ordered differently).

This operator generates all of the usual comparison operators,
including ``<``, ``<=``, ``>``, and ``>=``.

Python:
    This spaceship operator ``x <=> y`` is not available, but the
    other comparison operators that it generates _are_ available.

Parameter ``rhs``:
    the other representation to compare this with.

Returns:
    a result that indicates how this and the given Seifert fibred
    space representation should be ordered with respect to each other.)doc";

// Docstring regina::python::doc::SFSpace::__copy
static constexpr const char __copy[] = R"doc(Creates a new copy of the given Seifert fibred space.)doc";

// Docstring regina::python::doc::SFSpace::__default
static constexpr const char __default[] =
R"doc(Creates a new Seifert fibred space with base orbifold the 2-sphere, no
exceptional fibres, and obstruction constant 0.

In other words, the manifold will be ``S2 x S1``.)doc";

// Docstring regina::python::doc::SFSpace::__eq
static constexpr const char __eq[] =
R"doc(Determines whether this and the given object contain precisely the
same presentations of the same Seifert fibred space.

This routine does _not_ test for homeomorphism. Instead it compares
the exact presentations, including the precise details of the base
orbifold and the exact parameters of the exceptional fibres, and
determines whether or not these _presentations_ are identical. If you
have two different presentations of the same Seifert fibred space,
they will be treated as not equal by this routine.

Parameter ``compare``:
    the presentation with which this will be compared.

Returns:
    ``True`` if and only if this and the given object contain
    identical presentations of the same Seifert fibred space.)doc";

// Docstring regina::python::doc::SFSpace::__init
static constexpr const char __init[] =
R"doc(Creates a new Seifert fibred space of the given bundle type with the
given base orbifold, no exceptional fibres, and obstruction constant
0.

Precondition:
    If *bundleType* is ``o2``, ``n``, ``n1``, or ``n2``, then ``genus
    >= 1``.

Precondition:
    If *bundleType* is ``n3``, then ``genus >= 2``.

Precondition:
    If *bundleType* is ``n4``, then ``genus >= 3``.

Precondition:
    ``puncturesTwisted + reflectorsTwisted`` is even.

Precondition:
    If ``puncturesTwisted + reflectorsTwisted > 0``, then *bundleType*
    is either ``o`` or ``n``. Otherwise, *bundleType* is either
    ``o1``, ``o2``, ``n1``, ``n2``, ``n3``, or ``n4``.

Exception ``FailedPrecondition``:
    One of the preconditions above is not satisfied.

Parameter ``bundleType``:
    indicates whether the base orbifold is orientable, and gives
    information about fibre-reversing paths in the 3-manifold. See the
    SFSpace class notes and the BundleType enumeration notes for
    details.

Parameter ``genus``:
    the genus of the base orbifold (the number of tori or projective
    planes that it contains). Note that for non-orientable base
    surfaces, this is the non-orientable genus.

Parameter ``punctures``:
    the number of untwisted ordinary boundary components of the base
    orbifold. Here "ordinary" means that the puncture gives rise to a
    real 3-manifold boundary (i.e., this is not a reflector circle of
    the base orbifold).

Parameter ``puncturesTwisted``:
    the number of twisted ordinary boundary components of the base
    orbifold. Here "ordinary" means that the puncture gives rise to a
    real 3-manifold boundary (i.e., this is not a reflector circle of
    the base orbifold).

Parameter ``reflectors``:
    the number of untwisted reflector circles of the base orbifold.
    These are in addition to the ordinary boundary components
    described by *punctures*.

Parameter ``reflectorsTwisted``:
    the number of twisted reflector circles of the base orbifold.
    These are in addition to the ordinary boundary components
    described by *puncturesTwisted*.)doc";

// Docstring regina::python::doc::SFSpace::__init_2
static constexpr const char __init_2[] =
R"doc(Creates a new Seifert fibred space of the given bundle type with the
given base orbifold (including partial reflectors), no exceptional
fibres, and obstruction constant 0.

Partial reflectors with zero reflector arcs are allowed, but this
constructor will automatically reassign these as punctures of the base
orbifold.

Precondition:
    If *bundleType* is ``o2``, ``n``, ``n1``, or ``n2``, then ``genus
    >= 1``.

Precondition:
    If *bundleType* is ``n3``, then ``genus >= 2``.

Precondition:
    If *bundleType* is ``n4``, then ``genus >= 3``.

Precondition:
    The total number of twisted boundaries in the base orbifold is
    even.

Precondition:
    If the base orbifold has any twisted boundaries at all, then
    *bundleType* is either ``o`` or ``n``. Otherwise, *bundleType* is
    either ``o1``, ``o2``, ``n1``, ``n2``, ``n3``, or ``n4``.

Python:
    Instead of using a pair of iterators, you should pass the partial
    reflectors using a Python list.

Exception ``FailedPrecondition``:
    One of the preconditions above is not satisfied.

Parameter ``bundleType``:
    indicates whether the base orbifold is orientable, and gives
    information about fibre-reversing paths in the 3-manifold. See the
    SFSpace class notes and the BundleType enumeration notes for
    details.

Parameter ``genus``:
    the genus of the base orbifold (the number of tori or projective
    planes that it contains). Note that for non-orientable base
    surfaces, this is the non-orientable genus.

Parameter ``punctures``:
    the number of untwisted ordinary boundary components of the base
    orbifold. Here "ordinary" means that the puncture gives rise to a
    real 3-manifold boundary (i.e., this is not a reflector circle of
    the base orbifold).

Parameter ``puncturesTwisted``:
    the number of twisted ordinary boundary components of the base
    orbifold. Here "ordinary" means that the puncture gives rise to a
    real 3-manifold boundary (i.e., this is not a reflector circle of
    the base orbifold).

Parameter ``reflectors``:
    the number of untwisted reflector circles of the base orbifold.
    These are in addition to the ordinary boundary components
    described by *punctures*.

Parameter ``reflectorsTwisted``:
    the number of twisted reflector circles of the base orbifold.
    These are in addition to the ordinary boundary components
    described by *puncturesTwisted*.

Parameter ``beginPartialReflectors``:
    an iterator pointing to the beginning of the list of partial
    reflectors in the base orbifold.

Parameter ``endPartialReflectors``:
    an iterator pointing past the end of the list of partial
    reflectors in the base orbifold.)doc";

// Docstring regina::python::doc::SFSpace::__init_3
static constexpr const char __init_3[] =
R"doc(Creates a new Seifert fibred space of the given bundle type with the
given base orbifold and fibres.

Partial reflectors with zero reflector arcs are allowed, but this
constructor will automatically reassign these as punctures of the base
orbifold.

Each fibre may either be an exceptional fibre (``alpha > 1``) or a
regular fibre (``alpha = 1``). If it is a regular fibre, the
obstruction constant *b* will be adjusted according to the value of
*beta*.

Exception ``FailedPrecondition``:
    One of the listed preconditions is not satisfied.

Precondition:
    If *bundleType* is ``o2``, ``n``, ``n1``, or ``n2``, then ``genus
    >= 1``.

Precondition:
    If *bundleType* is ``n3``, then ``genus >= 2``.

Precondition:
    If *bundleType* is ``n4``, then ``genus >= 3``.

Precondition:
    The total number of twisted boundaries in the base orbifold is
    even.

Precondition:
    If the base orbifold has any twisted boundaries at all, then
    *bundleType* is either ``o`` or ``n``. Otherwise, *bundleType* is
    either ``o1``, ``o2``, ``n1``, ``n2``, ``n3``, or ``n4``.

Python:
    Instead of using pairs of iterators, you should pass the partial
    reflectors and the fibres using Python lists.

Parameter ``bundleType``:
    indicates whether the base orbifold is orientable, and gives
    information about fibre-reversing paths in the 3-manifold. See the
    SFSpace class notes and the BundleType enumeration notes for
    details.

Parameter ``genus``:
    the genus of the base orbifold (the number of tori or projective
    planes that it contains). Note that for non-orientable base
    surfaces, this is the non-orientable genus.

Parameter ``punctures``:
    the number of untwisted ordinary boundary components of the base
    orbifold. Here "ordinary" means that the puncture gives rise to a
    real 3-manifold boundary (i.e., this is not a reflector circle of
    the base orbifold).

Parameter ``puncturesTwisted``:
    the number of twisted ordinary boundary components of the base
    orbifold. Here "ordinary" means that the puncture gives rise to a
    real 3-manifold boundary (i.e., this is not a reflector circle of
    the base orbifold).

Parameter ``reflectors``:
    the number of untwisted reflector circles of the base orbifold.
    These are in addition to the ordinary boundary components
    described by *punctures*.

Parameter ``reflectorsTwisted``:
    the number of twisted reflector circles of the base orbifold.
    These are in addition to the ordinary boundary components
    described by *puncturesTwisted*.

Parameter ``beginPartialReflectors``:
    an iterator pointing to the beginning of the list of partial
    reflectors in the base orbifold.

Parameter ``endPartialReflectors``:
    an iterator pointing past the end of the list of partial
    reflectors in the base orbifold.

Parameter ``beginFibres``:
    an iterator pointing to the beginning of the list of fibres.

Parameter ``endFibres``:
    an iterator pointing past the end of the list of fibres.)doc";

// Docstring regina::python::doc::SFSpace::__init_4
static constexpr const char __init_4[] =
R"doc(Deprecated constructor that creates a new Seifert fibred space of the
given class with the given base orbifold, no exceptional fibres, and
obstruction constant 0.

.. deprecated::
    This has been replaced by a constructor which uses the new
    BundleType instead of the old base Class, and which strictly
    enforces preconditions. This constructor now attempts to convert
    *baseClass* to the new BundleType where possible, and throws
    UnsolvedCase where such a conversion is not well-defined (see
    below). Moreover, this constructor now throws FailedPrecondition
    when a precondition is not satisfied; some of these preconditions
    existed previously but were not strictly enforced, while others
    are entirely new.

Precondition:
    If there are no punctures or reflector circles, then *baseClass*
    is one of the six classes ``o1``, ``o2``, ``n1``, ``n2``, ``n3``
    or ``n4``. Likewise, if there are punctures and/or reflector
    circles, then *baseClass* is one of the five classes ``bo1``,
    ``bo2``, ``bn1``, ``bn2`` or ``bn3``.

Precondition:
    If there are any twisted punctures or reflector circles, then
    *baseClass* is either ``bo2`` or ``bn3``.

Precondition:
    ``puncturesTwisted + reflectorsTwisted`` is even.

Precondition:
    If *baseClass* is ``o2``, ``n1``, ``n2``, ``bo2``, ``bn1``,
    ``bn2`` or ``bn3``, then ``genus >= 1``.

Precondition:
    If *baseClass* is ``n3``, then ``genus >= 2``.

Precondition:
    If *baseClass* is ``n4``, then ``genus >= 3``.

Exception ``FailedPrecondition``:
    One of the preconditions above is not satisfied.

Exception ``UnsolvedCase``:
    There are no twisted punctures and no twisted reflector circles,
    and *baseClass* is ``bn3``. This is because this is the one
    scenario where the old base class ``bn3`` is too ambiguous to map
    to the new (and more precise) bundle types.

Parameter ``baseClass``:
    indicates whether the base orbifold is closed and/or orientable,
    and gives information about fibre-reversing paths in the
    3-manifold. See the SFSpace class notes and the Class enumeration
    notes for details.

Parameter ``genus``:
    the genus of the base orbifold (the number of tori or projective
    planes that it contains). Note that for non-orientable base
    surfaces, this is the non-orientable genus.

Parameter ``punctures``:
    the number of untwisted ordinary boundary components of the base
    orbifold. Here "ordinary" means that the puncture gives rise to a
    real 3-manifold boundary (i.e., this is not a reflector circle of
    the base orbifold).

Parameter ``puncturesTwisted``:
    the number of twisted ordinary boundary components of the base
    orbifold. Here "ordinary" means that the puncture gives rise to a
    real 3-manifold boundary (i.e., this is not a reflector circle of
    the base orbifold).

Parameter ``reflectors``:
    the number of untwisted reflector circles of the base orbifold.
    These are in addition to the ordinary boundary components
    described by *punctures*.

Parameter ``reflectorsTwisted``:
    the number of twisted reflector circles of the base orbifold.
    These are in addition to the ordinary boundary components
    described by *puncturesTwisted*.)doc";

// Docstring regina::python::doc::SFSpace::addCrosscap
static constexpr const char addCrosscap[] =
R"doc(Inserts a new crosscap into the base orbifold.

This makes the base orbifold non-orientable, and increases its non-
orientable genus by one. It is equivalent to removing a disc from the
base orbifold and replacing it with a Mobius band.

Note that this operation may alter which of the bundle types described
by BundleType this space belongs to.

The exceptional fibres and the obstruction constant *b* are not
modified by this routine.

Parameter ``fibreReversing``:
    ``True`` if the generator of the new crosscap should give a fibre-
    reversing curve in the overall 3-manifold, or ``False`` (the
    default) if it should preserve the directions of the fibres.)doc";

// Docstring regina::python::doc::SFSpace::addHandle
static constexpr const char addHandle[] =
R"doc(Inserts a new handle into the base orbifold.

This increases the orientable genus of the base orbifold by one, or
the non-orientable genus by two. It is equivalent to removing a disc
from the base orbifold and replacing it with a punctured torus.

Note that this operation may alter which of the bundle types described
by BundleType this space belongs to.

The exceptional fibres and the obstruction constant *b* are not
modified by this routine.

Parameter ``fibreReversing``:
    ``True`` if one or both generators of the new handle should give
    fibre-reversing curves in the overall 3-manifold, or ``False``
    (the default) if both generators should preserve the directions of
    the fibres.)doc";

// Docstring regina::python::doc::SFSpace::addOrbifoldBoundary
static constexpr const char addOrbifoldBoundary[] =
R"doc(Adds new boundaries of the given types into the base orbifold. The new
boundaries may be twisted or untwisted.

Each puncture insertion is equivalent to removing a disc from the base
orbifold. In the untwisted case this results in a new torus boundary
for the 3-manifold, and in the twisted case it results in a new Klein
bottle boundary.

Each addition of a reflector circle is equivalent to removing a disc
from the base orbifold and replacing it with an annulus with one
reflector boundary. In the untwisted case, it has the effect of
removing a trivially fibred solid torus from the overall 3-manifold
and replacing it with an appropriately fibred twisted I-bundle over
the torus.

Also, in the twisted case, the total number of added punctures and
reflector circles must be even. This routine provides more flexibility
than is available from using only addPuncture() and addReflector(),
since this routine allows an odd number of new punctures provided the
number of new reflectors is also odd.

The exceptional fibres and the obstruction constant *b* are not
modified by this routine.

Exception ``InvalidArgument``:
    *twisted* is ``True`` but ``nPunctures + nReflectors`` is odd.

Parameter ``twisted``:
    ``True`` if all of the new boundaries should be twisted (i.e.,
    they should be fibre-reversing), or ``False`` if all of the new
    boundaries should be untwisted.

Parameter ``nPunctures``:
    the number of new punctures to add.

Parameter ``nReflectors``:
    the number of new reflector circles to add.)doc";

// Docstring regina::python::doc::SFSpace::addOrbifoldBoundary_2
static constexpr const char addOrbifoldBoundary_2[] =
R"doc(Adds new boundaries of the given types into the base orbifold. The new
boundaries may be twisted or untwisted.

Each puncture insertion is equivalent to removing a disc from the base
orbifold. In the untwisted case this results in a new torus boundary
for the 3-manifold, and in the twisted case it results in a new Klein
bottle boundary.

Each addition of a reflector circle is equivalent to removing a disc
from the base orbifold and replacing it with an annulus with one
reflector boundary. In the untwisted case, it has the effect of
removing a trivially fibred solid torus from the overall 3-manifold
and replacing it with an appropriately fibred twisted I-bundle over
the torus.

Each addition of a partial reflector with ``k`` reflector arcs, with
``k > 0``, is equivalent to removing a disc from the base orbifold,
and replacing it with an annulus with one boundary consisting of ``k``
reflector arcs interspersed with ``k`` ordinary boundary arcs. In the
untwisted case, it has the effect of removing a trivially fibred solid
torus from the overall 3-manifold, choosing ``k`` disjoint fibred
annuli in the new resulting torus boundary component, and attaching
``k`` product I-bundles over the Möbius band along these ``k`` fibred
annuli. In both the twisted and untwisted cases, this results in ``k``
new Klein bottle boundary components in the overall 3-manifold.

The new punctures and reflector circles will either all be twisted (if
*twisted* is ``True``), or all untwisted (if *twisted* is ``False``).
Each partial reflector may be either twisted or untwisted, entirely
independent of each other, and independent of whether *twisted* is
``True`` or ``False``. However, the total number of twisted boundaries
(including punctures, reflector circles, and partial reflectors) must
be even.

Partial reflectors with zero reflector arcs are allowed, but this
routine will automatically reassign these as punctures of the base
orbifold.

The exceptional fibres and the obstruction constant *b* are not
modified by this routine.

Exception ``InvalidArgument``:
    The total number of twisted boundaries to be added to the base
    orbifold is odd.

Python:
    Instead of using a pair of iterators, you should pass the partial
    reflectors using a Python list.

Parameter ``twisted``:
    ``True`` if all the new punctures and reflector circles should be
    twisted (i.e., they should be fibre-reversing), or ``False`` if
    they should all be untwisted.

Parameter ``nPunctures``:
    the number of new punctures to add.

Parameter ``nReflectors``:
    the number of new reflector circles to add.

Parameter ``beginPartialReflectors``:
    an iterator pointing to the beginning of the list of partial
    reflectors.

Parameter ``endPartialReflectors``:
    an iterator pointing past the end of the list of partial
    reflectors.)doc";

// Docstring regina::python::doc::SFSpace::addOrbifoldBoundary_3
static constexpr const char addOrbifoldBoundary_3[] =
R"doc(Adds new boundaries of the given types into the base orbifold. The new
boundaries may be twisted or untwisted.

Each puncture insertion is equivalent to removing a disc from the base
orbifold. In the untwisted case this results in a new torus boundary
for the 3-manifold, and in the twisted case it results in a new Klein
bottle boundary.

Each addition of a reflector circle is equivalent to removing a disc
from the base orbifold and replacing it with an annulus with one
reflector boundary. In the untwisted case, it has the effect of
removing a trivially fibred solid torus from the overall 3-manifold
and replacing it with an appropriately fibred twisted I-bundle over
the torus.

Each addition of a partial reflector with ``k`` reflector arcs, with
``k > 0``, is equivalent to removing a disc from the base orbifold,
and replacing it with an annulus with one boundary consisting of ``k``
reflector arcs interspersed with ``k`` ordinary boundary arcs. In the
untwisted case, it has the effect of removing a trivially fibred solid
torus from the overall 3-manifold, choosing ``k`` disjoint fibred
annuli in the new resulting torus boundary component, and attaching
``k`` product I-bundles over the Möbius band along these ``k`` fibred
annuli. In both the twisted and untwisted cases, this results in ``k``
new Klein bottle boundary components in the overall 3-manifold.

The new boundaries (punctures, reflector circles and partial
reflectors) will either all be twisted (if *twisted* is ``True``), or
all untwisted (is *twisted* is ``False``). In the twisted case, the
total number of added boundaries must be even.

The partial reflectors should be given as a sequence of non-negative
integers, each of which counts the number of reflector arcs in one of
the new partial reflectors. Partial reflectors with zero reflector
arcs are allowed, but this routine will automatically reassign these
as punctures of the base orbifold.

The exceptional fibres and the obstruction constant *b* are not
modified by this routine.

Exception ``InvalidArgument``:
    *twisted* is ``True`` but the total number of boundaries to be
    added to the base orbifold is odd.

Exception ``InvalidArgument``:
    the list of reflector arc counts contains signed integers, and one
    or more of these counts is negative.

Python:
    Instead of using a pair of iterators, you should pass the
    reflector arc counts as a Python list of native integers.

Parameter ``twisted``:
    ``True`` if all the new boundaries should be twisted (i.e., they
    should be fibre-reversing), or ``False`` if they should all be
    untwisted.

Parameter ``nPunctures``:
    the number of new punctures to add.

Parameter ``nReflectors``:
    the number of new reflector circles to add.

Parameter ``beginReflectorArcCounts``:
    an iterator pointing to the beginning of the list of reflector arc
    counts.

Parameter ``endReflectorArcCounts``:
    an iterator pointing past the end of the list of reflector arc
    counts.)doc";

// Docstring regina::python::doc::SFSpace::addPuncture
static constexpr const char addPuncture[] =
R"doc(Inserts one or more new punctures into the base orbifold. The
punctures may be twisted or untwisted.

Each puncture insertion is equivalent to removing a disc from the base
orbifold. In the untwisted case this results in a new torus boundary
for the 3-manifold, and in the twisted case it results in a new Klein
bottle boundary.

Also, in the twisted case, the total number of added punctures must be
even.

The exceptional fibres and the obstruction constant *b* are not
modified by this routine.

.. warning::
    In Regina 7.4.1 and earlier, this routine did not impose the
    requirement that if *twisted* is ``True`` then *nPunctures* is
    even.

Exception ``InvalidArgument``:
    *twisted* is ``True`` but *nPunctures* is odd.

Parameter ``twisted``:
    ``True`` if the new punctures should be twisted (i.e., their
    boundaries should be fibre-reversing), or ``False`` if the new
    punctures should be untwisted.

Parameter ``nPunctures``:
    the number of new punctures to insert.)doc";

// Docstring regina::python::doc::SFSpace::addReflector
static constexpr const char addReflector[] =
R"doc(Adds one or more new reflector circles to the base orbifold. The new
reflector circles may be twisted or untwisted.

Each addition of a reflector circle is equivalent to removing a disc
from the base orbifold and replacing it with an annulus with one
reflector boundary.

In the untwisted case, it has the effect of removing a trivially
fibred solid torus from the overall 3-manifold and replacing it with
an appropriately fibred twisted I-bundle over the torus.

Also, in the twisted case, the total number of added reflectors must
be even.

The exceptional fibres and the obstruction constant *b* are not
modified by this routine.

.. warning::
    In Regina 7.4.1 and earlier, this routine did not impose the
    requirement that if *twisted* is ``True`` then *nReflectors* is
    even.

Exception ``InvalidArgument``:
    *twisted* is ``True`` but *nReflectors* is odd.

Parameter ``twisted``:
    ``True`` if the new reflector circles should be twisted (i.e., the
    boundaries should be fibre-reversing), or ``False`` if the new
    reflector circles should be untwisted.

Parameter ``nReflectors``:
    the number of new reflector circles to add.)doc";

// Docstring regina::python::doc::SFSpace::baseClass
static constexpr const char baseClass[] =
R"doc(Deprecated routine which returns which of the eleven base orbifold
classes this space belongs to.

The class can be (indirectly) modified by calling addHandle(),
addCrosscap(), addPuncture() or addReflector().

For more information on the eleven predefined classes, see the SFSpace
class notes or the Class enumeration notes.

.. warning::
    Because the Class enumeration was originally defined only in the
    context where the Seifert fibred space has no partial reflectors
    (and hence no reflector arcs), this routine now throws
    NotImplemented whenever it is called on a space with one or more
    partial reflectors.

Exception ``NotImplemented``:
    This Seifert fibred space has one or more partial reflectors.

.. deprecated::
    The role of the Class enumeration has been replaced by the
    BundleType enumeration, and hence this routine has been replaced
    by the bundleType() routine. This routine now simply converts the
    BundleType into the corresponding Class.

Returns:
    the particular class to which this space belongs.)doc";

// Docstring regina::python::doc::SFSpace::baseGenus
static constexpr const char baseGenus[] =
R"doc(Returns the genus of the base orbifold. All punctures and reflector
circles in the base orbifold are ignored (i.e., they are treated as
though they had been replaced with ordinary filled discs).

The genus is the number of tori or projective planes that the base
surface is formed from. In particular, if the base surface is non-
orientable then this is the non-orientable genus.

Returns:
    the genus of the base orbifold.)doc";

// Docstring regina::python::doc::SFSpace::baseOrientable
static constexpr const char baseOrientable[] =
R"doc(Returns whether or not the base surface is orientable. Reflector
circles of the base orbifold are not considered here.

The orientability of the base surface can be (indirectly) modified by
calling addCrosscap().

Returns:
    ``True`` if and only if the base surface is orientable.)doc";

// Docstring regina::python::doc::SFSpace::bundleType
static constexpr const char bundleType[] =
R"doc(Returns which of the eight bundle types this space belongs to.

The specific bundle type indicates whether the base orbifold is
orientable, and gives information on fibre-reversing paths.

The bundle type can be (indirectly) modified by calling addHandle(),
addCrosscap(), addPuncture() or addReflector().

For more information on the eight bundle types, see the SFSpace class
notes or the BundleType enumeration notes.

Returns:
    the particular bundle type to which this space belongs.)doc";

// Docstring regina::python::doc::SFSpace::complementAllFibres
static constexpr const char complementAllFibres[] =
R"doc(Replaces each exceptional fibre of the form (*alpha*, *beta*) with a
fibre of the form (*alpha*, *alpha* - *beta*). The obstruction
constant *b* is not touched.)doc";

// Docstring regina::python::doc::SFSpace::countFibres
static constexpr const char countFibres[] =
R"doc(Returns the number of exceptional fibres in this Seifert fibred space.

Note that the obstruction parameter *b* is not included in this count.
That is, any (1,k) fibres are ignored.

Returns:
    the number of exceptional fibres.)doc";

// Docstring regina::python::doc::SFSpace::countPartialReflectors
static constexpr const char countPartialReflectors[] =
R"doc(Returns the total number of partial reflector boundaries of the base
orbifold.

This includes both twisted and untwisted partial reflectors.

Returns:
    the total number of partial reflectors.)doc";

// Docstring regina::python::doc::SFSpace::countPartialReflectors_2
static constexpr const char countPartialReflectors_2[] =
R"doc(Returns the number of partial reflector boundaries of the given type
in the base orbifold.

This either counts only twisted partial reflectors, or only untwisted
partial reflectors.

Parameter ``twisted``:
    ``True`` if only twisted partial reflectors should be counted
    (those that give fibre-reversing paths), or ``False`` if only
    untwisted partial reflectors should be counted.

Returns:
    the number of partial reflectors of the given type.)doc";

// Docstring regina::python::doc::SFSpace::fibre
static constexpr const char fibre[] =
R"doc(Returns the requested exceptional fibre. Fibres are stored in sorted
order by *alpha* (the index) and then by *beta*. See the SFSpace class
notes for details.

.. warning::
    This routine takes linear time (specifically, linear in the
    argument *which*). If you need to iterate through all fibres, use
    fibres() instead.

Parameter ``which``:
    determines which fibre to return; this must be between 0 and
    ``countFibres() - 1`` inclusive.

Returns:
    the requested fibre.)doc";

// Docstring regina::python::doc::SFSpace::fibreCount
static constexpr const char fibreCount[] =
R"doc(Deprecated function that returns the number of exceptional fibres in
this Seifert fibred space.

Note that the obstruction parameter *b* is not included in this count.
That is, any (1,k) fibres are ignored.

.. deprecated::
    This function has been renamed to countFibres().

Returns:
    the number of exceptional fibres.)doc";

// Docstring regina::python::doc::SFSpace::fibreNegating
static constexpr const char fibreNegating[] =
R"doc(Returns whether or not we can negate an exceptional fibre by passing
it around the interior of the base orbifold. That is, this routine
determines whether a (*p*, *q*) exceptional fibre can become a (*p*,
-*q*) exceptional fibre simply by sliding it around.

This is possible if either

* the base orbifold has an orientation-reversing loop that does not
  reverse fibres in the 3-manifold, or

* the base orbifold has an orientation-preserving loop that does
  reverse fibres in the 3-manifold.

Note that reflector circles, whilst making the overall 3-manifold
3-manifold non-orientable, have no bearing on the outcome of this
routine.

Returns:
    ``True`` if and only an exceptional fibre can be reflected as
    described above.)doc";

// Docstring regina::python::doc::SFSpace::fibreReversing
static constexpr const char fibreReversing[] =
R"doc(Returns whether or not this space contains any fibre-reversing paths.

Returns:
    ``True`` if and only if a fibre-reversing path exists.)doc";

// Docstring regina::python::doc::SFSpace::fibres
static constexpr const char fibres[] =
R"doc(Returns an object that allows iteration through (but _not_ random
access to) all exceptional fibres.

The object that is returned is lightweight, and can be happily copied
by value. The C++ type of the object is subject to change, so C++
users should use ``auto`` (just like this declaration does).

The returned object is guaranteed to be a lightweight view type from
the ``std::ranges`` library, which means it supports range-based
``for`` loops. For example:

```
for (const SFSFibre& f : sfs.fibres()) { ... }
```

The object that is returned will remain up-to-date and valid for as
long as this Seifert fibred space exists: even as fibres are added
and/or removed, it will always reflect the fibres that are currently
in the space. Nevertheless, it is recommended to treat this object as
temporary only, and to call fibres() again each time you need it.

Returns:
    access to the list of all exceptional fibres.)doc";

// Docstring regina::python::doc::SFSpace::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the two given Seifert fibred spaces.

This global routine simply calls SFSpace::swap(); it is provided so
that SFSpace meets the C++ Swappable requirements.

Parameter ``a``:
    the first space whose contents should be swapped.

Parameter ``b``:
    the second space whose contents should be swapped.)doc";

// Docstring regina::python::doc::SFSpace::insertFibre
static constexpr const char insertFibre[] =
R"doc(Adds the given fibre to this Seifert fibred space.

This may be an exceptional fibre (*alpha* > 1) or it may be a regular
fibre (*alpha* = 1). If it is a regular fibre, the obstruction
constant *b* will be adjusted according to the value of *beta*.

Note that there is no restriction on the range of the second parameter
*beta*. If it is out of the usual range 0 ≤ *beta* < *alpha*, it will
be pulled back into this range and the excess will be pushed into the
obstruction constant *b*.

Exception ``InvalidArgument``:
    *alpha* is zero.

Parameter ``fibre``:
    the fibre to insert. The first parameter of this fibre (i.e., its
    index) must be strictly positive, and the two parameters of this
    fibre must be coprime.)doc";

// Docstring regina::python::doc::SFSpace::insertFibre_2
static constexpr const char insertFibre_2[] =
R"doc(Adds the given fibre to this Seifert fibred space.

This may be an exceptional fibre (*alpha* > 1) or it may be a regular
fibre (*alpha* = 1). If it is a regular fibre, the obstruction
constant *b* will be adjusted according to the value of *beta*.

Note that there is no restriction on the range of the second parameter
*beta*. If it is out of the usual range 0 ≤ *beta* < *alpha*, it will
be pulled back into this range and the excess will be pushed into the
obstruction constant *b*.

Exception ``InvalidArgument``:
    *alpha* is zero.

Parameter ``alpha``:
    the first parameter (i.e., the index) of the fibre to insert; this
    must be strictly positive.

Parameter ``beta``:
    the second parameter of the fibre to insert; this must have no
    common factors with the first parameter *alpha*.)doc";

// Docstring regina::python::doc::SFSpace::insertFibres
static constexpr const char insertFibres[] =
R"doc(Adds the given fibres to this Seifert fibred space.

Each fibre may either be an exceptional fibre (*alpha* > 1) or a
regular fibre (*alpha* = 1). If it is a regular fibre, the obstruction
constant *b* will be adjusted according to the value of *beta*.

For each fibre, the two parameters *alpha* and *beta* must be coprime.

Note that there is no restriction on the range of the second parameter
*beta* of each fibre. If it is out of the usual range 0 ≤ *beta* <
*alpha*, it will be pulled back into this range and the excess will be
pushed into the obstruction constant *b*.

Exception ``InvalidArgument``:
    There is some fibre for which *alpha* is zero.

Python:
    Instead of using a pair of iterators, you should pass the fibres
    as a Python list.

Parameter ``beginFibres``:
    an iterator pointing to the beginning of the list of fibres to
    insert.

Parameter ``endFibres``:
    an iterator pointing past the end of the list of fibres to insert.)doc";

// Docstring regina::python::doc::SFSpace::isLensSpace
static constexpr const char isLensSpace[] =
R"doc(Determines if this Seifert fibred space is a Lens space.

Returns:
    a structure containing the details of this Lens space, or ``None``
    if this is not a Lens space.)doc";

// Docstring regina::python::doc::SFSpace::obstruction
static constexpr const char obstruction[] =
R"doc(Returns the obstruction constant *b* for this Seifert fibred space.

The obstruction constant corresponds to the insertion of an additional
(1,*b*) fibre. It can be modified by calling insertFibre() with a
value of *alpha* = 1. It will also be modified whenever insertFibre()
is called with *beta* out of range (*beta* < 0 or *beta* ≥ *alpha*),
since each exceptional fibre must be stored in standard form (0 ≤
*beta* < *alpha*).

Returns:
    the obstruction constant *b*.)doc";

// Docstring regina::python::doc::SFSpace::partialReflector
static constexpr const char partialReflector[] =
R"doc(Returns the requested partial reflector boundary of the given type.

This either accesses the list of twisted partial reflectors, or the
list of untwisted partial reflectors. Within each of these lists,
partial reflectors are stored in sorted order by the number of
reflector arcs. See the SFSpace and SFSPartialReflector class notes
for details.

.. warning::
    This routine takes linear time (specifically, linear in the
    argument *which*). If you need to iterate through all partial
    reflectors of the given type, use partialReflectors() instead.

Parameter ``twisted``:
    ``True`` if the partial reflector should be twisted (that is,
    gives a fibre-reversing path), or ``False`` if it should be
    untwisted.

Parameter ``which``:
    determines which partial reflector to return; this must be between
    0 and ``countPartialReflectors(twisted) - 1`` inclusive.

Returns:
    the requested partial reflector.)doc";

// Docstring regina::python::doc::SFSpace::partialReflectors
static constexpr const char partialReflectors[] =
R"doc(Returns an object that allows iteration through (but _not_ random
access to) all partial reflector boundaries of the given type.

The object that is returned is lightweight, and can be happily copied
by value. The C++ type of the object is subject to change, so C++
users should use ``auto`` (just like this declaration does).

The returned object is guaranteed to be a lightweight view type from
the ``std::ranges`` library, which means it supports range-based
``for`` loops. For example:

```
for (const SFSPartialReflector& p : sfs.partialReflectors(twisted)) {
    ...
}
```

The object that is returned will remain up-to-date and valid for as
long as this Seifert fibred space exists: even as partial reflectors
are added and/or removed, it will always reflect the partial
reflectors that are currently in the space. Nevertheless, it is
recommended to treat this object as temporary only, and to call
partialReflectors() again each time you need it.

Returns:
    access to the list of all partial reflectors of the given type.)doc";

// Docstring regina::python::doc::SFSpace::punctures
static constexpr const char punctures[] =
R"doc(Returns the total number of punctures in the base orbifold. In other
words, this routine returns the total number of real torus or Klein
bottle boundary components in the overall 3-manifold.

Note that reflector circles on the base orbifold are _not_ counted
here; only the ordinary boundary components that give rise to real
3-manifold boundaries are included.

Both untwisted and twisted punctures (giving rise to torus and Klein
bottle boundaries respectively in the 3-manifold) are counted by this
routine.

Returns:
    the total number of punctures.)doc";

// Docstring regina::python::doc::SFSpace::punctures_2
static constexpr const char punctures_2[] =
R"doc(Returns the number of punctures of the given type in the base
orbifold. In other words, this routine returns the number of real
boundary components of the given type in the overall 3-manifold.

This routine either counts only twisted punctures (which give rise to
Klein bottle boundaries), or only untwisted punctures (which give rise
to torus boundaries).

Either way, reflector circles on the base orbifold are _not_ counted
here; only ordinary boundary components that give rise to to real
3-manifold boundaries are considered.

Parameter ``twisted``:
    ``True`` if only twisted punctures should be counted (those that
    give fibre-reversing paths and Klein bottle boundaries), or
    ``False`` if only untwisted punctures should be counted (those
    that are fibre-preserving and give torus boundaries).

Returns:
    the number of punctures of the given type.)doc";

// Docstring regina::python::doc::SFSpace::reduce
static constexpr const char reduce[] =
R"doc(Reduces the parameters of this Seifert fibred space to a simpler form
if possible, without changing the underlying fibration.

In some cases the parameters of the Seifert fibred space may be
simplified by taking a mirror image of the entire 3-manifold. The
argument *mayReflect* signifies whether this is allowed.

This routine will not change the curves made by the fibres and the
base orbifold on any boundary components (i.e., boundaries caused by
punctures in the base orbifold).

.. warning::
    The behaviour of this routine has changed as of Regina 8.0.
    Specifically, this routine now reduces the obstruction constant to
    zero whenever the base orbifold has at least one puncture (whether
    twisted or untwisted).

.. warning::
    If *mayReflect* is ``True`` then the entire 3-manifold might be
    replaced with its mirror image, in which case any subsequent
    modifications (such as inserting additional fibres or altering the
    base orbifold) may give unexpected results.

Parameter ``mayReflect``:
    ``True`` if we are allowed to take a mirror image of the entire
    3-manifold, or ``False`` if we are not.)doc";

// Docstring regina::python::doc::SFSpace::reflect
static constexpr const char reflect[] =
R"doc(Replaces this space with its mirror image. Specifically, all
exceptional fibres and the obstruction constant *b* will be negated.
Note that the obstruction constant will generally undergo further
change as the exceptional fibres are standardised into the usual 0 ≤
*beta* < *alpha* form.

This routine will not change the curves made by the fibres and the
base orbifold on any boundary components (i.e., boundaries caused by
punctures in the base orbifold), with the exception that each base
curve will be reflected.

.. warning::
    The space is _not_ reduced after reflecting. It may be that the
    space can be further simplified (especially in the case of non-
    orientable manifolds).)doc";

// Docstring regina::python::doc::SFSpace::reflectors
static constexpr const char reflectors[] =
R"doc(Returns the total number of reflector circles of the base orbifold.
This includes both twisted and untwisted reflector circles.

Returns:
    the total number of reflector circles.)doc";

// Docstring regina::python::doc::SFSpace::reflectors_2
static constexpr const char reflectors_2[] =
R"doc(Returns the number of reflector circles of the given type in the base
orbifold. This either counts only twisted reflector circles, or only
untwisted reflector circles.

Parameter ``twisted``:
    ``True`` if only twisted reflector circles should be counted
    (those that give fibre-reversing paths), or ``False`` if only
    untwisted reflector circles should be counted.

Returns:
    the number of reflector circles of the given type.)doc";

// Docstring regina::python::doc::SFSpace::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given Seifert fibred space.

Parameter ``other``:
    the space whose contents should be swapped with this.)doc";

struct BundleType {

// Docstring regina::python::doc::SFSpace::BundleType::__class
static constexpr const char __class[] = R"doc(The eight possible bundle types for a Seifert fibred space.)doc";

// Docstring regina::python::doc::SFSpace::BundleType::n
static constexpr const char n[] =
R"doc(Indicates that the core surface is non-orientable, and that at least
one of its boundary generators gives a fibre-reversing path.

Each fibre-reversing path arising from a boundary generator
corresponds to either a twisted puncture, a twisted reflector circle,
or a twisted partial reflector.)doc";

// Docstring regina::python::doc::SFSpace::BundleType::n1
static constexpr const char n1[] =
R"doc(Indicates that the core surface is non-orientable, that none of its
crosscap generators give fibre-reversing paths, and also that none of
its boundary generators give fibre-reversing paths.

The condition on the boundary generators means that the base orbifold
cannot have any twisted punctures, twisted reflector circles, or
twisted partial reflectors.)doc";

// Docstring regina::python::doc::SFSpace::BundleType::n2
static constexpr const char n2[] =
R"doc(Indicates that the core surface is non-orientable, that all of its
crosscap generators give fibre-reversing paths, but that none of its
boundary generators give fibre-reversing paths.

The condition on the boundary generators means that the base orbifold
cannot have any twisted punctures, twisted reflector circles, or
twisted partial reflectors.)doc";

// Docstring regina::python::doc::SFSpace::BundleType::n3
static constexpr const char n3[] =
R"doc(Indicates that the core surface is non-orientable, that it has non-
orientable genus at least two, that all but one of its crosscap
generators give fibre-reversing paths, and that none of its boundary
generators give fibre-reversing paths.

The condition on the boundary generators means that the base orbifold
cannot have any twisted punctures, twisted reflector circles, or
twisted partial reflectors.)doc";

// Docstring regina::python::doc::SFSpace::BundleType::n4
static constexpr const char n4[] =
R"doc(Indicates that the core surface is non-orientable, that it has non-
orientable genus at least three, that all but two of its crosscap
generators give fibre-reversing paths, and that none of its boundary
generators give fibre-reversing paths.

The condition on the boundary generators means that the base orbifold
cannot have any twisted punctures, twisted reflector circles, or
twisted partial reflectors.)doc";

// Docstring regina::python::doc::SFSpace::BundleType::o
static constexpr const char o[] =
R"doc(Indicates that the core surface is orientable, and that at least one
of its boundary generators gives a fibre-reversing path.

Each fibre-reversing path arising from a boundary generator
corresponds to either a twisted puncture, a twisted reflector circle,
or a twisted partial reflector.)doc";

// Docstring regina::python::doc::SFSpace::BundleType::o1
static constexpr const char o1[] =
R"doc(Indicates that the core surface is orientable, that none of its handle
generators give fibre-reversing paths, and also that none of its
boundary generators give fibre-reversing paths.

The condition on the boundary generators means that the base orbifold
cannot have any twisted punctures, twisted reflector circles, or
twisted partial reflectors.)doc";

// Docstring regina::python::doc::SFSpace::BundleType::o2
static constexpr const char o2[] =
R"doc(Indicates that the core surface is orientable, that all of its handle
generators give fibre-reversing paths, but that none of its boundary
generators give fibre-reversing paths.

The condition on the boundary generators means that the base orbifold
cannot have any twisted punctures, twisted reflector circles, or
twisted partial reflectors.)doc";

}; // struct BundleType

struct Class {

// Docstring regina::python::doc::SFSpace::Class::__class
static constexpr const char __class[] =
R"doc(A deprecated enumeration of the six classes ``o1``, ``o2``, ``n1``,
``n2``, ``n3``, ``n4`` for base orbifolds without boundaries, plus
five classes `bo1, ``b02``, ``bn1``, ``bn2``, ``bn3`` for base
orbifolds with boundaries.

.. deprecated::
    As of Regina 8.0, the SFSpace class now works with the eight
    bundle types described by the BundleType enumeration. These old
    class types are kept only for backward compatibility, and are not
    used internally at all.

.. warning::
    In Regina 7.4.1 and earlier, although the implementation correctly
    followed the conventions of Orlik [1972], some of the
    documentation described these conventions incorrectly. In detail:

    * It was previously stated that for a base orbifold of class
      ``n3``, "precisely one of its generators gives a fibre-reversing
      path". This should instead have said "all but one of its
      generators give fibre-reversing paths".

    * It was previously stated that for a base orbifold of class
      ``n4``, "precisely two of its generators gives a fibre-reversing
      path". This should instead have said "all but two of its
      generators give fibre-reversing paths". These inconsistencies in
      the documentation have been fixed as of Regina 8.0.)doc";

// Docstring regina::python::doc::SFSpace::Class::bn1
static constexpr const char bn1[] =
R"doc(Indicates that the base orbifold contains punctures and/or reflector
circles, that it is non-orientable, and that it contains no fibre-
reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::bn2
static constexpr const char bn2[] =
R"doc(Indicates that the base orbifold contains punctures and/or reflector
circles, that it is non-orientable, and that its fibre-reversing paths
correspond precisely to its orientation-reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::bn3
static constexpr const char bn3[] =
R"doc(Indicates that the base orbifold contains punctures and/or reflector
circles, that it is non-orientable, that it contains at least one
fibre-reversing path, and that its fibre-reversing paths do not
correspond precisely to its orientation-reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::bo1
static constexpr const char bo1[] =
R"doc(Indicates that the base orbifold contains punctures and/or reflector
circles, that it is orientable, and that it contains no fibre-
reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::bo2
static constexpr const char bo2[] =
R"doc(Indicates that the base orbifold contains punctures and/or reflector
circles, that it is orientable, and that it contains at least one
fibre-reversing path.)doc";

// Docstring regina::python::doc::SFSpace::Class::n1
static constexpr const char n1[] =
R"doc(Indicates that the base orbifold is non-orientable with no punctures
or reflector circles, and that none of its generators give fibre-
reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::n2
static constexpr const char n2[] =
R"doc(Indicates that the base orbifold is non-orientable with no punctures
or reflector circles, and that all of its generators give fibre-
reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::n3
static constexpr const char n3[] =
R"doc(Indicates that the base orbifold is non-orientable with no punctures
or reflector circles, that it has non-orientable genus at least two,
and that all but one of its generators give fibre-reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::n4
static constexpr const char n4[] =
R"doc(Indicates that the base orbifold is non-orientable with no punctures
or reflector circles, that it has non-orientable genus at least three,
and that all but two of its generators give fibre-reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::o1
static constexpr const char o1[] =
R"doc(Indicates that the base orbifold is orientable with no punctures or
reflector circles, and that none of its generators give fibre-
reversing paths.)doc";

// Docstring regina::python::doc::SFSpace::Class::o2
static constexpr const char o2[] =
R"doc(Indicates that the base orbifold is orientable with no punctures or
reflector circles, and that all of its generators give fibre-reversing
paths.)doc";

}; // struct Class

}; // struct SFSpace

} // namespace regina::python::doc

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif

