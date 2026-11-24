
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Python Interface                                                      *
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

#include <pybind11/pybind11.h>
#include "utilities/unionfind.h"
#include "../helpers.h"
#include "../docstrings/utilities/unionfind.h"

using regina::UnionFind;

void addUnionFind(pybind11::module_& m) {
    RDOC_SCOPE_BEGIN(UnionFind)

    auto c = pybind11::class_<UnionFind<ssize_t>>(m, "UnionFind", rdoc::__class)
        .def(pybind11::init<size_t>(), rdoc::__init)
        .def(pybind11::init<const UnionFind<ssize_t>&>(), rdoc::__copy)
        .def("swap", &UnionFind<ssize_t>::swap, rdoc::swap)
        .def("size", &UnionFind<ssize_t>::size, rdoc::size)
        .def("connected", &UnionFind<ssize_t>::connected, rdoc::connected)
        .def("join", &UnionFind<ssize_t>::join, rdoc::join)
    ;
    regina::python::disable_eq_operators(c);
    regina::python::add_output_rich(c);
    regina::python::add_global_swap<UnionFind<ssize_t>, rdoc>(m);

    RDOC_SCOPE_END
}

