# Try to find an appropriate key-value store library.
#
# Sets the following variables:
#    KVStore_FOUND - system has a usable key-value store library
#    KVStore_INCLUDE_DIRS - the include directories for this library
#    KVStore_LIBRARIES - libraries needed to link to use this library
#    KVStore_DISPLAYNAME - the human-readable name of the pre-selected library
#    KVStore_DISPLAYURL - the human-readable URL for the pre-selected library
#
# Also sets exactly one of the following booleans to true, according to
# which library was configured and found:
#    REGINA_KVSTORE_TKRZW
#    REGINA_KVSTORE_TOKYOCABINET
#    REGINA_KVSTORE_LMDB
#
# When adding a new key-value store library to the list of options, ensure
# that the library supports reading from multiple processes (e.g., not LevelDB).
#
# Copyright (c) 2021-2026, Ben Burton <bab@debian.org>
#
# Redistribution and use is allowed according to the terms of the BSD license.
# For details see the accompanying COPYING-CMAKE-SCRIPTS file.


SET(KVStore_OPTIONS "any tkrzw tokyocabinet lmdb")

IF (NOT REGINA_KVSTORE)
  SET (REGINA_KVSTORE any CACHE STRING
    "Choose which key-value store Regina will use for its census databases.  Options are: ${KVStore_OPTIONS}."
    FORCE)
ENDIF (NOT REGINA_KVSTORE)

IF (${REGINA_KVSTORE} STREQUAL qdbm OR REGINA_KVSTORE_QDBM OR QDBM)
  MESSAGE(FATAL_ERROR
    "The QDBM key-value store is no longer supported. Please set REGINA_KVSTORE to a different value instead.")
ENDIF ()

SET(KVStore_DISPLAYNAME "Tkrzw / Tokyo Cabinet / LMDB")
SET(KVStore_DISPLAYURL "https://dbmx.net/tkrzw/")

SET(REGINA_KVSTORE_OPTION_FOUND FALSE)

IF (${REGINA_KVSTORE} STREQUAL tkrzw OR REGINA_KVSTORE_TKRZW OR
    (${REGINA_KVSTORE} STREQUAL any AND NOT KVStore_FOUND))
  SET(REGINA_KVSTORE_OPTION_FOUND TRUE)
  PKG_CHECK_MODULES(KVStore tkrzw)
  IF (NOT KVStore_FOUND)
    # Either pkg-config is missing or it could not find the library.
    find_path(KVStore_INCLUDE_DIRS NAMES tkrzw_dbm.h)
    find_library(KVStore_LIBRARIES NAMES tkrzw libtkrzw)
    IF (KVStore_INCLUDE_DIRS AND KVStore_LIBRARIES)
      SET(KVStore_FOUND TRUE CACHE INTERNAL "")
    ENDIF (KVStore_INCLUDE_DIRS AND KVStore_LIBRARIES)
  ENDIF (NOT KVStore_FOUND)

  IF (${REGINA_KVSTORE} STREQUAL tkrzw OR KVStore_FOUND)
    SET(REGINA_KVSTORE_TKRZW TRUE CACHE INTERNAL "")
    SET(KVStore_DISPLAYNAME "Tkrzw")
    SET(KVStore_DISPLAYURL "https://dbmx.net/tkrzw/")
    SET(DB_EXT "tkdb")
  ENDIF (${REGINA_KVSTORE} STREQUAL tkrzw OR KVStore_FOUND)
ENDIF()

IF (${REGINA_KVSTORE} STREQUAL tokyocabinet OR REGINA_KVSTORE_TOKYOCABINET OR
    (${REGINA_KVSTORE} STREQUAL any AND NOT KVStore_FOUND))
  SET(REGINA_KVSTORE_OPTION_FOUND TRUE)
  PKG_CHECK_MODULES(KVStore tokyocabinet)
  IF (NOT KVStore_FOUND)
    # Either pkg-config is missing or it could not find the library.
    find_path(KVStore_INCLUDE_DIRS NAMES tcbdb.h)
    find_library(KVStore_LIBRARIES NAMES tokyocabinet libtokyocabinet)
    IF (KVStore_INCLUDE_DIRS AND KVStore_LIBRARIES)
      SET(KVStore_FOUND TRUE CACHE INTERNAL "")
    ENDIF (KVStore_INCLUDE_DIRS AND KVStore_LIBRARIES)
  ENDIF (NOT KVStore_FOUND)

  IF (${REGINA_KVSTORE} STREQUAL tokyocabinet OR KVStore_FOUND)
    SET(REGINA_KVSTORE_TOKYOCABINET TRUE CACHE INTERNAL "")
    SET(KVStore_DISPLAYNAME "Tokyo Cabinet")
    SET(KVStore_DISPLAYURL "http://fallabs.com/tokyocabinet/")
    SET(DB_EXT "tdb")
  ENDIF (${REGINA_KVSTORE} STREQUAL tokyocabinet OR KVStore_FOUND)
ENDIF()

IF (${REGINA_KVSTORE} STREQUAL lmdb OR REGINA_KVSTORE_LMDB OR
    (${REGINA_KVSTORE} STREQUAL any AND NOT KVStore_FOUND))
  SET(REGINA_KVSTORE_OPTION_FOUND TRUE)
  PKG_CHECK_MODULES(KVStore lmdb)
  IF (NOT KVStore_FOUND)
    # Either pkg-config is missing or it could not find the library.
    find_path(KVStore_INCLUDE_DIRS NAMES lmdb.h)
    find_library(KVStore_LIBRARIES NAMES lmdb liblmdb)
    IF (KVStore_INCLUDE_DIRS AND KVStore_LIBRARIES)
      SET(KVStore_FOUND TRUE CACHE INTERNAL "")
    ENDIF (KVStore_INCLUDE_DIRS AND KVStore_LIBRARIES)
  ENDIF (NOT KVStore_FOUND)

  IF (${REGINA_KVSTORE} STREQUAL lmdb OR KVStore_FOUND)
    SET(REGINA_KVSTORE_LMDB TRUE CACHE INTERNAL "")
    SET(KVStore_DISPLAYNAME "LMDB")
    SET(KVStore_DISPLAYURL "https://symas.com/mdb/")
    SET(DB_EXT "lmdb")
  ENDIF (${REGINA_KVSTORE} STREQUAL lmdb OR KVStore_FOUND)
ENDIF()

IF ((NOT REGINA_KVSTORE_OPTION_FOUND) AND (NOT KVStore_FOUND))
  MESSAGE(FATAL_ERROR "REGINA_KVSTORE must be one of: ${KVStore_OPTIONS}")
ENDIF ((NOT REGINA_KVSTORE_OPTION_FOUND) AND (NOT KVStore_FOUND))

mark_as_advanced(KVStore_INCLUDE_DIRS KVStore_LIBRARIES)

