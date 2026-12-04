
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

/*! \file utilities/unionfind.h
 *  \brief Implements union-find for testing connectivity in graphs.
 */

#ifndef __REGINA_UNIONFIND_H
#ifndef __DOXYGEN
#define __REGINA_UNIONFIND_H
#endif

#include "core/output.h"
#include "utilities/fixedarray.h"
#include "utilities/intutils.h"

ENSURE_ESSENTIAL_REGINA_HEADERS

namespace regina {

/**
 * An implementation of the classic union-find data structure.
 *
 * This structure holds information about the connected components of a graph:
 *
 * - The nodes of the graph are indexed by the integer type *Index*, and are
 *   numbered `0,1,…`.
 *
 * - The edges of the graph are not explicitly stored; instead you must add
 *   edges one at a time by calling join().
 *
 * - You can test whether two nodes are in the same connected component by
 *   calling connected().
 *
 * This implementation of union-find uses both balancing and path compression,
 * which means that all of the operations above have amortised "almost constant"
 * running time (specifically, amortised inverse Ackermann running time).
 *
 * Internally, this structure stores a rooted tree for each connected component.
 *
 * This class implements C++ move semantics and adheres to the C++ Swappable
 * requirement.  It is designed to avoid deep copies wherever possible,
 * even when passing or returning objects by value.
 *
 * \python The node index type *Index* is taken to be `ssize_t`.
 *
 * \ingroup utilities
 */
template <SignedCppInteger Index>
class UnionFind : public ShortOutput<UnionFind<Index>> {
    private:
        FixedArray<Index> parent_;
            /**< Stores the parent of each node in its component tree, or -1
                 if the node is at the root of its component tree. */
        FixedArray<size_t> depth_;
            /**< Holds an upper bound on the depth of the subtree rooted at each
                 node, where a standalone node is considered to have depth 0. */

    public:
        /**
         * Creates a new union-find structure with the given number of
         * isolated nodes.  The underlying graph will have no edges at all.
         *
         * \param nodes the number of nodes in the underlying graph.
         */
        UnionFind(size_t nodes) : parent_(nodes, -1), depth_(nodes, 0) {
        }

        /**
         * Creates a new copy of the given union-find structure.
         */
        UnionFind(const UnionFind&) = default;

        /**
         * Moves the contents of the given union-find structure into this new
         * structure.  This is a fast (constant time) operation.
         */
        UnionFind(UnionFind&&) noexcept = default;

        /**
         * Sets this to be a copy of the given union-find structure.
         */
        UnionFind& operator = (const UnionFind&) = default;

        /**
         * Moves the contents of the given union-find structure into this
         * structure.  This is a fast (constant time) operation.
         */
        UnionFind& operator = (UnionFind&&) noexcept = default;

        /**
         * Swaps the contents of this and the given union-find structure.
         *
         * \param other the structure whose contents should be swapped
         * with this.
         */
        void swap(UnionFind& other) noexcept {
            parent_.swap(other.parent_);
            depth_.swap(other.depth_);
        }

        /**
         * Returns the number of nodes in the underlying graph.
         *
         * \return the number of nodes.
         */
        size_t size() const {
            return parent_.size();
        }

        /**
         * Determines whether this and the given node belong to the same
         * connected component of the underlying graph.
         *
         * \param x the index of the first node to query; this must be between
         * 0 and `size() - 1` inclusive.
         * \param y the index of the second node to query; this must be between
         * 0 and `size() - 1` inclusive.
         * \return `true` if and only if nodes \a x and \a y belong to the same
         * connected component.
         */
        bool connected(Index x, Index y) {
            return root(x) == root(y);
        }

        /**
         * Adds an edge joining the two given nodes to the underlying graph.
         *
         * It is safe to add a duplicate of an edge that has been added before,
         * or to add an edge joining a vertex to itself (though both of these
         * operations will have no effect since they do not change the
         * connected components).
         *
         * \param x one endpoint of the new edge; this must be between
         * 0 and `size() - 1` inclusive.
         * \param y the other endpoint of the new edge; this must be between
         * 0 and `size() - 1` inclusive.
         * \return `true` if this operation connected two previously
         * disconnected components, or `false` if \a x and \a y were already
         * in the same component before this function was called.
         */
        bool join(Index x, Index y) {
            Index xRoot = root(x);
            Index yRoot = root(y);
            if (xRoot == yRoot)
                return false;

            auto cmp = depth_[xRoot] <=> depth_[yRoot];
            if (cmp < 0)
                parent_[xRoot] = yRoot;
            else if (cmp > 0)
                parent_[yRoot] = xRoot;
            else {
                parent_[xRoot] = yRoot;
                ++depth_[yRoot];
            }
            return true;
        }

        /**
         * Writes a short text representation of this structure to the given
         * output stream.
         *
         * \nopython Use str() instead.
         *
         * \param out the output stream to which to write.
         */
        void writeTextShort(std::ostream& out) const {
            size_t n = size();
            out << "Union-find structure on " << n
                << (n == 1 ? " node" : " nodes");
        }

    private:
        /**
         * Returns the node at the root of the tree for the connected component
         * containing the given node.  This routine also compresses the path
         * between the given node and the root (which is why it is non-const).
         *
         * \param node the node to query; this must be between 0 and
         * `size() - 1` inclusive.
         * \return the node at the root of the corresponding tree; this will
         * likewise be between 0 and `size() - 1` inclusive.
         */
        Index root(Index node) {
            // Identify the root:
            Index ans = parent_[node];
            if (ans < 0)
                return node;
            while (parent_[ans] >= 0)
                ans = parent_[ans];

            // Compress the path:
            do {
                // INV: node >= 0, and node is not the root of its tree.
                Index next = parent_[node];
                parent_[node] = ans;
                node = next;
            } while (node != ans);

            return ans;
        }
};

/**
 * Swaps the contents of the two given union-find structures.
 *
 * This global routine simply calls `UnionFind<Index>::swap().; it is provided
 * so that `UnionFind<Index>` meets the C++ Swappable requirements.
 *
 * \param a the first structure whose contents should be swapped.
 * \param b the second structure whose contents should be swapped.
 *
 * \ingroup utilities
 */
template <SignedCppInteger Index>
void swap(UnionFind<Index>& a, UnionFind<Index>& b) noexcept {
    a.swap(b);
}

} // namespace regina

#endif

