
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Python Interface                                                      *
 *                                                                        *
 *  Copyright (c) 1999-2026, Ben Burton                                   *
 *  For further details contact Ben Burton (bab@debian.org).              *
 *                                                                        *
 *  This program is free software: you can redistribute it and/or         *
 *  modify it under the terms of the GNU General Public License as        *
 *  published by the Free Software Foundation, either version 3 of the    *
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
#include <pybind11/stl.h>
#include "surface/disc.h"
#include "surface/normalsurface.h"
#include "../helpers.h"
#include "../docstrings/surface/disc.h"

using namespace pybind11::literals;

using regina::DiscSpec;

void addDisc(pybind11::module_& m) {
    RDOC_SCOPE_BEGIN(DiscSpec)

    auto d = pybind11::class_<DiscSpec>(m, "DiscSpec", rdoc::__class)
        .def(pybind11::init<>(), rdoc::__default)
        .def(pybind11::init<size_t, int, size_t>(), rdoc::__init)
        .def(pybind11::init<const DiscSpec&>(), rdoc::__copy)
        .def_readwrite("tetIndex", &DiscSpec::tetIndex)
        .def_readwrite("type", &DiscSpec::type)
        .def_readwrite("number", &DiscSpec::number)
    ;
    regina::python::add_output_ostream(d);
    regina::python::add_eq_operators(d, rdoc::__eq);

    RDOC_SCOPE_SWITCH_MAIN

    m.def("numberDiscsAwayFromVertex", regina::numberDiscsAwayFromVertex,
        rdoc::numberDiscsAwayFromVertex);
    m.def("discOrientationFollowsEdge", regina::discOrientationFollowsEdge,
        rdoc::discOrientationFollowsEdge);

    RDOC_SCOPE_END
}

