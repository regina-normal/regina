/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by ../gendoc.sh.
 */

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

namespace regina::python::doc {


struct UnionFind {

// Docstring regina::python::doc::UnionFind::__class
static constexpr const char __class[] =
R"doc(An implementation of the classic union-find data structure.

This structure holds information about the connected components of a
graph:

* The nodes of the graph are indexed by the integer type *Index*, and
  are numbered ``0,1,…``.

* The edges of the graph are not explicitly stored; instead you must
  add edges one at a time by calling join().

* You can test whether two nodes are in the same connected component
  by calling connected().

This implementation of union-find uses both balancing and path
compression, which means that all of the operations above have
amortised "almost constant" running time (specifically, amortised
inverse Ackermann running time).

Internally, this structure stores a rooted tree for each connected
component.

This class implements C++ move semantics and adheres to the C++
Swappable requirement. It is designed to avoid deep copies wherever
possible, even when passing or returning objects by value.

Python:
    The node index type *Index* is taken to be ``ssize_t``.)doc";

// Docstring regina::python::doc::UnionFind::__copy
static constexpr const char __copy[] = R"doc(Creates a new copy of the given union-find structure.)doc";

// Docstring regina::python::doc::UnionFind::__init
static constexpr const char __init[] =
R"doc(Creates a new union-find structure with the given number of isolated
nodes. The underlying graph will have no edges at all.

Parameter ``nodes``:
    the number of nodes in the underlying graph.)doc";

// Docstring regina::python::doc::UnionFind::connected
static constexpr const char connected[] =
R"doc(Determines whether this and the given node belong to the same
connected component of the underlying graph.

Parameter ``x``:
    the index of the first node to query; this must be between 0 and
    ``size() - 1`` inclusive.

Parameter ``y``:
    the index of the second node to query; this must be between 0 and
    ``size() - 1`` inclusive.

Returns:
    ``True`` if and only if nodes *x* and *y* belong to the same
    connected component.)doc";

// Docstring regina::python::doc::UnionFind::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the two given union-find structures.

This global routine simply calls ``UnionFind<Index>::swap()``; it is
provided so that ``UnionFind<Index>`` meets the C++ Swappable
requirements.

Parameter ``a``:
    the first structure whose contents should be swapped.

Parameter ``b``:
    the second structure whose contents should be swapped.)doc";

// Docstring regina::python::doc::UnionFind::join
static constexpr const char join[] =
R"doc(Adds an edge joining the two given nodes to the underlying graph.

It is safe to add a duplicate of an edge that has been added before,
or to add an edge joining a vertex to itself (though both of these
operations will have no effect since they do not change the connected
components).

Parameter ``x``:
    one endpoint of the new edge; this must be between 0 and ``size()
    - 1`` inclusive.

Parameter ``y``:
    the other endpoint of the new edge; this must be between 0 and
    ``size() - 1`` inclusive.

Returns:
    ``True`` if this operation connected two previously disconnected
    components, or ``False`` if *x* and *y* were already in the same
    component before this function was called.)doc";

// Docstring regina::python::doc::UnionFind::size
static constexpr const char size[] =
R"doc(Returns the number of nodes in the underlying graph.

Returns:
    the number of nodes.)doc";

// Docstring regina::python::doc::UnionFind::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given union-find structure.

Parameter ``other``:
    the structure whose contents should be swapped with this.)doc";

}; // struct UnionFind

} // namespace regina::python::doc

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif

