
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
#include "maths/integer.h"
#include "maths/interval.h"
#include "../helpers.h"
#include "../docstrings/maths/interval.h"

using regina::Integer;
using regina::IntervalIsometries;

void addIntervalIsometries(pybind11::module_& m) {
    using II = IntervalIsometries<Integer>;

    RDOC_SCOPE_BEGIN(IntervalIsometries)

    auto c = pybind11::class_<II>(m, "IntervalIsometries", rdoc::__class)
        .def(pybind11::init<Integer>(), rdoc::__init)
        .def(pybind11::init<const II&>(), rdoc::__copy)
        .def("bound", &II::bound, rdoc::bound)
        .def("add", &II::add, rdoc::add)
        .def("reduce", &II::reduce, rdoc::reduce)
        .def("countOrbits", &II::countOrbits, rdoc::countOrbits)
        .def("swap", &II::swap, rdoc::swap)
    ;
    regina::python::add_output_rich(c);
    regina::python::disable_eq_operators(c);
    regina::python::add_global_swap<II, rdoc>(m);

    RDOC_SCOPE_END
}

