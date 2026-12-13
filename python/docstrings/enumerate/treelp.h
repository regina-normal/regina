/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by ../gendoc.sh.
 */

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

namespace regina::python::doc {


struct BanConstraint {

// Docstring regina::python::doc::BanConstraint::__concept
static constexpr const char __concept[] =
R"doc(A type used to enforce additional coordinate banning/marking
constraints on tree traversal algorithms. This concept is used with
Regina's linear programming machinery, in particular with the
TreeEnumeration, TreeSingleSoln and related algorithms for enumerating
and locating normal surfaces or angle structures in a 3-manifold
triangulation.

Such a type describes two forms of constraints:

* _Banning_ constraints, which ensure that certain normal coordinates
  or angle struture coordinates are set to zero;

* _Marking_ constraints, which are more flexible and can be used in
  different ways by different algorithms. Currently Regina uses
  marking in the following ways:

* The TreeEnumeration and TautEnumeration algorithms do not use
  marking at all.

* In the TreeSingleSoln algorithm, marking affects what is considered
  a non-trivial normal surface. Normally, a non-trivial surface is
  defined to be one in which some triangle coordinate is zero. With
  marking, a non-trivial surface is redefined to be one in which some
  _unmarked_ triangle coordinate is zero. In other words, marked
  triangle types are effectively ignored when determining whether a
  surface is non-trivial or not.

* At present, marking is not used at all for quadrilateral coordinates
  or angle structures. However, marking is a very new feature, and
  this concept may be expanded in future versions of Regina.

Regarding the indexing of normal coordinates and angle structure
coordinates:

* A BanConstraint should _not_ work with coordinates in their
  "natural" order (e.g., ordered by tetrahedron and then by normal
  disc type), but should instead use the order of the corresponding
  columns in a linear programming tableaux. This order is typically
  permuted, and you can access this permutation via
  ``LPInitialTableaux::columnPerm()`` when the LPInitialTableaux is
  passed to the BanConstraint class constructor.

* A BanConstraint must _only_ work with columns of the tableaux that
  represent normal or angle structure coordinates (not the columns
  introduced by additional linear constraints via the LPConstraint
  template argument).

* In particular, all of this means that a BanConstraint should work
  with the coordinate system used by the tableaux, not the
  (potentially different) coordinate system of the underlying
  enumeration task (e.g., the tableaux will never include separate
  columns for octagon coordinates). See LPInitialTableaux for a more
  detailed discussion of this.

Unlike the LPConstraint concept, a "ban constraint" type *T* holds
state, and so provides most of its functionality through ordinary
(non-static) member functions. In particular, a ban constraint type
*T* must provide:

* A constructor ``T(const LPInitialTableaux<Constraint>&, ...)``. This
  constructor allows the ban constraint to identify any banned and/or
  marked coordinates and cache this information for subsequent calls
  to ``enforceBans()`` and/or ``marked()``. For most ban types, this
  constructor will just take the initial tableaux with no further
  arguments; if there _are_ any additional arguments (such as for the
  type BanEdge) then you should supply these to the constructor for
  the relevant tree traversal class (e.g., TreeEnumeration), which
  will in turn forward them to the constructor for this ban
  constraint.

* A function ``void enforceBans(LPData<IntType, Constraint&>) const``,
  which enforces all coordinate bans in the given tableaux. Typically
  this function would call ``LPData::constrainZero()`` for each column
  of the tableaux corresponding to a banned coordinate.

* A function ``bool marked(size_t) const``, which indicates whether
  the given column of the tableaux corresponds to a marked coordinate.

* A static function ``constexpr bool supported(NormalEncoding)``,
  which indicates whether the given vector encoding is supported by
  the ban constraint type *T*. This function may assume that the given
  encoding is already supported by the generic tree traversal
  infrastructure, and only needs to test any additional prerequisites
  specific to the ban constraint type *T*. This function should _only_
  depend upon which coordinates the encoding stores (e.g., it could
  query NormalEncoding::storesTriangles()), and it must not require
  any "semantic guarantees" of the encoding (e.g., it must not query
  NormalEncoding::couldBeNonCompact()).

.. warning::
    The API for this class or function has not yet been finalised.
    This means that the interface may change in new versions of
    Regina, without maintaining backward compatibility. If you use
    this class directly in your own code, please check the detailed
    changelog with each new release to see if you need to make changes
    to your code.

Concepts:
    BanConstraint is a C++ concept. Concepts work with the C++
    compiler at build time: you cannot test in Python which concepts
    are satisfied by which types. Instead, what this Python wrapper
    offers is the concept _documentation_ (which you are reading now).)doc";

}; // struct BanConstraint

struct LPConstraint {

// Docstring regina::python::doc::LPConstraint::__concept
static constexpr const char __concept[] =
R"doc(Represents a set of additional linear constraints that we can add to
the tableaux of normal surface or angle structure matching equations.
This concept is used with Regina's linear programming machinery, in
particular with the TreeEnumeration, TreeSingleSoln and related
algorithms for enumerating and locating normal surfaces or angle
structures in a 3-manifold triangulation.

A constraint type might work with normal surfaces (in which case it
also satisfies LPSurfaceConstraint), or it might work with angle
structures (in which case it also satisfies LPStructureConstraint), or
it might work with both (in which case it satisfies both of these
other concepts).

Regarding the mathematical form of the linear constraints:

* Typically only one linear constraint _type_ would be used with a
  normal surface or angle structure enumeration/location algorithm.
  However, a single type can describe several simultaneous linear
  equations and/or inequalities (see LPConstraintNonSpun for an
  example of this). At present the number of constraints must be a
  compile-time constant (i.e., it cannot depend on the input
  triangulation).

* Each constraint will generate one new variable (column) and one new
  equation (row) in the tableaux.

* When working in angle structure coordinates, these linear
  constraints must _not_ involve the scaling coordinate (the final
  coordinate that is used to convert the angle structure polytope into
  a polyhedral cone). Instead, the coefficient for the final scaling
  coordinate in each additional linear constraint will be assumed to
  be zero.

* Bear in mind that the tableaux that these linear constraints are
  working with will not necessarily use the same coordinates as the
  underlying normal surface or angle structure enumeration task (e.g.,
  the tableaux will never include separate columns for octagon
  coordinates). See LPInitialTableaux for a more detailed discussion
  of this.

A constraint type *T* provides its functionality through static class
constants and static functions. In particular, if the type *T*
describes *k* linear constraints, then it must provide:

* A type alias ``T::Coefficient``, used to store each coefficient of
  each constraint. This may be any signed native C++ integer type.

* A class constant ``std::array<LPConstraintType, k> constraints``,
  indicating the form of each constraint (equality vs inequality). The
  preferred way to access the number of constraints *k* is via
  ``T::constraints.size()``.

* A class constant ``T::Coefficient octAdjustment`` indicating how to
  adjust the coefficients of these linear constraints when using two
  quadrilateral columns to represent an octagon type. See below for
  further discussion on working with octagons in a tableaux. This
  constant is only required for constraint types that work with normal
  surfaces (as opposed to angle structures). For a surface constraint
  that does not work with octagons (i.e., that does not support
  _almost_ normal surfaces) this constant can just be zero.

* A static function ``constexpr bool supported(NormalEncoding)``,
  which indicates whether the given vector encoding is supported by
  the constraint type *T*. This function may assume that the given
  encoding is already supported by the generic tree traversal
  infrastructure, and only needs to test any additional prerequisites
  specific to the constraint type *T*. This function should _only_
  depend upon which coordinates the encoding stores (e.g., it could
  query NormalEncoding::storesTriangles()), and it must not require
  any "semantic guarantees" of the encoding (e.g., it must not query
  NormalEncoding::couldBeNonCompact()).

* Static functions ``bool verify(const NormalSurface&)`` (for
  constraints that work with normal surfaces) and/or ``bool
  verify(const AngleStructure&)`` (for constraints that work with
  angle structures), which test whether the given surface or structure
  satisfies whatever constraints this type represents. This is for
  verification and diagnostic purposes: ideally implementations would
  not just recompute the relevant linear function(s), but would
  instead test this "independently" (e.g., a constraint on Euler
  characterstic might call NormalSurface::eulerChar() and verify the
  result).

* A static function ``void addRows(col, tri, columnPerm)``, which
  explicitly builds equations for the linear function(s) constrained
  by this type. In particular:

* The argument *col* should be of type
  ``detail::LPCol<constraints.size(), Coefficient>*``, and will be a
  C-style array of columns as stored in the initial tableaux. Note
  that the number of columns is not passed explicitly; instead you
  would typically deduce this from ``tri.size()``.

* The argument *tri* should be of type ``const Triangulation<3>&``,
  representing the underlying triangulation.

* The argument *columnPerm* should of type ``const size_t*``, and will
  be a C-style array of integers indicating which columns of the
  initial tableaux correspond to which normal or angle structure
  coordinates. This is the array returned by
  ``LPInitialTableaux<...>::columnPerm()``.

* The purpose of ``addRows()`` is to fill the coefficients for the
  extra constraints into the array of columns *col*. More precisely:
  for each linear constraint, the initial tableaux acquires one new
  variable *x_i* that evaluates the corresponding linear function
  ``f(x)``. This routine creates the corresponding row that sets
  ``f(x) = x_i``. Thus it must construct the coefficients of ``f(x)``
  in the columns corresponding to the "ordinary" normal/angle
  coordinates (remembering to take the permutation *columnPerm* into
  account), and it must set a coefficient of ``-1`` in the column for
  the extra variable *x_i*. The implementation must store these
  coefficients in ``col[...].extra``, and it may assume that these
  coefficients have already been initialised to zero (as promised by
  the LPCol constructor).

* As described in the LPInitialTableaux class notes, it might not be
  possible to construct the linear functions (since the underlying
  triangulation might not satisfy the necessary requirements). In such
  cases this routine should throw an exception, of type
  InvalidArgument if the error should have been preventable with the
  right checks in advance (e.g., the user failed to adhere to some
  precondition), or of type UnsolvedCase if the error was "genuinely"
  unforseeable (e.g., SnapPea unexpectedly retriangulated the input).
  If your constraint class does throw exceptions, it _must_ explain
  this in its class documentation.

If your constraint type works with angle structure coordinates,
remember that your linear constraints must _not_ interact with the
scaling coordinate (the final angle structure coordinate that is used
to projectivise the angle structure polytope into a polyhedral cone).
Your implementation of ``addRows()`` _must_ leave all constraint
coefficients in this column as zero.

Regarding octagon coordinates in almost normal surfaces:

* The LPData class offers support for octagonal almost normal
  surfaces, in which exactly one tetrahedron is allowed to have
  exactly one octagon type. For this we do not store separate columns
  for octagon coordinates; instead we represent an octagon as a _pair_
  of incompatible quadrilaterals within the same tetrahedron. See the
  LPData class notes for details on how this works.

* Depending on the nature of your extra linear constraints, they might
  need adjustment in the presence of octagons (i.e., the coefficient
  of the hypothetical octagon type might not just be the sum of
  coefficients of the two actual quadrilateral types used to represent
  it). For this we use the class constant ``T::octAdjustment``. In
  particular, for each of the two quadrilateral columns used to
  represent an octagon type, the coefficient for each linear
  constraint will be adjusted by adding ``T::octAdjustment``.

* Currently this is a _very_ blunt mechanism: it assumes that the
  adjustment can be made by adding a compile-time constant, and it
  assumes that if there are multiple constraints (i.e.,
  ``T::constraints.size() > 1``), then then they can all be adjusted
  in the same way. This mechanism will be made more flexible if/when
  this becomes necessary.

.. warning::
    The API for this class or function has not yet been finalised.
    This means that the interface may change in new versions of
    Regina, without maintaining backward compatibility. If you use
    this class directly in your own code, please check the detailed
    changelog with each new release to see if you need to make changes
    to your code.

Concepts:
    LPConstraint is a C++ concept. Concepts work with the C++ compiler
    at build time: you cannot test in Python which concepts are
    satisfied by which types. Instead, what this Python wrapper offers
    is the concept _documentation_ (which you are reading now).)doc";

}; // struct LPConstraint

struct LPConstraintType {

// Docstring regina::python::doc::LPConstraintType::Positive
static constexpr const char Positive[] =
R"doc(Indicates a constraint that requires some linear function to be
strictly positive.

A constraint of this type would typically be enforced by calling
LPData::constrainPositive().)doc";

// Docstring regina::python::doc::LPConstraintType::Zero
static constexpr const char Zero[] =
R"doc(Indicates a constraint that requires some linear function to be zero.

A constraint of this type would typically be enforced by calling
LPData::constrainZero().)doc";

// Docstring regina::python::doc::LPConstraintType::__class
static constexpr const char __class[] =
R"doc(Indicates whether a linear constraint describes an equality or an
inequality. This is used with Regina's linear programming machinery.)doc";

}; // struct LPConstraintType

struct LPData {

// Docstring regina::python::doc::LPData::__class
static constexpr const char __class[] =
R"doc(Stores an intermediate tableaux for the dual simplex method, and
contains all of the core machinery for using the dual simplex method.

This class forms part of the tree traversal algorithms for enumerating
and locating normal surfaces, as described in "A tree traversal
algorithm for decision problems in knot theory and 3-manifold
topology", Burton and Ozlen, Algorithmica 65:4 (2013), pp. 772-801,
and "A fast branching algorithm for unknot recognition with
experimental polynomial-time behaviour", Burton and Ozlen,
arXiv:1211.1079. It is also used for locating a single strict angle
structure, and for enumerating all taut angle structures.

This class is designed to represent a state partway through the tree
traversal algorithm, where the tableaux has been altered to constrain
some variables:

* Some variables have been "deactivated". This means we fix them to
  zero permanently, and pretend that the corresponding columns do not
  exist in the matrix. As a result, the rank of the matrix may smaller
  than it was when we began the tree traversal.

* Some variables have been constrained to be positive; as described in
  Burton and Ozlen, it is safe to do this using the non-strict
  inequality x_i ≥ 1 (instead of the strict inequality x_i > 0, which
  is more difficult to enforce). We enforce this constraing using a
  change of variable: we replace the variable x_i with (x_i - 1),
  which is then constrained to be non-negative as usual. The new
  variable (x_i - 1) uses the same column in the tableaux (we perform
  the actual change of variable by editing the tableaux itself using
  column operations). Be warned: as a result, when we arrive at a
  final solution and collect the values of the variables, we must
  remember to _increment_ the values of any such variables by one.

We do not store the full tableaux (which is dense and slow to work
with). Instead we store the matrix of row operations that were applied
to the original starting tableaux (in the notation of Burton and
Ozlen, we store the matrix M_β^{-1}, where M is the original matrix
stored in the class LPInitialTableaux, and β is the current basis).

If the system is infeasible (because the constraints on variables as
described above are too severe), then the contents of the internal
data members are undefined (other than the data member *feasible_*,
which is guaranteed to be ``False``). This is because the code is
optimised to abort any operation as soon as infeasibility is detected,
which may leave the data members in a broken state. If you are not
sure, you should always call isFeasible() before performing any other
query or operation on this tableaux.

This class is designed to be used in a backtracking search, which
means the API is cumbersome but we can quickly rewrite and copy data.
The rules are as follows:

* Before using an LPData object, you must reserve the necessary memory
  by calling reserve() and passing the original starting tableaux.

* After this, you can reset the data by calling one of the
  initialisation routines initStart() or initClone(), and you can call
  these initialisation routines as often as you like.

Like LPInitialTableaux, this class can enforce additional linear
constraints (such as positive Euler characteristic) through the
template parameter Constraint. If there are no such constraints,
simply use the template parameter LPConstraintNone.

In the context of normal surfaces (not angle structures): Although the
underlying coordinate system is based on quadrilaterals and
(optionally) triangles, this class has elementary support for octagons
also, as seen in _almost_ normal surface theory. For the purposes of
this class, an octagon is represented as a pair of quadrilaterals of
different types in the same tetrahedron: these meet the boundary of
the tetrahedron in the same arcs as a single octagon, and therefore
interact with the matching equations in the same way.

To declare that you will be using octagons in some tetrahedron, you
must call constrainOct(quad1, quad2), where *quad1* and *quad2* are
the two corresponding quadrilateral columns. This will have the
following effects, all of which may alter the tableaux:

* There will be some changes of variable. One of the two variables x_i
  will be replaced with (x_i - 1), forcing the number of octagons to
  be positive. The other variable x_j will be replaced with (x_j -
  x_i), which will be set to zero and deactivated. There is no
  guarantee as to which of the two variables *quad1* and *quad2* will
  be kept and which will be deactivated: this will depend on the
  layout of the tableaux when constrainOct() is called.

* If you are imposing additional constraints through the LPConstraint
  template parameter, the corresponding linear constraint functions
  may change their values (since the coefficients they use for octagon
  types need not be related to the coefficients for the two
  corresponding quadrilateral columns). Any such changes, if
  necessary, are encoded by the constant Constraint::octAdjustment.

This class has been optimised to ensure that you only have one octagon
type declared at any given time (which is consistent with the
constraints of almost normal surface theory).

This class implements C++ move semantics and adheres to the C++
Swappable requirement. However, due to the unusual create-reserve-
initialise procedure, it does not support copying (either by copy
construction or copy assignment). Because of the move semantics, this
class avoids deep copies, even when passing or returning objects by
value.

Python:
    This is a heavily templated class; nevertheless, many variants are
    now made available to Python users. Each class name is of the form
    LPData_*Constraint*, where the suffix *Constraint* is an
    abbreviated version of the *Constraint* template parameter; this
    suffix is omitted entirely for the common case LPConstraintNone.
    An example of such a Python class name is
    ``LPData_EulerPositive``. You are encouraged to look through the
    Regina namespace to see which constraint classes are supported
    under Python. In all cases, the IntType parameter is taken to be
    regina::Integer.

Template parameter ``Constraint``:
    a specification of any extra linear constraints that should be
    enforced, or LPConstraintNone if there are none. See the notes
    above for details.

Template parameter ``IntType``:
    the integer type to use throughout this class, including for all
    tableaux elements as well as the matrix of row operations that we
    apply to the original starting tableaux. The only place this
    integer type is _not_ used is for intermediate calculations when
    finding an initial basis using Gauss-Jordan elimination (which
    always uses arbitrary-precision integers). If you are using a
    fixed-precision integer type here (such as NativeInteger), be
    aware that there will be no testing for overflow: it is your
    responsibility to prove in advance that overflow will never occur
    as you operate on the tableaux via routines such as
    constrainZero(), constrainPositive(), and constrainOct().

.. warning::
    The API for this class or function has not yet been finalised.
    This means that the interface may change in new versions of
    Regina, without maintaining backward compatibility. If you use
    this class directly in your own code, please check the detailed
    changelog with each new release to see if you need to make changes
    to your code.)doc";

// Docstring regina::python::doc::LPData::__default
static constexpr const char __default[] =
R"doc(Constructs a new tableaux. You _must_ call reserve() before doing
anything else with this tableaux.)doc";

// Docstring regina::python::doc::LPData::columns
static constexpr const char columns[] =
R"doc(Returns the number of columns in this tableaux.

Note that, if we are imposing extra constraints through the
*Constraint* template parameter, then there will be extra variables to
enforce these, and so the number of columns will be larger than in the
original matching equation matrix.

Returns:
    the number of columns.)doc";

// Docstring regina::python::doc::LPData::constrainOct
static constexpr const char constrainOct[] =
R"doc(Declares that two quadrilateral coordinates within a tetrahedron are
to be combined into a single octagon coordinate, for use with almost
normal surfaces, and constrains the system accordingly.

This constrains the system in several ways, as discussed in detail in
the LPData class notes. In theory, we set the two quadrilateral
coordinates to be equal, and also insist that the number of octagons
be strictly positive. In practice, we do this through several changes
of variable; see the LPData class notes for a detailed discussion of
precisely how the variables and tableaux will change.

This routine will work even if one of the given quadrilateral
variables has already been deactivated, but in this case the routine
will immediately set the system to infeasible and return.

This routine is not used with angle structure coordinates.

Precondition:
    This is the first time constrainOct() has been called on this
    tableaux. This is because this class can only handle one octagon
    type in the entire system.

Precondition:
    Variables *quad1* and *quad2* represent different quadrilateral
    coordinates in the same tetrahedron of the underlying
    triangulation.

.. warning::
    If you have previously called constrainPositive() or
    constrainOct() on one of the given variables, then these prior
    routines will have performed a change of variable. Any new call to
    constrainOct() involving this same variable will constrain the
    _new_ variable, not the original, and so might not have the
    intended effect.

Parameter ``quad1``:
    one of the two quadrilateral types that we combine to form the new
    octagon type. This should be a column index with respect to this
    tableaux (i.e., it must take into account any permutation of
    columns from the original matching equations).

Parameter ``quad2``:
    the other of the two quadrilateral types that we combine to form
    the new octagon type. Again this should be a column index with
    respect to this tableaux.)doc";

// Docstring regina::python::doc::LPData::constrainPositive
static constexpr const char constrainPositive[] =
R"doc(Constrains this system further by constraining the given variable to
be strictly positive. We do this using a change of variable that
effectively replaces x_pos with the new variable x'_pos = x_pos - 1
(which we simply constrain to be non-negative as usual). See the
LPData class notes for details.

This routine will work even if the given variable has already been
deactivated, but in this case the routine will immediately set the
system to infeasible and return.

.. warning::
    If you have previously called constrainPositive() or
    constrainOct() on this variable, then these prior routines will
    have performed a change of variable. Any new call to
    constrainPositive() on this same variable will constrain the _new_
    variable, not the original, and so might not have the intended
    effect.

Parameter ``pos``:
    the index of the variable that is to be constrained as positive.
    This must be between 0 and origTableaux_->columns()-1 inclusive.
    The index should be with respect to this tableaux (i.e., it must
    take into account any permutation of columns from the original
    matching equations).)doc";

// Docstring regina::python::doc::LPData::constrainZero
static constexpr const char constrainZero[] =
R"doc(Constrains this system further by setting the given variable to zero
and deactivating it. See the LPData class notes for details.

This routine will work even if the given variable has already been
deactivated (and it will do nothing in this case).

.. warning::
    If you have previously called constrainPositive() or
    constrainOct() on this variable, then these prior routines will
    have performed a change of variable. Any new call to
    constraintZero() on this same variable will constraint the _new_
    variable, not the original, and so might not have the intended
    effect.

Parameter ``pos``:
    the index of the variable that is to be set to zero. This must be
    between 0 and origTableaux_->columns()-1 inclusive. The index
    should be with respect to this tableaux (i.e., it must take into
    account any permutation of columns from the original matching
    equations).)doc";

// Docstring regina::python::doc::LPData::coordinateColumns
static constexpr const char coordinateColumns[] =
R"doc(Returns the number of columns in this tableaux that correspond to
normal coordinates or angle structure coordinates. This is precisely
the number of columns in the original matrix of matching equations.

Returns:
    the number of normal or angle structure coordinate columns.)doc";

// Docstring regina::python::doc::LPData::extractStrictSolution
static constexpr const char extractStrictSolution[] =
R"doc(Extracts the values of the individual variables from the current
basis, with some modifications, for use with strict angle structures.
The values of the variables will be returned in vector form, using the
type *Ray*.

Like extractSurfaceSolution(), this routine extracts the values of the
individual variables from the current basis and returns them in vector
form using type *Ray*. It orders the variables according to the
original angle structure equations from the underlying triangulation
(not the reordered coordinates in the tableaux), it undoes any changes
of variable caused by calls to constrainPositive(), and it scales the
result to give the smallest possible integer vector.

This routine is not used as an internal part of the tree traversal
algorithm; instead it is offered as a helper routine for
reconstructing the angle structures that result.

Precondition:
    Every coordinate column (including the final scaling coordinate
    column) has had exactly one call to constrainPositive(), and no
    calls at all to constraintOct(). Note that this is consistent with
    how Regina searches for a strict angle structure. Any additional
    columns arising from the *Constraint* template parameter are
    exempt from this requirement.

Template parameter ``Ray``:
    the vector type to use to return the extracted values. The
    ``std::common_type_t`` constraint on *Ray* ensures that no
    information will be lost (e.g., through overflow) when converting
    integers to the element type for *Ray*.

Returns:
    a vector containing the values of all the variables. This vector
    will have length origTableaux_->coordinateColumns().)doc";

// Docstring regina::python::doc::LPData::extractSurfaceSolution
static constexpr const char extractSurfaceSolution[] =
R"doc(Extracts the values of the individual variables from the current
basis, with some modifications, for use with normal and almost normal
surfaces. The values of the variables will be returned in vector form,
using the type *Ray*.

The modifications are as follows:

* We extract variables that correspond to the original matching
  equations obtained from the underlying triangulation, _not_ the
  current tableaux and _not_ even the original starting tableaux. In
  other words, when we fill the resulting vector, we undo the column
  permutation described by LPInitialTableaux::columnPerm(), and we
  undo any changes of variable that were caused by calls to
  constrainPositive() and/or constrainOct().

* To ensure that the variables are all integers, we scale the
  resulting vector by the smallest positive rational multiple for
  which all elements of the vector are integers.

This routine is not used as an internal part of the tree traversal
algorithm; instead it is offered as a helper routine for
reconstructing the normal surfaces that result.

Precondition:
    No individual coordinate column has had more than one call to
    either of constrainPositive() or constrainOct() (otherwise the
    coordinate will not be correctly reconstructed). Any additional
    columns arising from the *Constraint* template parameter are
    exempt from this requirement.

Python:
    The type vector should be passed as a Python list of integers (for
    example, in the enumeration of normal surfaces, there would be one
    integer per tetrahedron, each equal to 0, 1, 2 or 3). The template
    parameter *Ray* is taken to be ``VectorInt``.

Template parameter ``Ray``:
    the vector type to use to return the extracted values. The
    ``std::common_type_t`` constraint on *Ray* ensures that no
    information will be lost (e.g., through overflow) when converting
    integers to the element type for *Ray*.

Parameter ``beginTypes``:
    the beginning of the type vector corresponding to the current
    state of this tableaux, indicating which variables were previously
    fixed as positive via calls to constrainPositive(). This is
    necessary because LPData does not keep such historical data on its
    own. The length of this type vector must be ``5n`` if the tableaux
    has both quadrilateral and triangle coordinate columns, or ``n``
    if it has quadrilateral columns only, where *n* is the number of
    tetrahedra in the underlying triangulation. The order of these
    types should be with respect to the permuted columns (i.e., it
    should reflect the columns as they are stored in this tableaux,
    not the original matching equations).

Returns:
    a vector containing the values of all the variables. This vector
    will have length origTableaux_->coordinateColumns().)doc";

// Docstring regina::python::doc::LPData::extractTautSolution
static constexpr const char extractTautSolution[] =
R"doc(Extracts the values of the individual variables from the current
basis, with some modifications, for use with taut angle structures.
The values of the variables will be returned in vector form, using the
type *Ray*.

Like extractSurfaceSolution(), this routine extracts the values of the
individual variables from the current basis and returns them in vector
form using type *Ray*. It orders the variables according to the
original angle structure equations from the underlying triangulation
(not the reordered coordinates in the tableaux), it undoes any changes
of variable caused by calls to constrainPositive(), and it scales the
result to give the smallest possible integer vector.

This routine is not used as an internal part of the tree traversal
algorithm; instead it is offered as a helper routine for
reconstructing the angle structures that result.

Precondition:
    The scaling coordinate column has had exactly one call to
    constrainPositive(), and there have been no other calls to
    constrainPositive() or constrainOct() amongst any of the
    coordinate columns. Note that this is consistent with how Regina
    searches for taut angle structures. Any additional columns arising
    from the *Constraint* template parameter are exempt from this
    requirement.

Template parameter ``Ray``:
    the vector type to use to return the extracted values. The
    ``std::common_type_t`` constraint on *Ray* ensures that no
    information will be lost (e.g., through overflow) when converting
    integers to the element type for *Ray*.

Returns:
    a vector containing the values of all the variables. This vector
    will have length origTableaux_->coordinateColumns().)doc";

// Docstring regina::python::doc::LPData::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the given tableaux.

This global routine simply calls LPData<IntType, Constraint>::swap();
it is provided so that LPData<IntType, Constraint> meets the C++
Swappable requirements.

Parameter ``a``:
    the first tableaux whose contents should be swapped.

Parameter ``b``:
    the second tableaux whose contents should be swapped.)doc";

// Docstring regina::python::doc::LPData::initClone
static constexpr const char initClone[] =
R"doc(Initialises this tableaux to be a clone of the given tableaux. This is
used in the tree traversal algorithm as we work our way down the
search tree, and child nodes "inherit" tableaux from their parent
nodes.

Precondition:
    reserve() has already been called.

Parameter ``parent``:
    the tableaux to clone.)doc";

// Docstring regina::python::doc::LPData::initStart
static constexpr const char initStart[] =
R"doc(Initialises this tableaux by beginning at the original starting
tableaux and working our way to any feasible basis.

This routine also explicitly enforces the additional constraints from
the *Constraint* template parameter (i.e., this routine is responsible
for forcing the corresponding linear function(s) to be zero or
strictly positive as appropriate).

It is possible that a feasible basis cannot be found; you should test
isFeasible() after running this routine to see whether this is the
case.

Precondition:
    reserve() has already been called.)doc";

// Docstring regina::python::doc::LPData::isActive
static constexpr const char isActive[] =
R"doc(Determines whether the given variable is currently active. See the
LPData class notes for details.

Parameter ``pos``:
    the index of the variable to query. This must be between 0 and
    origTableaux_->columns()-1 inclusive. The index should be with
    respect to this tableaux (i.e., it must take into account any
    permutation of columns from the original matching equations).)doc";

// Docstring regina::python::doc::LPData::isFeasible
static constexpr const char isFeasible[] =
R"doc(Returns whether or not this system is feasible.

A system may become infeasible when we add too many extra constraints
on the variables (such as forcing them to be positive, or setting them
to zero); see the LPData class notes for details on these constraints.

.. warning::
    As explained in the class notes, if this system is infeasible then
    any queries or operations (other than calling isFeasible() itself)
    are undefined.

Returns:
    ``True`` if this system is feasible, or ``False`` if it is
    infeasible.)doc";

// Docstring regina::python::doc::LPData::reserve
static constexpr const char reserve[] =
R"doc(Reserves enough memory for this tableaux to work with. You _must_ call
this routine before doing anything else with this tableaux.

The data in this tableaux will not be initialised, and the contents
and behaviour of this tableaux will remain undefined until you call
one of the initialisation routines initStart() or initClone().

Parameter ``origTableaux``:
    the original starting tableaux that holds the adjusted matrix of
    matching equations, before the tree traversal algorithm began.)doc";

// Docstring regina::python::doc::LPData::sign
static constexpr const char sign[] =
R"doc(Returns the sign of the given variable under the current basis. This
does _not_ attempt to "undo" any changes of variable caused by prior
calls to constrainPositive() or constrainOct(); it simply tests the
sign of the variable in the given column of the tableaux in its
current form.

Specifically: if the given variable is inactive or non-basic, this
routine returns zero. If the given variable is in the basis, this
routine returns the sign of the corresponding integer on the right-
hand side of the tableaux.

Parameter ``pos``:
    the index of the variable to query. This must be between 0 and
    origTableaux_->columns()-1 inclusive. The index should be with
    respect to this tableaux (i.e., it must take into account any
    permutation of columns from the original matching equations).

Returns:
    the sign of the variable as described above; this will be either
    1, 0 or -1.)doc";

// Docstring regina::python::doc::LPData::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given tableaux.

It does not matter if the two tableaux have different sizes, or if one
or both is unintialised; if so then these properties will be swapped
also.

Parameter ``other``:
    the tableaux whose contents should be swapped with this.)doc";

}; // struct LPData

struct LPInitialTableaux {

// Docstring regina::python::doc::LPInitialTableaux::__class
static constexpr const char __class[] =
R"doc(Stores an adjusted matrix of homogeneous linear matching equations
based on a given triangulation, in sparse form. Typically these will
be the normal surface matching equations in some coordinate system, or
the angle structure equations.

This class forms part of the tree traversal algorithms for enumerating
and locating normal surfaces, as described in "A tree traversal
algorithm for decision problems in knot theory and 3-manifold
topology", Burton and Ozlen, Algorithmica 65:4 (2013), pp. 772-801,
and "A fast branching algorithm for unknot recognition with
experimental polynomial-time behaviour", Burton and Ozlen,
arXiv:1211.1079. It is also used for locating a single strict angle
structure, and for enumerating all taut angle structures.

The adjustments (which are all carried out in the LPInitialTableaux
class constructor) are as follows:

* the rows of the matching equation matrix have been reordered so that
  the first rank() rows are full rank;

* the columns of the matching equation matrix have been reordered
  according to the permutation returned by columnPerm(). This is a
  heuristic reordering designed to improve the performance of the tree
  traversal algorithm; see columnPerm() for a list of constraints that
  such a reordering must satisfy.

There is also optional support for adding extra linear constraints
(such as a constraint on Euler characteristic for normal surfaces).
These extra constraints are supplied by the template parameter
*Constraint*, and will generate additional rows and columns (one for
each element of the array ``Constraint::constraints``). These
additional rows and columns will be used by the additional variables
that evaluate the corresponding linear functions. If there are no
additional constraints, simply use the template parameter
LPConstraintNone.

For some *Constraint* template arguments, Regina may discover at
runtime that it is impossible to add the corresponding extra linear
constraints (e.g., the constraints might require some preconditions on
the underlying triangulation that are not met). In this case, the
LPInitialTableaux class constructor will throw an exception, as noted
in the constructor documentation below.

This class is optimised for working with _columns_ of the matrix (in
particular, multiplying columns of this matrix by rows of some other
matrix).

This class works with a broad class of vector encodings for normal
surfaces or angle structures, as described by the LPSystem class, and
within that broad class it does not know _which_ particular encoding
or underlying coordinate system is being used. In particular, the
matching equations it uses will _always_ be one of the standard tri-
quad normal matching equations (if LPSystem::standard() is ``True``),
the quad normal matching equations (if LPSystem::quad() is ``True``),
or the homogeneous angle equations (if LPSystem::angles() is true). If
you need to add extra matching equations beyond these, use the
*Constraint* template argument as outlined above. If you need to
support more exotic vector encodings (e.g., for octagonal almost
normal surfaces), you will need to find a way to represent it using
one of these three broad classes; see the LPData class notes for how
this is done with octagons.

This class implements C++ move semantics and adheres to the C++
Swappable requirement. It is designed to avoid deep copies wherever
possible, even when passing or returning objects by value.

.. warning::
    The implementation of this class relies on the fact that the sum
    of _absolute values_ of all coefficients in each column is at most
    four (not counting the rows for any optional extra constraints).
    If you are extending this class to work with more general matching
    equation matrices, you may need to change the implementation
    accordingly.

Python:
    This is a heavily templated class; nevertheless, many variants are
    now made available to Python users. Each class name is of the form
    LPInitialTableaux_*Constraint*, where the suffix *Constraint* is
    an abbreviated version of the *Constraint* template parameter;
    this suffix is omitted entirely for the common case
    LPConstraintNone. An example of such a Python class name is
    ``LPInitialTableaux_NonSpun``. You are encouraged to look through
    the Regina namespace to see which constraint classes are supported
    under Python.

.. warning::
    The API for this class or function has not yet been finalised.
    This means that the interface may change in new versions of
    Regina, without maintaining backward compatibility. If you use
    this class directly in your own code, please check the detailed
    changelog with each new release to see if you need to make changes
    to your code.)doc";

// Docstring regina::python::doc::LPInitialTableaux::__copy
static constexpr const char __copy[] = R"doc(Creates a new copy of the given matrix.)doc";

// Docstring regina::python::doc::LPInitialTableaux::__init
static constexpr const char __init[] =
R"doc(Construts this adjusted sparse matrix of matching equations.

Note that LPInitialTableaux does not copy the given triangulation; it
merely keeps a reference to it. The triangulation should not change
during the lifespan of this object.

Precondition:
    The given triangulation is non-empty.

Exception ``InvalidArgument``:
    It was not possible to add the extra constraints from the
    *Constraint* template argument, due to an error which should have
    been preventable with the right checks in advance. Such exceptions
    are generated by the *Constraint* class, and so you should consult
    the class documentation for your chosen *Constraint* template
    argument to see if this is a possibility.

Exception ``InvalidArgument``:
    It was not possible to add the extra constraints from the
    *Constraint* template argument, due to an error that was
    "genuinely" unforseeable. Again, such exceptions are generated by
    your chosen *Constraint* class, and you should consult its
    documentation to see if this is a possibility.

Parameter ``tri``:
    the underlying 3-manifold triangulation.

Parameter ``encoding``:
    the normal surface vector encoding that we are using for our
    enumeration task. This may be any valid NormalEncoding object,
    including the special angle structure encoding.

Parameter ``enumeration``:
    ``True`` if we should optimise the tableaux for a full enumeration
    of vertex surfaces or taut angle structures, or ``False`` if we
    should optimise the tableaux for an existence test (such as
    searching for a non-trivial normal disc or sphere, or a strict
    angle structure).)doc";

// Docstring regina::python::doc::LPInitialTableaux::columnPerm
static constexpr const char columnPerm[] =
R"doc(Returns the permutation that describes how the columns of the matching
equation matrix were reordered. This permutation maps column numbers
in this adjusted matching equation matrix to column numbers in the
original (unmodified) matching equation matrix that was originally
derived from the triangulation.

The permutation is returned as an array of columns() integers, such
that column *i* of this adjusted matrix corresponds to column
``columnPerm()[i]`` of the original matrix.

If you are imposing additional constraints through the *Constraint*
template parameter, then the corresponding extra variables will be
included in the permutation; however, these are never moved and will
always remain the rightmost variables in this system (i.e., the
columns of highest index).

As well as the requirement that this is a genuine permutation of
0,...,columns()-1, this array will also adhere to the following
constraints. In the following discussion, *n* refers to the number of
tetrahedra in the underlying triangulation.

* The quadrilateral coordinate columns must appear as the first 3*n*
  columns of the adjusted matrix. In particular, when working in the
  7*n*-dimensional standard normal coordinate system, the remaining
  4*n* triangle coordinate columns must appear last.

* The quadrilateral coordinate columns must be grouped by tetrahedron
  and ordered by quadrilateral type. In other words, for each *i* =
  0,...,*n*-1, there will be some tetrahedron *j* for which the three
  columns 3*i*, 3*i*+1 and 3*i*+2 refer to the quadrilaterals in
  tetrahedron *j* of types 0, 1 and 2 respectively. Phrased loosely,
  we are allowed to reorder the tetrahedra, but not the quadrilateral
  coordinates within each tetrahedron.

* The triangle coordinate columns (if we are working in standard
  normal coordinates) must likewise be grouped by tetrahedron, and
  these tetrahedra must appear in the same order as for the
  quadrilateral types. In other words, for each *i* = 0,...,*n*-1, the
  quadrilateral columns 3*i*, 3*i*+1 and 3*i*+2 and the triangle
  columns 3*n*+4*i*, 3*n*+4*i*+1, 3*n*+4*i*+2 and 3*n*+4*i*+3 all
  refer to the same tetrahedron.

* For angle structure coordinates, the constraints are analogous to
  those for quadrilateral coordinates: the angle coordinates must be
  grouped by tetrahedron and ordered by angle type, and the final
  scaling coordinate must remain last.

Python:
    This routine returns a Python list.

Returns:
    details of the permutation describing how columns were reordered.)doc";

// Docstring regina::python::doc::LPInitialTableaux::columns
static constexpr const char columns[] =
R"doc(Returns the number of columns in this matrix.

Note that, if we are imposing extra constraints through the
*Constraint* template parameter, then there will be extra variables to
enforce these, and so the number of columns will be larger than in the
original matching equation matrix.

Returns:
    the number of columns.)doc";

// Docstring regina::python::doc::LPInitialTableaux::coordinateColumns
static constexpr const char coordinateColumns[] =
R"doc(Returns the number of columns that correspond to normal coordinates or
angle structure coordinates. This is precisely the number of columns
in the original matrix of matching equations.

Returns:
    the number of normal or angle structure coordinate columns.)doc";

// Docstring regina::python::doc::LPInitialTableaux::fillInitialTableaux
static constexpr const char fillInitialTableaux[] =
R"doc(Fills the given matrix with the contents of this matrix. This
effectively copies this sparse but highly specialised matrix
representation into a dense but more flexible matrix representation.

Precondition:
    The given matrix has already been initialised to size rank() *
    columns(), and all of its elements have already been set to zero.
    Note that this can all be arranged by calling the constructor
    LPMatrix::LPMatrix(size_t, size_t).

Parameter ``m``:
    the matrix to fill.)doc";

// Docstring regina::python::doc::LPInitialTableaux::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the given matrices.

This global routine simply calls
LPInitialTableaux<Constraint>::swap(); it is provided so that
LPInitialTableaux<Constraint> meets the C++ Swappable requirements.

Parameter ``a``:
    the first matrix whose contents should be swapped.

Parameter ``b``:
    the second matrix whose contents should be swapped.)doc";

// Docstring regina::python::doc::LPInitialTableaux::multColByRow
static constexpr const char multColByRow[] =
R"doc(Computes the inner product of (i) the given row of the given matrix
with (ii) the given column of this matrix.

This routine is optimised to use the sparse representation of columns
in this matrix.

Precondition:
    The given matrix *m* has precisely rank() columns.

Parameter ``m``:
    the matrix whose row we will use in the inner product.

Parameter ``mRow``:
    the row of the matrix *m* to use in the inner product.

Parameter ``thisCol``:
    the column of this matrix to use in the inner product.

Returns:
    the resulting inner product.)doc";

// Docstring regina::python::doc::LPInitialTableaux::multColByRowOct
static constexpr const char multColByRowOct[] =
R"doc(A variant of multColByRow() that takes into account any adjustments to
the tableaux that are required when this is a quadrilateral column
being used to represent an octagon type.

The LPData class offers support for octagonal almost normal surfaces,
in which exactly one tetrahedron is allowed to have exactly one
octagon type. We represent such an octagon as a _pair_ of incompatible
quadrilaterals within the same tetrahedron. See the LPData class notes
for details on how this works.

In some settings where we are using additional constraints through the
*Constraint* template parameter, these extra constraints behave
differently in the presence of octagons (i.e., the coefficient of the
octagon type is not just the sum of coefficients of the two
constituent quadrilateral types). This routine effectively allows us
to adjust the tableaux accordingly.

Specifically: this routine computes the inner product of (i) the given
row of the given matrix with (ii) the given column of this matrix. We
assume that the given column of this matrix describes one of the two
quadrilateral coordinates in some tetrahedron that together form an
octagon type, and (via the information given by
Constraint::octAdjustment) we implicitly adjust the coefficients of
our extra constraints accordingly.

This routine is optimised to use the sparse representation of columns
in this matrix.

This routine is not used with angle structure coordinates.

Precondition:
    The given matrix *m* has precisely rank() columns.

Precondition:
    Column *thisCol* of this matrix describes one of the two
    quadrilateral coordinates that are being combined to form an
    octagon type within some tetrahedron.

Parameter ``m``:
    the matrix whose row we will use in the adjusted inner product.

Parameter ``mRow``:
    the row of the matrix *m* to use in the adjusted inner product.

Parameter ``thisCol``:
    the column of this matrix to use in the adjusted inner product.

Returns:
    the resulting adjusted inner product.)doc";

// Docstring regina::python::doc::LPInitialTableaux::rank
static constexpr const char rank[] =
R"doc(Returns the rank of this matrix.

Note that, if we are imposing extra constraints through the
*Constraint* template parameter, then there will be extra variables to
enforce these, and so the rank will be larger than the rank of the
original matching equation matrix.

Returns:
    the matrix rank.)doc";

// Docstring regina::python::doc::LPInitialTableaux::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given matrix.

It does not matter if the two matrices have different sizes, and/or
work with different vector encodings; if so then these properties will
be swapped also.

Parameter ``other``:
    the matrix whose contents should be swapped with this.)doc";

// Docstring regina::python::doc::LPInitialTableaux::system
static constexpr const char system[] =
R"doc(Returns the broad class of vector encodings that this tableaux works
with. This broad class is deduced from the vector encoding that was
passed to the class constructor, and it completely determines which
matching equations were generated as a result.

See the LPInitialTableaux class notes for more information on these
three broad classes and how they affect the tableaux.

Returns:
    the class of vector encodings used by this tableaux.)doc";

// Docstring regina::python::doc::LPInitialTableaux::tri
static constexpr const char tri[] =
R"doc(Returns the underlying 3-manifold triangulation from which the
matching equations were derived.

Returns:
    the underlying triangulation.)doc";

}; // struct LPInitialTableaux

struct LPMatrix {

// Docstring regina::python::doc::LPMatrix::__class
static constexpr const char __class[] =
R"doc(A matrix class for use with linear programming.

This class is used in the tree traversal algorithms for enumerating
and locating vertex normal surfaces, as described in "A tree traversal
algorithm for decision problems in knot theory and 3-manifold
topology", Burton and Ozlen, Algorithmica 65:4 (2013), pp. 772-801,
and "A fast branching algorithm for unknot recognition with
experimental polynomial-time behaviour", Burton and Ozlen,
arXiv:1211.1079. It is also used for locating a single strict angle
structure, and for enumerating all taut angle structures.

The operations on this matrix class are tailored and optimised
specifically for use with the dual simplex method in the context of a
repetitive backtracking search. As a result, the API is cumbersome and
highly specialised, which makes this matrix class inappropriate for
general use. If you just want a general-use integer matrix class, use
MatrixInt instead.

It is _critical_ that, before using an LPMatrix, you reserve space for
its elements, and then fix a specific size. A matrix for which both
tasks have been done will be called *initialised*. You can initialise
a matrix in one of two ways:

* by using the (*rows*, *columns*) constructor, which does everything
  for you;

* by using the default (no-arguments) constructor, then calling
  reserve(), and then calling one of the initialisation routines
  initClone() or initIdentity().

You may call the initialisation initClone() and initIdentity()
routines more than once (e.g., during a backtracking search), and you
may use different matrix sizes each time. However, you may never use
more elements than you originally reserved space for.

This matrix is stored in dense form. All elements are of the integer
class *IntType*, which is supplied as a template argument.

This class implements C++ move semantics and adheres to the C++
Swappable requirement. However, due to the unusual create-reserve-
initialise procedure, it does not support copying (either by copy
construction or copy assignment). Because of the move semantics, this
class avoids deep copies, even when passing or returning objects by
value.

Python:
    The template argument *IntType* is taken to be regina::Integer.

.. warning::
    The API for this class or function has not yet been finalised.
    This means that the interface may change in new versions of
    Regina, without maintaining backward compatibility. If you use
    this class directly in your own code, please check the detailed
    changelog with each new release to see if you need to make changes
    to your code.)doc";

// Docstring regina::python::doc::LPMatrix::__default
static constexpr const char __default[] =
R"doc(Creates an uninitialised matrix with no memory storage.

You _must_ call reserve() and then either initClone() or
initIdentity() before this matrix will become initialised.)doc";

// Docstring regina::python::doc::LPMatrix::__eq
static constexpr const char __eq[] =
R"doc(Determines whether this and the given matrix are equal.

Two matrices are equal if and only if their dimensions are the same,
and the corresponding elements of each matrix are equal.

It is safe to compare matrices of different dimensions, and it is safe
to compare matrices that might not yet be initialised. Two
uninitialised matrices will compare as equal.

Parameter ``other``:
    the matrix to compare with this.

Returns:
    ``True`` if and only if the two matrices are equal.)doc";

// Docstring regina::python::doc::LPMatrix::__init
static constexpr const char __init[] =
R"doc(Creates a fully initialised *rows* by *cols* matrix with all elements
set to zero.

This routine reserves space for precisely *rows* * *cols* elements. In
other words, you may later re-initialise the matrix to become smaller
if you like, but you cannot re-initialise the matrix to become larger.

Parameter ``rows``:
    the number of rows in the new matrix. This must be strictly
    positive.

Parameter ``cols``:
    the number of columns in the new matrix. This must be strictly
    positive.)doc";

// Docstring regina::python::doc::LPMatrix::columns
static constexpr const char columns[] =
R"doc(Returns the number of columns in this matrix. This relates to the
currently assigned matrix size, not the total amount of memory that
was originally reserved.

Returns:
    the number of columns.)doc";

// Docstring regina::python::doc::LPMatrix::combRow
static constexpr const char combRow[] =
R"doc(Applies a particular row operation to this matrix.

Specifically, row *dest* will be replaced with the linear combination:
(*destCoeff* * row *dest* - *srcCoeff* * row *src*) / *div*.

Precondition:
    *dest* and *src* are not equal.

Precondition:
    It is known in advance that every integer in (*destCoeff* * row
    *dest* - *srcCoeff* * row *src*) will be divisible by *div*. In
    other words, it is known in advance that we can use exact integer
    division without remainders.

Parameter ``destCoeff``:
    the coefficient applied to row *dest* in the linear combination.

Parameter ``dest``:
    the index of the row to replace. This must be between 0 and
    rows()-1 inclusive.

Parameter ``srcCoeff``:
    the coefficient applied to row *src* in the linear combination.

Parameter ``src``:
    the index of the other row used in this linear combination. This
    must be between 0 and rows()-1 inclusive.

Parameter ``div``:
    the integer to divide the final row by. This must be non-zero.)doc";

// Docstring regina::python::doc::LPMatrix::combRowAndNorm
static constexpr const char combRowAndNorm[] =
R"doc(Applies a particular row operation to this matrix, and then
normalises.

Specifically, row *dest* will be replaced with the linear combination:
(*destCoeff* * row *dest* - *srcCoeff* * row *src*); then, if row
*dest* is non-zero, it will be normalised by dividing through by the
gcd of its elements. Note that this gcd is always taken to be positive
(i.e., the final normalisation will never change the signs of the
elements in the row).

Precondition:
    *dest* and *src* are not equal.

Parameter ``destCoeff``:
    the coefficient applied to row *dest* in the linear combination.

Parameter ``dest``:
    the index of the row to replace. This must be between 0 and
    rows()-1 inclusive.

Parameter ``srcCoeff``:
    the coefficient applied to row *src* in the linear combination.

Parameter ``src``:
    the index of the other row used in this linear combination. This
    must be between 0 and rows()-1 inclusive.

Returns:
    the positive gcd that row *dest* was scaled down by, or 0 if row
    *dest* is entirely zero.)doc";

// Docstring regina::python::doc::LPMatrix::entry
static constexpr const char entry[] =
R"doc(Returns a read-write reference to the given element of this matrix.

Python:
    In general, to assign values to matrix elements you should use the
    Python-only set() routine. This entry() routine does give read-
    write access to matrix elements in Python, but it does not allow
    them to be set using the assignment operator. In other words, code
    such as ``matrix.entry(r, c).negate()`` will work, but
    ``matrix.entry(r, c) = value`` will not; instead you will need to
    call ``matrix.set(r, c, value)``.

Parameter ``row``:
    the row of the requested element. This must be between 0 and
    rows()-1 inclusive.

Parameter ``col``:
    the column of the requested element. This must be between 0 and
    columns()-1 inclusive.)doc";

// Docstring regina::python::doc::LPMatrix::entry_2
static constexpr const char entry_2[] =
R"doc(Returns a read-only reference to the given element of this matrix.

Parameter ``row``:
    the row of the requested element. This must be between 0 and
    rows()-1 inclusive.

Parameter ``col``:
    the column of the requested element. This must be between 0 and
    columns()-1 inclusive.)doc";

// Docstring regina::python::doc::LPMatrix::global_swap
static constexpr const char global_swap[] =
R"doc(Swaps the contents of the given matrices.

This global routine simply calls LPMatrix<IntType>::swap(); it is
provided so that LPMatrix<IntType> meets the C++ Swappable
requirements.

Parameter ``a``:
    the first matrix whose contents should be swapped.

Parameter ``b``:
    the second matrix whose contents should be swapped.)doc";

// Docstring regina::python::doc::LPMatrix::initClone
static constexpr const char initClone[] =
R"doc(Initialises this matrix to a copy of the given matrix.

This matrix does not yet need to be initialised, but it does need to
have enough space reserved.

You may call this routine on an already-initialised matrix, and you
may use this routine to assign it a different size (as long as enough
space was originally reserved).

Precondition:
    If this matrix has not been initialised before, then reserve()
    must have already been called.

Precondition:
    This matrix has enough space reserved for at least clone.rows() *
    clone.columns() elements.

Parameter ``clone``:
    the matrix to copy.)doc";

// Docstring regina::python::doc::LPMatrix::initIdentity
static constexpr const char initIdentity[] =
R"doc(Initialises this matrix to the identity matrix of the given size.

This matrix does not yet need to be initialised, but it does need to
have enough space reserved.

You may call this routine on an already-initialised matrix, and you
may use this routine to assign it a different size (as long as enough
space was originally reserved).

Precondition:
    If this matrix has not been initialised before, then reserve()
    must have already been called.

Precondition:
    This matrix has enough space reserved for at least *size* * *size*
    elements.

Parameter ``size``:
    the number of rows, and also the number of columns, that will be
    assigned to this matrix. This must be strictly positive.)doc";

// Docstring regina::python::doc::LPMatrix::negateRow
static constexpr const char negateRow[] =
R"doc(Negates all elements in the given row of this matrix.

Parameter ``row``:
    the row whose elements should be negated. This must be between 0
    and rows()-1 inclusive.)doc";

// Docstring regina::python::doc::LPMatrix::reserve
static constexpr const char reserve[] =
R"doc(Reserves enough space to store the elements of a *maxRows* by
*maxCols* matrix. This is just an upper bound: your matrix may end up
using fewer elements than this, but it cannot use more.

This matrix will still not be initialised until you call either
initClone() or initIdentity(). See the class notes for details.

Precondition:
    This matrix was created using the default (no-argument)
    constructor, and you have not called any other routines on this
    matrix since.

.. warning::
    To elaborate on the precondition above: you can only call
    reserve() once, and if you did not use the default LPMatrix
    constructor then you cannot call it at all. Any additional calls
    to reserve() will result in a memory leak.

Parameter ``maxRows``:
    an upper bound on the number of rows that you will need for this
    matrix. This must be strictly positive.

Parameter ``maxCols``:
    an upper bound on the number of columns that you will need for
    this matrix. This must be strictly positive.)doc";

// Docstring regina::python::doc::LPMatrix::rows
static constexpr const char rows[] =
R"doc(Returns the number of rows in this matrix. This relates to the
currently assigned matrix size, not the total amount of memory that
was originally reserved.

Returns:
    the number of rows.)doc";

// Docstring regina::python::doc::LPMatrix::set
static constexpr const char set[] =
R"doc(Python-only routine that sets the given element of this matrix.

Python:
    In general, to assign values to matrix elements you should use the
    syntax ``matrix.set(row, column, value)``. The entry() routine
    does give read-write access to matrix elements in Python, but it
    does not allow them to be set using the assignment operator. In
    other words, code such as ``matrix.entry(r, c).negate()`` will
    work, but ``matrix.entry(r, c) = value`` will not.

Parameter ``row``:
    the row of the entry to set; this must be between 0 and rows()-1
    inclusive.

Parameter ``col``:
    the column of the entry to set; this must be between 0 and
    columns()-1 inclusive.

Parameter ``value``:
    the new entry to place in the given row and column.)doc";

// Docstring regina::python::doc::LPMatrix::swap
static constexpr const char swap[] =
R"doc(Swaps the contents of this and the given matrix.

It does not matter if the two matrices have different sizes, or if one
or both is unintialised; if so then these properties will be swapped
also.

Parameter ``other``:
    the matrix whose contents should be swapped with this.)doc";

// Docstring regina::python::doc::LPMatrix::swapRows
static constexpr const char swapRows[] =
R"doc(Swaps the two given rows of this matrix. The two arguments *r1* and
*r2* may be equal (in which case the matrix will be left unchanged).

Parameter ``r1``:
    the index of the first row to swap. This must be between 0 and
    rows()-1 inclusive.

Parameter ``r2``:
    the index of the second row to swap. This must be between 0 and
    rows()-1 inclusive.)doc";

}; // struct LPMatrix

struct LPStructureConstraint {

// Docstring regina::python::doc::LPStructureConstraint::__concept
static constexpr const char __concept[] =
R"doc(Represents a set of additional linear constraints that we can add to
the tableaux of angle structure equations.

This is a special form of LPConstraint, designed for constraints that
work with angle structures (as opposed to normal surfaces). See the
LPConstraint concept documentation for further details, including a
full explanation of how such a constraint type is expected to behave.

.. warning::
    The API for this class or function has not yet been finalised.
    This means that the interface may change in new versions of
    Regina, without maintaining backward compatibility. If you use
    this class directly in your own code, please check the detailed
    changelog with each new release to see if you need to make changes
    to your code.

Concepts:
    LPStructureConstraint is a C++ concept. Concepts work with the C++
    compiler at build time: you cannot test in Python which concepts
    are satisfied by which types. Instead, what this Python wrapper
    offers is the concept _documentation_ (which you are reading now).)doc";

}; // struct LPStructureConstraint

struct LPStructureSubspace {

// Docstring regina::python::doc::LPStructureSubspace::__concept
static constexpr const char __concept[] =
R"doc(Represents a set of additional homogeneous linear equality constraints
that we can add to the tableaux of angle structure equations.

This is a special form of LPConstraint, where the linear constraints
work with angle structures (as opposed to normal surfaces), and where
they are all of type LPConstraintType::Zero (i.e., they together carve
out a linear subspace of ``R^n``).

See the LPConstraint concept for further information.

Concepts:
    LPStructureSubspace is a C++ concept. Concepts work with the C++
    compiler at build time: you cannot test in Python which concepts
    are satisfied by which types. Instead, what this Python wrapper
    offers is the concept _documentation_ (which you are reading now).)doc";

}; // struct LPStructureSubspace

struct LPSurfaceConstraint {

// Docstring regina::python::doc::LPSurfaceConstraint::__concept
static constexpr const char __concept[] =
R"doc(Represents a set of additional linear constraints that we can add to
the tableaux of normal surface matching equations.

This is a special form of LPConstraint, designed for constraints that
work with normal or almost normal surfaces (as opposed to angle
strutures). See the LPConstraint concept documentation for further
details, including a full explanation of how such a constraint type is
expected to behave.

.. warning::
    The API for this class or function has not yet been finalised.
    This means that the interface may change in new versions of
    Regina, without maintaining backward compatibility. If you use
    this class directly in your own code, please check the detailed
    changelog with each new release to see if you need to make changes
    to your code.

Concepts:
    LPSurfaceConstraint is a C++ concept. Concepts work with the C++
    compiler at build time: you cannot test in Python which concepts
    are satisfied by which types. Instead, what this Python wrapper
    offers is the concept _documentation_ (which you are reading now).)doc";

}; // struct LPSurfaceConstraint

struct LPSurfaceSubspace {

// Docstring regina::python::doc::LPSurfaceSubspace::__concept
static constexpr const char __concept[] =
R"doc(Represents a set of additional homogeneous linear equality constraints
that we can add to the tableaux of normal surface matching equations.

This is a special form of LPConstraint, where the linear constraints
work with normal or almost normal surfaces (as opposed to angle
structures), and where they are all of type LPConstraintType::Zero
(i.e., they together carve out a linear subspace of ``R^n``).

See the LPConstraint concept for further information.

Concepts:
    LPSurfaceSubspace is a C++ concept. Concepts work with the C++
    compiler at build time: you cannot test in Python which concepts
    are satisfied by which types. Instead, what this Python wrapper
    offers is the concept _documentation_ (which you are reading now).)doc";

}; // struct LPSurfaceSubspace

struct LPSystem {

// Docstring regina::python::doc::LPSystem::__class
static constexpr const char __class[] =
R"doc(Indicates which broad class of vector encodings a particular tableaux
is designed to work with. This type is used by Regina's linear
programming machinery, and in particular by the LPInitialTableaux
class.

By "broad class of vector encodings", we allow only three options:

* _standard_ encodings, which cover all normal surface encodings that
  include triangle coordinates, and where the tableaux holds triangle
  and quadrilateral columns but nothing else;

* _quad_ encodings, which cover all normal surface encodings that do
  not include triangle coordinates, and where the tableaux holds
  quadrilateral columns but nothing else;

* _angle_ encodings, which cover angle structure encodings, and where
  the tableaux holds angle columns as well as a single scaling column.

When working with almost normal coordinate systems, we represent
octagons as pairs of intersecting quadrilaterals; see the LPData class
notes for more information on how this works. This means, for example,
that the coordinate system NormalCoords::AlmostNormal will fall under
the class of standard encodings, and NormalCoords::QuadOct will fall
under the class of quad encodings.

These objects are small enough to pass by value and swap with
std::swap(), with no need for any specialised move operations or swap
functions.)doc";

// Docstring regina::python::doc::LPSystem::__copy
static constexpr const char __copy[] = R"doc(Creates a new copy of the given class of vector encodings.)doc";

// Docstring regina::python::doc::LPSystem::__eq
static constexpr const char __eq[] =
R"doc(Determines whether this and the given object represent the same class
of vector encodings.

Parameter ``other``:
    the object to compare with this.

Returns:
    ``True`` if and only if both objects represent the same class of
    encodings.)doc";

// Docstring regina::python::doc::LPSystem::__init
static constexpr const char __init[] =
R"doc(Identifies which class of vector encodings the given encoding falls
into.

Parameter ``enc``:
    a normal surface vector encoding; this may be any valid
    NormalEncoding object, including the special angle structure
    encoding.)doc";

// Docstring regina::python::doc::LPSystem::angle
static constexpr const char angle[] =
R"doc(Identifies whether this is the class of encodings that represent angle
structures.

Exactly one of normal() and angle() will return ``True``.

Returns:
    ``True`` if this is the class of angle encodings.)doc";

// Docstring regina::python::doc::LPSystem::coords
static constexpr const char coords[] =
R"doc(Returns the number of coordinate columns that a tableaux will use for
this class of vector encodings, with respect to a particular
triangulation.

Parameter ``nTet``:
    the number of tetrahedra in the triangulation.

Returns:
    the corresponding number of coordinate columns in the tableaux.)doc";

// Docstring regina::python::doc::LPSystem::normal
static constexpr const char normal[] =
R"doc(Identifies whether this is one of the two classes of encodings that
represent normal or almost normal surfaces.

This will be ``True`` if and only if either standard() or quad()
returns ``True``.

Exactly one of normal() and angle() will return ``True``.

Returns:
    ``True`` if this is a class of normal or almost normal surface
    encodings.)doc";

// Docstring regina::python::doc::LPSystem::quad
static constexpr const char quad[] =
R"doc(Identifies whether this is the class of quad encodings.

Exactly one of standard(), quad() and angle() will return ``True``.

Returns:
    ``True`` if this is the class of quad encodings.)doc";

// Docstring regina::python::doc::LPSystem::standard
static constexpr const char standard[] =
R"doc(Identifies whether this is the class of standard encodings.

Exactly one of standard(), quad() and angle() will return ``True``.

Returns:
    ``True`` if this is the class of standard encodings.)doc";

}; // struct LPSystem

} // namespace regina::python::doc

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif

