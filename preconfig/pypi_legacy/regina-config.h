/* Define if both int128_t and uint128_t types are available.
   This macro is for internal use only; end users should use the macro
   INT128_AVAILABLE and the type aliases Int128 and UInt128, all of which
   are available through regina-core.h. */
/* #undef INTERNAL_INT128_T_FOUND */

/* Define if both __int128 and __uint128 types are available.
   This macro is for internal use only; end users should use the macro
   INT128_AVAILABLE and the type aliases Int128 and UInt128, all of which
   are available through regina-core.h. */
/* #undef INTERNAL___INT128_FOUND */

/* Define if both __int128_t and __uint128_t types are available.
   This macro is for internal use only; end users should use the macro
   INT128_AVAILABLE and the type aliases Int128 and UInt128, all of which
   are available through regina-core.h. */
/* #undef INTERNAL___INT128_T_FOUND */

/* Define if 64-bit integer literals are available with no suffix */
/* #undef NUMERIC_64_FOUND */

/* Define if 64-bit integer literals are available using the LL suffix */
/* #undef NUMERIC_64_LL_FOUND */

// For the PyPI/SageMath build we attempt to guess these flags at compile-time:
#if ULONG_MAX > 4294967295
#if __GNUC__
#define INTERNAL___INT128_T_FOUND
#else
#define INTERNAL___INT128_FOUND
#endif
#define NUMERIC_64_FOUND
#define NUMERIC_64_LL_FOUND
#endif

/* Define if we are supporting triangulations of dimensions 9-15. */
/* #undef REGINA_HIGHDIM */

/* Define if we are building the Python bindings. */
#define BUILD_PYTHON_BINDINGS

/* Indicates which major version of pybind11 we should build against. */
#define REGINA_PYBIND11_VERSION 2

/* Define if the Graphviz libraries are available. */
/* #undef LIBGVC_FOUND */

/* Define if Graphviz plugins should be loaded dynamically at runtime. */
/* #undef LIBGVC_DYNAMIC_PLUGINS */

/* Define if langinfo.h and nl_langinfo() are available. */
#define LANGINFO_FOUND

/* Define if we implement key-value stores using Tkrzw.
   Exactly one of these REGINA_KVSTORE_* macros should be defined. */
/* #undef REGINA_KVSTORE_TKRZW */

/* Define if we implement key-value stores using Tokyo Cabinet.
   Exactly one of these REGINA_KVSTORE_* macros should be defined. */
#define REGINA_KVSTORE_TOKYOCABINET

/* Define if we implement key-value stores using LMDB.
   Exactly one of these REGINA_KVSTORE_* macros should be defined. */
/* #undef REGINA_KVSTORE_LMDB */

/* Define if we are building a standard freedesktop.org installation in
   a fixed location on the filesystem.
   Exactly one of REGINA_INSTALL_{XDG,HPC,BUNDLE,WINDOWS} should be defined. */
#define REGINA_INSTALL_XDG

/* Define if we are building a local installation in a fixed location suitable
   for an HPC system (typically in a user's home area, and with no GUI).
   Exactly one of REGINA_INSTALL_{XDG,HPC,BUNDLE,WINDOWS} should be defined. */
/* #undef REGINA_INSTALL_HPC */

/* Define if we are building a self-contained macOS app bundle that users can
   drag and drop.
   Exactly one of REGINA_INSTALL_{XDG,HPC,BUNDLE,WINDOWS} should be defined. */
/* #undef REGINA_INSTALL_BUNDLE */

/* Define if we are building a self-contained movable install directory
   for MS Windows.
   Exactly one of REGINA_INSTALL_{XDG,HPC,BUNDLE,WINDOWS} should be defined. */
/* #undef REGINA_INSTALL_WINDOWS */

/* Define if Regina ships its own Python, with the core Python libraries
   in pythonXY.zip. */
/* #undef PYTHON_CORE_IN_ZIP */

/* Define if Regina's Python module is statically linked into the user
   interface. */
/* #undef PYTHON_STATIC_LINK */

/* Define if users should be directed to read documentation online instead of
   opening the locally installed copy. */
/* #undef REGINA_ONLINE_DOCS */

/* Define as const if the declaration of iconv() needs const, or empty if not. */
#define ICONV_CONST 

/* Define to Regina's primary home directory on the system.
   This can always be changed at runtime via the GlobalDirs class. */
#define REGINA_DATADIR "/usr/local/share/regina"

/* Define to the directory on the system in which Regina's Python module is
   installed, or the empty string if the module is installed in a standard
   Python location (i.e., it can be found automatically on Python's sys.path).
   This can always be changed at runtime via the GlobalDirs class. */
#define REGINA_PYLIBDIR ""

/* Define to the filename extension that we use for census databases. */
#define REGINA_DB_EXT "tdb"

/* Define to the full name and version of this package. */
#define PACKAGE_STRING "Regina 8.0"

/* Define to the version of this package. */
#define PACKAGE_VERSION "8.0"

/* Major version number of the package. */
#define PACKAGE_VERSION_MAJOR 8

/* Minor version number of the package. */
#define PACKAGE_VERSION_MINOR 0

/* Optional additional information about this specific build.
   This will always be defined, but it may be the empty string. */
#define BUILD_INFO "Self-contained Python wheel"

/* A nicely formatted combination of PACKAGE_STRING and BUILD_INFO. */
#define PACKAGE_BUILD_STRING "Regina 8.0 (Self-contained Python wheel)"

/* Define to the version of SnapPy that is bundled with Regina. */
#define SNAPPY_VERSION "3.3.2"

