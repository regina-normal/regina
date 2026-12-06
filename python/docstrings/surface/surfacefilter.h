/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by ../gendoc.sh.
 */

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

namespace regina::python::doc {


struct SurfaceFilter {

// Docstring regina::python::doc::SurfaceFilter::__class
static constexpr const char __class[] =
R"doc(A packet that accepts or rejects normal surfaces. Different subclasses
of SurfaceFilter represent different filtering methods.

When deriving classes from SurfaceFilter:

* Add a new filter constant to the SurfaceFilterType enum;

* Create a new subclass *C* of SurfaceFilter, which begins with the
  REGINA_SURFACE_FILTER macro;

* Perform all tasks required for this new innate packet type *C*, as
  outlined in the Packet class documentation;

* Override the virtual function writeTextShort(), as well as all pure
  virtual functions from both the Packet and SurfaceFilter base
  classes (except for those already provided by REGINA_PACKET and
  REGINA_SURFACE_FILTER).

Like all packet types, Regina's filter types do not support C++ move
semantics, since this would interfere with the structure of the packet
tree. They do support copy construction, copy assignment and swaps,
but only in the derived filter classes (e.g., you cannot assign from
the polymorphic base class SurfaceFilter). Moreover, these operations
only copy/swap the filter content, not the packet infrastructure
(e.g., they do not touch packet labels, or the packet tree, or event
listeners).)doc";

// Docstring regina::python::doc::SurfaceFilter::accept
static constexpr const char accept[] =
R"doc(Decides whether or not the given normal surface is accepted by this
filter.

The default implementation simply returns ``True``.

Exception ``UnsolvedCase``:
    It was not possible to test whether the given surface passes this
    filter. Such situations should be rare, and where they _could_
    arise they are described in the class notes for the relevant
    SurfaceFilter subclass. See for example SurfaceFilterProperties,
    whose accept() function could throw an exception if it needs to
    filter on orientability but the given surface has normal
    coordinates that are too large to test this.

Parameter ``surface``:
    the normal surface under investigation.

Returns:
    ``True`` if and only if the given surface is accepted by this
    filter.)doc";

// Docstring regina::python::doc::SurfaceFilter::filterType
static constexpr const char filterType[] =
R"doc(Returns the unique integer ID corresponding to the filtering method
that is this particular subclass of SurfaceFilter.

Returns:
    the unique integer filtering method ID.)doc";

// Docstring regina::python::doc::SurfaceFilter::filterTypeName
static constexpr const char filterTypeName[] =
R"doc(Returns a string description of the filtering method that is this
particular subclass of SurfaceFilter.

Returns:
    a string description of this filtering method.)doc";

}; // struct SurfaceFilter

struct SurfaceFilterCombination {

// Docstring regina::python::doc::SurfaceFilterCombination::__class
static constexpr const char __class[] =
R"doc(A normal surface filter that simply combines other filters. This
filter will combine, using boolean *and* or *or*, all of the filters
that are immediate children of this packet. This packet may have
children that are not normal surface filters; such children will
simply be ignored.

If there are no immediate child filters, a normal surface will be
accepted if this is an *and* filter and rejected if this is an *or*
filter.

The only situation in which ``SurfaceFilterCombination::accept()``
could throw an exception is if one or more child filters throws an
exception.

Like all packet types, this class does not support C++ move semantics
since this would interfere with the structure of the packet tree. It
does support copy construction, copy assignment and swaps; however,
these operations only copy/swap the mathematical content, not the
packet infrastructure (e.g., they do not touch packet labels, or the
packet tree, or event listeners).)doc";

// Docstring regina::python::doc::SurfaceFilterCombination::__copy
static constexpr const char __copy[] =
R"doc(Creates a new copy of the given filter.

Like all packet types, this only copies the filter content, not the
packet infrastructure (e.g., it will not copy the packet label, it
will not clone the given packet's children, and it will not insert the
new packet into any packet tree).)doc";

// Docstring regina::python::doc::SurfaceFilterCombination::__default
static constexpr const char __default[] =
R"doc(Creates a new surface filter that accepts all normal surfaces. This
will be an *and* filter.)doc";

// Docstring regina::python::doc::SurfaceFilterCombination::__eq
static constexpr const char __eq[] =
R"doc(Determines if this and the given filter use the same boolean
operation.

Parameter ``other``:
    the filter to compare with this.

Returns:
    ``True`` if and only if this and the given filter use the same
    boolean operation.)doc";

// Docstring regina::python::doc::SurfaceFilterCombination::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the given combination filters.

This global routine simply calls SurfaceFilterCombination::swap(); it
is provided so that SurfaceFilterCombination meets the C++ Swappable
requirements.

Parameter ``a``:
    the first filter whose contents should be swapped.

Parameter ``b``:
    the second filter whose contents should be swapped.)doc";

// Docstring regina::python::doc::SurfaceFilterCombination::setUsesAnd
static constexpr const char setUsesAnd[] =
R"doc(Sets whether this is an *and* or an *or* combination.

Parameter ``value``:
    ``True`` if this is to be an *and* combination, or ``False`` if
    this is to be an *or* combination.)doc";

// Docstring regina::python::doc::SurfaceFilterCombination::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given filter.

Like all packet types, this only swaps the filter content, not the
packet infrastructure (e.g., it will not swap packet labels, or change
either packet's location in any packet tree).

Parameter ``other``:
    the filter whose contents should be swapped with this.)doc";

// Docstring regina::python::doc::SurfaceFilterCombination::usesAnd
static constexpr const char usesAnd[] =
R"doc(Determines whether this is an *and* or an *or* combination.

Returns:
    ``True`` if this is an *and* combination, or ``False`` if this is
    an *or* combination.)doc";

}; // struct SurfaceFilterCombination

struct SurfaceFilterProperties {

// Docstring regina::python::doc::SurfaceFilterProperties::__class
static constexpr const char __class[] =
R"doc(A normal surface filter that filters by basic properties of the normal
surface.

If a property of the surface (such as Euler characteristic or
orientability) cannot be determined, the surface will pass any test
based on that particular property. For instance, say a surface is
required to be both orientable and compact, and say that orientability
cannot be determined. Then the surface will be accepted solely on the
basis of whether or not it is compact.

The only situation in which ``SurfaceFilterProperties::accept()``
could throw an exception is if it is filtering on orientability but it
is unable to test whether the given surface is orientable, due to the
surface having extremely large normal coordinates. See
NormalSurface::isOrientable() for further details.

Like all packet types, this class does not support C++ move semantics
since this would interfere with the structure of the packet tree. It
does support copy construction, copy assignment and swaps; however,
these operations only copy/swap the mathematical content, not the
packet infrastructure (e.g., they do not touch packet labels, or the
packet tree, or event listeners).)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::__copy
static constexpr const char __copy[] =
R"doc(Creates a new copy of the given filter.

Like all packet types, this only copies the filter content, not the
packet infrastructure (e.g., it will not copy the packet label, it
will not clone the given packet's children, and it will not insert the
new packet into any packet tree).)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::__default
static constexpr const char __default[] = R"doc(Creates a new surface filter that accepts all normal surfaces.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::__eq
static constexpr const char __eq[] =
R"doc(Determines if this and the given filter are configured to filter on
the same set of constraints.

Even if both filters are designed to reject _every_ surface by having
an empty BoolSet for one of the boolean conditions, they will still
not compare as equal unless they use an empty BoolSet for the _same_
boolean condition(s). In other words, this test compares the precise
configurations of the filters, not their deduced behaviour.

Parameter ``other``:
    the filter to compare with this.

Returns:
    ``True`` if and only if this and the given filters are identical.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::addEulerChar
static constexpr const char addEulerChar[] =
R"doc(Adds the given Euler characteristic to the set of allowable Euler
characteristics. See eulerChars() for further details.

Parameter ``ec``:
    the new allowable Euler characteristic.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::compactness
static constexpr const char compactness[] =
R"doc(Returns the set of allowable compactness properties. Note that this is
a subset of ``{ true, false }``. Any surface whose compactness
property is not in this set will not be accepted by this filter.

Returns:
    the set of allowable compactness properties.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::countEulerChars
static constexpr const char countEulerChars[] =
R"doc(Returns the number of allowable Euler characteristics. See
eulerChars() for further details.

Returns:
    the number of allowable Euler characteristics.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::eulerChar
static constexpr const char eulerChar[] =
R"doc(Returns the allowable Euler characteristic at the given index in the
set. See eulerChars() for further details.

Parameter ``index``:
    the index in the set of allowable Euler characteristics; this must
    be between 0 and countEulerChars()-1 inclusive.

Returns:
    the requested allowable Euler characteristic.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::eulerChars
static constexpr const char eulerChars[] =
R"doc(Returns the set of allowable Euler characteristics. Any surface whose
Euler characteristic is not in this set will not be accepted by this
filter. The set will be given in ascending order with no element
repeated.

If this set is empty, all Euler characteristics will be accepted.

Returns:
    the set of allowable Euler characteristics.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the given property-based filters.

This global routine simply calls SurfaceFilterProperties::swap(); it
is provided so that SurfaceFilterProperties meets the C++ Swappable
requirements.

Parameter ``a``:
    the first filter whose contents should be swapped.

Parameter ``b``:
    the second filter whose contents should be swapped.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::orientability
static constexpr const char orientability[] =
R"doc(Returns the set of allowable orientabilities. Note that this is a
subset of ``{ true, false }``. Any surface whose orientability is not
in this set will not be accepted by this filter.

Returns:
    the set of allowable orientabilities.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::realBoundary
static constexpr const char realBoundary[] =
R"doc(Returns the set of allowable has-real-boundary properties. Note that
this is a subset of ``{ true, false }``. Any surface whose has-real-
boundary property is not in this set will not be accepted by this
filter.

Returns:
    the set of allowable has-real-boundary properties.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::removeAllEulerChars
static constexpr const char removeAllEulerChars[] =
R"doc(Empties the set of allowable Euler characteristics. See eulerChars()
for further details.

Note that this will mean that this filter will allow *any* Euler
characteristic to pass.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::removeEulerChar
static constexpr const char removeEulerChar[] =
R"doc(Removes the given Euler characteristic from the set of allowable Euler
characteristics. See eulerChars() for further details.

Note that if the allowable set is completely emptied, this filter will
allow *any* Euler characteristic to pass.

Precondition:
    The given Euler characteristic is currently in the allowable set.

Parameter ``ec``:
    the allowable Euler characteristic to remove.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::setCompactness
static constexpr const char setCompactness[] =
R"doc(Sets the set of allowable compactness properties. See compactness()
for further details.

Parameter ``value``:
    the new set of allowable compactness properties.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::setEulerChars
static constexpr const char setEulerChars[] =
R"doc(Sets the allowable Euler characteristics to be all integers in the
given iterator range. See eulerChars() for further details.

Python:
    Instead of a pair of iterators, the set of allowable Euler
    characteristics should be passed as a Python list of LargeInteger
    objects.

Parameter ``beginEuler``:
    the beginning of an iterator range that gives the new set of
    allowable Euler characteristics.

Parameter ``endEuler``:
    the end of an iterator range (i.e., an iterator past the end of
    the list) that gives the new set of allowable Euler
    characteristics.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::setOrientability
static constexpr const char setOrientability[] =
R"doc(Sets the set of allowable orientabilities. See orientability() for
further details.

Parameter ``value``:
    the new set of allowable orientabilities.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::setRealBoundary
static constexpr const char setRealBoundary[] =
R"doc(Sets the set of allowable has-real-boundary properties. See
realBoundary() for further details.

Parameter ``value``:
    the new set of allowable has-real-boundary properties.)doc";

// Docstring regina::python::doc::SurfaceFilterProperties::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given filter.

Like all packet types, this only swaps the filter content, not the
packet infrastructure (e.g., it will not swap packet labels, or change
either packet's location in any packet tree).

Parameter ``other``:
    the filter whose contents should be swapped with this.)doc";

}; // struct SurfaceFilterProperties

} // namespace regina::python::doc

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif

