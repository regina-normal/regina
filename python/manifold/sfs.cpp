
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

#include "regina-config.h" // for REGINA_PYBIND11_VERSION

// This is awkward.  Because SFSpace::Class is deprecated, we are getting
// deprecation warnings from within pybind11 internals (e.g., where pybind11
// declares a type alias involving SFSpace::Class within pybind11/cast.h).
// The place we need to silence those warnings is here, at the point where
// we include pybind11.h.  Once SFSpace::Class is removed completely
// (presumably in Regina 9.0), this ugly pragma push/pop block can just revert
// to a plain old #include "pybind11/pybind11.h".
#if defined(__GNUC__)
// Constructors and functions involving SFSpace::Class are deprecated, but we
// still need to bind them (and it is not simple to just reimplement them here).
// Silence the inevitable deprecation warnings that will occur.
#pragma GCC diagnostic push
#if defined(__clang__)
#pragma GCC diagnostic ignored "-Wdeprecated"
#else
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
#endif

#include "pybind11/pybind11.h"

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

#if REGINA_PYBIND11_VERSION == 3
#include <pybind11/native_enum.h>
#endif
#include <pybind11/operators.h>
#include <pybind11/stl.h>
#include "algebra/abeliangroup.h"
#include "manifold/lensspace.h"
#include "manifold/sfs.h"
#include "../helpers.h"
#include "../docstrings/manifold/sfs.h"

using namespace pybind11::literals;

using pybind11::overload_cast;
using regina::SFSFibre;
using regina::SFSPartialReflector;
using regina::SFSpace;

void addSFSpace(pybind11::module_& m, pybind11::module_& internal) {
    RDOC_SCOPE_BEGIN(SFSFibre)

    auto f = pybind11::class_<SFSFibre>(m, "SFSFibre", rdoc::__class)
        .def(pybind11::init<>(), rdoc::__default)
        .def(pybind11::init<long, long>(), rdoc::__init)
        .def(pybind11::init<const SFSFibre&>(), rdoc::__copy)
        .def_readwrite("alpha", &SFSFibre::alpha)
        .def_readwrite("beta", &SFSFibre::beta)
    ;
    regina::python::add_output_ostream(f);
    regina::python::add_eq_operators(f, rdoc::__eq);
    regina::python::add_cmp_operators(f, rdoc::__cmp);

    RDOC_SCOPE_SWITCH(SFSPartialReflector)

    auto p = pybind11::class_<SFSPartialReflector>(
            m, "SFSPartialReflector", rdoc::__class)
        .def(pybind11::init<>(), rdoc::__default)
        .def(pybind11::init<bool, size_t>(), rdoc::__init)
        .def(pybind11::init<const SFSPartialReflector&>(), rdoc::__copy)
        .def_readwrite("twisted", &SFSPartialReflector::twisted)
        .def_readwrite("reflectorArcs", &SFSPartialReflector::reflectorArcs)
    ;
    regina::python::add_output_ostream(p);
    regina::python::add_eq_operators(p, rdoc::__eq);
    regina::python::add_cmp_operators(p, rdoc::__cmp);

    RDOC_SCOPE_SWITCH(SFSpace)

    auto s = pybind11::class_<SFSpace, regina::Manifold<3>>(m, "SFSpace",
            rdoc::__class)
        .def(pybind11::init<>(), rdoc::__default)
        .def(pybind11::init<SFSpace::BundleType,
                size_t, size_t, size_t, size_t, size_t>(),
            "bundleType"_a, "genus"_a,
            "punctures"_a = 0, "puncturesTwisted"_a = 0,
            "reflectors"_a = 0, "reflectorsTwisted"_a = 0,
            rdoc::__init)
        .def(pybind11::init([](SFSpace::BundleType b,
                        size_t g, size_t p, size_t pt, size_t r, size_t rt,
                        const std::vector<SFSPartialReflector>& pr) {
            return new SFSpace(b, g, p, pt, r, rt, pr.begin(), pr.end());
        }), "bundleType"_a, "genus"_a, "punctures"_a, "puncturesTwisted"_a,
                "reflectors"_a, "reflectorsTwisted"_a, "partialReflectors"_a,
                rdoc::__init_2)
        .def(pybind11::init([](SFSpace::BundleType b,
                        size_t g, size_t p, size_t pt, size_t r, size_t rt,
                        const std::vector<SFSPartialReflector>& pr,
                        const std::vector<SFSFibre>& f) {
            return new SFSpace(b, g, p, pt, r, rt,
                    pr.begin(), pr.end(), f.begin(), f.end());
        }), "bundleType"_a, "genus"_a, "punctures"_a, "puncturesTwisted"_a,
                "reflectors"_a, "reflectorsTwisted"_a, "partialReflectors"_a,
                "fibres"_a, rdoc::__init_3)
        .def(pybind11::init<const SFSpace&>(), rdoc::__copy)
        .def("swap", &SFSpace::swap, rdoc::swap)
        .def("bundleType", &SFSpace::bundleType, rdoc::bundleType)
        .def("baseGenus", &SFSpace::baseGenus, rdoc::baseGenus)
        .def("baseOrientable", &SFSpace::baseOrientable, rdoc::baseOrientable)
        .def("fibreReversing", &SFSpace::fibreReversing, rdoc::fibreReversing)
        .def("fibreNegating", &SFSpace::fibreNegating, rdoc::fibreNegating)
        .def("punctures",
            overload_cast<>(&SFSpace::punctures, pybind11::const_),
            rdoc::punctures)
        .def("punctures",
            overload_cast<bool>(&SFSpace::punctures, pybind11::const_),
            rdoc::punctures_2)
        .def("reflectors",
            overload_cast<>(&SFSpace::reflectors, pybind11::const_),
            rdoc::reflectors)
        .def("reflectors",
            overload_cast<bool>(&SFSpace::reflectors, pybind11::const_),
            rdoc::reflectors_2)
        .def("countPartialReflectors",
            overload_cast<>(&SFSpace::countPartialReflectors, pybind11::const_),
            rdoc::countPartialReflectors)
        .def("countPartialReflectors",
            overload_cast<bool>(&SFSpace::countPartialReflectors,
                pybind11::const_),
            rdoc::countPartialReflectors_2)
        .def("partialReflector", &SFSpace::partialReflector,
            rdoc::partialReflector)
        .def("partialReflectors", &SFSpace::partialReflectors,
            pybind11::keep_alive<0, 1>(), rdoc::partialReflectors)
        .def("countFibres", &SFSpace::countFibres, rdoc::countFibres)
        .def("fibreCount", &SFSpace::countFibres, // deprecated
             rdoc::fibreCount)
        .def("fibre", &SFSpace::fibre, rdoc::fibre)
        .def("fibres", &SFSpace::fibres,
            pybind11::keep_alive<0, 1>(), rdoc::fibres)
        .def("obstruction", &SFSpace::obstruction, rdoc::obstruction)
        .def("addHandle", &SFSpace::addHandle,
            "fibreReversing"_a = false, rdoc::addHandle)
        .def("addCrosscap", &SFSpace::addCrosscap,
            "fibreReversing"_a = false, rdoc::addCrosscap)
        .def("addPuncture", &SFSpace::addPuncture,
            "twisted"_a = false, "nPunctures"_a = 1, rdoc::addPuncture)
        .def("addReflector", &SFSpace::addReflector,
            "twisted"_a = false, "nReflectors"_a = 1, rdoc::addReflector)
        // overload_cast fails here due to the mix of templated vs
        // non-templated variants of addOrbifoldBoundary().
        // Just use static_cast instead.
        .def("addOrbifoldBoundary",
            static_cast<void (SFSpace::*)(bool, size_t, size_t)>(
                &SFSpace::addOrbifoldBoundary),
            "twisted"_a, "nPunctures"_a, "nReflectors"_a,
            rdoc::addOrbifoldBoundary)
        .def("addOrbifoldBoundary",
                [](SFSpace& sfs,
                    bool twisted, size_t nPunctures, size_t nReflectors,
                    const std::vector<SFSPartialReflector>& parRefs) {
                    sfs.addOrbifoldBoundary(
                            twisted, nPunctures, nReflectors,
                            parRefs.begin(), parRefs.end() );
                },
                "twisted"_a, "nPunctures"_a, "nReflectors"_a,
                "partialReflectors"_a, rdoc::addOrbifoldBoundary_2)
        .def("addOrbifoldBoundary",
                [](SFSpace& sfs,
                    bool twisted, size_t nPunctures, size_t nReflectors,
                    const std::vector<size_t>& refArcCounts) {
                    sfs.addOrbifoldBoundary(
                            twisted, nPunctures, nReflectors,
                            refArcCounts.begin(), refArcCounts.end() );
                },
                "twisted"_a, "nPunctures"_a, "nReflectors"_a,
                "reflectorArcCounts"_a, rdoc::addOrbifoldBoundary_3)
        .def("insertFibre",
            overload_cast<const SFSFibre&>(&SFSpace::insertFibre),
            rdoc::insertFibre)
        .def("insertFibre",
            overload_cast<long, long>(&SFSpace::insertFibre),
            rdoc::insertFibre_2)
        .def("insertFibres",
                [](SFSpace& sfs, const std::vector<SFSFibre>& f) {
                    sfs.insertFibres( f.begin(), f.end() );
                }, "fibres"_a, rdoc::insertFibres)
        .def("reflect", &SFSpace::reflect, rdoc::reflect)
        .def("complementAllFibres", &SFSpace::complementAllFibres,
            rdoc::complementAllFibres)
        .def("reduce", &SFSpace::reduce,
            "mayReflect"_a = true, rdoc::reduce)
        .def("isLensSpace", &SFSpace::isLensSpace, rdoc::isLensSpace)
    ;

#if defined(__GNUC__)
// Constructors and functions involving SFSpace::Class are deprecated, but we
// still need to bind them (and it is not simple to just reimplement them here).
// Silence the inevitable deprecation warnings that will occur.
#pragma GCC diagnostic push
#if defined(__clang__)
#pragma GCC diagnostic ignored "-Wdeprecated"
#else
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
#endif
    s.def(pybind11::init<SFSpace::Class,
                size_t, size_t, size_t, size_t, size_t>(),
            "baseClass"_a, "genus"_a,
            "punctures"_a = 0, "puncturesTwisted"_a = 0,
            "reflectors"_a = 0, "reflectorsTwisted"_a = 0,
            rdoc::__init_4) // deprecated constructor
        .def("baseClass", &SFSpace::baseClass, rdoc::baseClass); // deprecated
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

    regina::python::add_eq_operators(s, rdoc::__eq);
    // Do not bind comparison operators, since these are already inherited
    // via Manifold<3> and we do not want to hide those more general versions.
    regina::python::add_output_rich(s);
    regina::python::add_global_swap<SFSpace, rdoc>(m);

#if REGINA_PYBIND11_VERSION == 3
    pybind11::native_enum<SFSpace::BundleType>(s, "BundleType", "enum.Enum",
            rdoc::BundleType::__class)
#elif REGINA_PYBIND11_VERSION == 2
    pybind11::enum_<SFSpace::BundleType>(s, "BundleType", rdoc::BundleType::__class)
#else
    #error "Unsupported pybind11 version"
#endif
        .value("o", SFSpace::BundleType::o, rdoc::BundleType::o)
        .value("o1", SFSpace::BundleType::o1, rdoc::BundleType::o1)
        .value("o2", SFSpace::BundleType::o2, rdoc::BundleType::o2)
        .value("n", SFSpace::BundleType::n, rdoc::BundleType::n)
        .value("n1", SFSpace::BundleType::n1, rdoc::BundleType::n1)
        .value("n2", SFSpace::BundleType::n2, rdoc::BundleType::n2)
        .value("n3", SFSpace::BundleType::n3, rdoc::BundleType::n3)
        .value("n4", SFSpace::BundleType::n4, rdoc::BundleType::n4)
#if REGINA_PYBIND11_VERSION == 3
        .finalize()
#endif
        ;

#if defined(__GNUC__)
// The enum SFSpace::Class is deprecated, but we still need to bind it.
// Silence the inevitable deprecation warnings that will occur.
#pragma GCC diagnostic push
#if defined(__clang__)
#pragma GCC diagnostic ignored "-Wdeprecated"
#else
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
#endif

#if REGINA_PYBIND11_VERSION == 3
    pybind11::native_enum<SFSpace::Class>(s, "Class", "enum.Enum",
            rdoc::Class::__class)
#elif REGINA_PYBIND11_VERSION == 2
    pybind11::enum_<SFSpace::Class>(s, "Class", rdoc::Class::__class)
#else
    #error "Unsupported pybind11 version"
#endif
        .value("o1", SFSpace::Class::o1, rdoc::Class::o1)
        .value("o2", SFSpace::Class::o2, rdoc::Class::o2)
        .value("n1", SFSpace::Class::n1, rdoc::Class::n1)
        .value("n2", SFSpace::Class::n2, rdoc::Class::n2)
        .value("n3", SFSpace::Class::n3, rdoc::Class::n3)
        .value("n4", SFSpace::Class::n4, rdoc::Class::n4)
        .value("bo1", SFSpace::Class::bo1, rdoc::Class::bo1)
        .value("bo2", SFSpace::Class::bo2, rdoc::Class::bo2)
        .value("bn1", SFSpace::Class::bn1, rdoc::Class::bn1)
        .value("bn2", SFSpace::Class::bn2, rdoc::Class::bn2)
        .value("bn3", SFSpace::Class::bn3, rdoc::Class::bn3)
#if REGINA_PYBIND11_VERSION == 3
        .finalize()
#endif
        ;

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

    regina::python::addStdView<decltype(SFSpace().fibres())>(internal,
        "SFSpace_fibres");
    regina::python::addStdView<decltype(SFSpace().partialReflectors(true))>(
        internal, "SFSpace_partialReflectors");

    RDOC_SCOPE_END
}

