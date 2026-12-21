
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
#include <pybind11/operators.h>
#include <pybind11/stl.h>
#include "maths/polynomial.h"
#include "maths/rational.h"
#include "../helpers.h"
#include "../docstrings/maths/polynomial.h"

using namespace pybind11::literals;

using pybind11::overload_cast;
using regina::Polynomial;
using regina::python::doc::common::neq_value;

template <regina::CoefficientDomain T>
void addPolynomialOver(pybind11::module_& m, const char* className) {
    RDOC_SCOPE_BEGIN(Polynomial)

    auto c = pybind11::class_<Polynomial<T>>(m, className, rdoc::__class)
        .def(pybind11::init<>(), rdoc::__default)
        .def(pybind11::init<const Polynomial<T>&>(), rdoc::__copy)
        .def(pybind11::init([](const std::vector<T>& coeffs) {
            return new Polynomial<T>(coeffs.begin(), coeffs.end());
        }), "coefficients"_a, rdoc::__init)
        .def(pybind11::init<const T&>(), rdoc::__init_2)
        .def(pybind11::init<long>(), rdoc::__init_3)
        // overload_cast has trouble with templated vs non-templated overloads.
        // Just cast directly.
        .def("init", static_cast<void (Polynomial<T>::*)()>(
            &Polynomial<T>::init), rdoc::init)
        .def("initExp", &Polynomial<T>::initExp, rdoc::initExp)
        .def("degree", &Polynomial<T>::degree, rdoc::degree)
        .def("isZero", &Polynomial<T>::isZero, rdoc::isZero)
        .def("isMonic", &Polynomial<T>::isMonic, rdoc::isMonic)
        .def("leading", &Polynomial<T>::leading,
            pybind11::return_value_policy::copy, // to enforce constness
            rdoc::leading)
        .def("__getitem__", [](const Polynomial<T>& p, size_t exp) {
            return p[exp];
        }, pybind11::return_value_policy::copy, // to enforce constness
            rdoc::__array)
        .def("__setitem__", [](Polynomial<T>& p, size_t exp, const T& value) {
            p.set(exp, value);
        }, rdoc::__array)
        .def("__iter__", [](const Polynomial<T>& p) {
            return
                pybind11::make_iterator<pybind11::return_value_policy::copy>(p);
        }, pybind11::keep_alive<0, 1>(), // iterator keeps polynomial alive
            rdoc::__iter__)
        .def("set", &Polynomial<T>::set, rdoc::set)
        .def("swap", &Polynomial<T>::swap, rdoc::swap)
        .def("negate", &Polynomial<T>::negate, rdoc::negate)
        .def("shift", &Polynomial<T>::shift, rdoc::shift)
        .def("shifted", &Polynomial<T>::shifted, rdoc::shifted)
        .def("str", overload_cast<const char*>(
            &Polynomial<T>::str, pybind11::const_), rdoc::str)
        .def("utf8", overload_cast<const char*>(
            &Polynomial<T>::utf8, pybind11::const_), rdoc::utf8)
        .def(pybind11::self *= T(), rdoc::__imul)
        .def(pybind11::self *= long(), rdoc::__imul_2)
        .def(pybind11::self /= T(), rdoc::__idiv)
        .def(pybind11::self /= long(), rdoc::__idiv_2)
        .def(pybind11::self += pybind11::self, rdoc::__iadd)
        .def(pybind11::self -= pybind11::self, rdoc::__isub)
        .def(pybind11::self *= pybind11::self, rdoc::__imul_3)
        .def(pybind11::self /= pybind11::self, rdoc::__idiv_3)
        .def(pybind11::self * T(), rdoc::__mul)
        .def(pybind11::self * long(), rdoc::__mul_2)
        .def(T() * pybind11::self, rdoc::__mul_3)
        .def(long() * pybind11::self, rdoc::__mul_4)
        .def(pybind11::self / T(), rdoc::__div)
        .def(pybind11::self / long(), rdoc::__div_2)
        .def(pybind11::self + pybind11::self, rdoc::__add)
        .def(pybind11::self - pybind11::self, rdoc::__sub_2)
        .def(pybind11::self * pybind11::self, rdoc::__mul_5)
        .def(pybind11::self / pybind11::self, rdoc::__div_3)
        .def(- pybind11::self, rdoc::__sub)
        .def(pybind11::self == T(), rdoc::__eq_2)
        .def(pybind11::self == long(), rdoc::__eq_3)
        .def(pybind11::self != T(), neq_value)
        .def(pybind11::self != long(), neq_value)
        .def("divisionAlg", overload_cast<const Polynomial<T>&>(
            &Polynomial<T>::divisionAlg, pybind11::const_),
            rdoc::divisionAlg)
    ;
    if constexpr (regina::Field<T>) {
        c.def("gcdWithCoeffs", overload_cast<const Polynomial<T>&>(
                &Polynomial<T>::template gcdWithCoeffs<T>, pybind11::const_),
            rdoc::gcdWithCoeffs);
        c.def("gcdWithCoeffs", [](
                const Polynomial<T>& x, const Polynomial<T>& y,
                Polynomial<T>& d, Polynomial<T>& u, Polynomial<T>& v) {
            std::tie(d, u, v) = x.gcdWithCoeffs(y);
        }, rdoc::gcdWithCoeffs_2); // deprecated
    }
    regina::python::add_output_rich(c);
    regina::python::add_eq_operators(c, rdoc::__eq);
    regina::python::add_global_swap<Polynomial<T>, rdoc>(m);

    RDOC_SCOPE_END
}

void addPolynomial(pybind11::module_& m) {
    addPolynomialOver<regina::Integer>(m, "PolynomialInt");
    addPolynomialOver<regina::Rational>(m, "PolynomialRational");

    m.attr("Polynomial") = m.attr("PolynomialRational");
}

