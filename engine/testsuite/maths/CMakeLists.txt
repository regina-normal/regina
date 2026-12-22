# Files to compile
SET ( FILES
  arrow.cpp
  binom.cpp
  cyclotomic.cpp
  integer.cpp
  interval.cpp
  laurent1.cpp
  laurent2.cpp
  laurent3.cpp
  matrix.cpp
  numbertheory.cpp
  perm.cpp
  permconv.cpp
  polynomial.cpp
  primes.cpp
  rational.cpp
  sparsematrix.cpp
  )

# Prepend folder name
FOREACH ( SOURCE_FILE ${FILES} )
  SET ( SOURCES ${SOURCES} maths/${SOURCE_FILE})
ENDFOREACH(SOURCE_FILE)
SET(SOURCES ${SOURCES} PARENT_SCOPE)

