
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Create a census database from a list of key-value pairs               *
 *                                                                        *
 *  Copyright (c) 2014-2026, Ben Burton                                   *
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

#include "regina-config.h" // For key-value store macros

#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include "utilities/bxzstr/bxzstr.hpp" // Does not include regina-config.h

#if defined(REGINA_KVSTORE_TKRZW)
  #include <tkrzw_dbm_hash.h>
  #define DB_CLOSE(x) { x.Close(); }
#elif defined(REGINA_KVSTORE_TOKYOCABINET)
  #include <cstdint>
  #include <tcbdb.h>
  #include <tcutil.h>
  #define DB_CLOSE(x) { tcbdbclose(x); tcbdbdel(x); }
#elif defined(REGINA_KVSTORE_LMDB)
  #include <cstring>
  #include <unistd.h>
  #include <lmdb.h>
  #define DB_CLOSE(x) { ::mdb_txn_abort(txn); ::mdb_env_close(x); }
#else
  #error "No key-value store library was detected!"
#endif

void usage(const char* progName, const std::string& error = std::string()) {
    if (! error.empty())
        std::cerr << error << "\n\n";

    std::cerr << "Usage:\n";
    std::cerr << "    " << progName << " <input-file> <output-file>\n";
    std::cerr << std::endl;
    std::cerr << "Key-value data will be read from the input file:\n";
    std::cerr << "<isosig> <name>\n";
    std::cerr << "<isosig> <name>\n";
    std::cerr << "...\n";
    exit(1);
}

int main(int argc, char* argv[]) {
    // Parse the command line.
    if (argc != 3)
        usage(argv[0]);
    std::string outputFile = argv[2];

    // Open the input file.
    std::cout << "Processing: " << argv[1] << std::endl;
    std::ifstream file(argv[1], std::ios_base::in | std::ios_base::binary);
    if (! file) {
        std::cerr << "ERROR: Could not open input file: " << argv[1]
            << std::endl;
        std::exit(1);
    }

    // Initialise the database.
#if defined(REGINA_KVSTORE_TKRZW)
    tkrzw::HashDBM db;
    auto status = db.Open(outputFile, true /* writable */,
        tkrzw::File::OPEN_TRUNCATE | tkrzw::File::OPEN_NO_LOCK);
    if (status != tkrzw::Status::SUCCESS) {
        std::cerr << "ERROR: Could not open Tkrzw database: "
            << outputFile << std::endl;
        if (status.HasMessage())
            std::cerr << "Detail: " << status.GetMessage() << std::endl;
        std::exit(1);
    }
#elif defined(REGINA_KVSTORE_TOKYOCABINET)
    TCBDB* db = tcbdbnew();
    if (! tcbdbopen(db, outputFile.c_str(),
            BDBOWRITER | BDBOCREAT | BDBOTRUNC | BDBONOLCK)) {
        std::cerr << "ERROR: Could not open Tokyo Cabinet database: "
            << outputFile << std::endl;
        std::cerr << "Detail: " << tcbdberrmsg(tcbdbecode(db)) << std::endl;
        std::exit(1);
    }
#elif defined(REGINA_KVSTORE_LMDB)
    // LMDB does not offer an "open-and-truncate" option, and if we use
    // mdb_dbi_drop() and re-add the records to a database that was already
    // filled then its size can almost double.  So instead we just remove the
    // old database via the filesystem, before using LMDB at all.
    if (unlink(outputFile.c_str()) && errno != ENOENT) {
        std::cerr << "ERROR: Could not remove old LMDB database: "
            << outputFile << std::endl;
        std::cerr << "Detail: " << strerror(errno) << std::endl;
        std::exit(1);
    }

    MDB_env* db = nullptr;
    if (int rv = ::mdb_env_create(&db)) {
        std::cerr << "ERROR: Could not create LMDB environment." << std::endl;
        std::cerr << "LMDB error code: " << rv << std::endl;
        std::exit(1);
    }
    // LMDB requires us to hard-code a maximum map size.
    // Here we set this to 200MB.
    // At the time of writing (18 November 2026) this is enough: the largest
    // database is classical.lmdb, which is around 78MB in its final sorted
    // and compressed LMDB form.
    if (int rv = ::mdb_env_set_mapsize(db, 1024UL * 1024UL * 200)) {
        std::cerr << "ERROR: Could not set LMDB map size." << std::endl;
        std::cerr << "LMDB error code: " << rv << std::endl;
        ::mdb_env_close(db);
        std::exit(1);
    }
    if (int rv = ::mdb_env_open(db, outputFile.c_str(),
            MDB_NOSUBDIR | MDB_NOLOCK, 0664)) {
        std::cerr << "ERROR: Could not open LMDB environment: "
            << outputFile << std::endl;
        std::cerr << "LMDB error code: " << rv << std::endl;
        ::mdb_env_close(db);
        std::exit(1);
    }
    MDB_txn* txn = nullptr;
    if (int rv = ::mdb_txn_begin(db, nullptr, 0, &txn)) {
        std::cerr << "ERROR: Could not create LMDB transaction: "
            << outputFile << std::endl;
        std::cerr << "LMDB error code: " << rv << std::endl;
        ::mdb_env_close(db);
        std::exit(1);
    }
    MDB_dbi dbi = 0;
    if (int rv = ::mdb_dbi_open(txn, nullptr, MDB_DUPSORT, &dbi)) {
        std::cerr << "ERROR: Could not open LMDB database: "
            << outputFile << std::endl;
        std::cerr << "LMDB error code: " << rv << std::endl;
        ::mdb_txn_abort(txn);
        ::mdb_env_close(db);
        std::exit(1);
    }
#endif

    size_t tot = 0;

    // The following try-catch block is to catch input decompression errors.
    try {
        // Prepare to decompress the input file.
        // Note that bxzstr can handle both compressed and uncompressed inputs.
        bxz::istream in(file);

        // Fill the database with the user-supplied key-value pairs.
        std::string sig, name;
        while (true) {
            in >> sig;
            if (in.eof())
                break;

            std::getline(in, name);
            if (in.eof()) {
                std::cerr << "ERROR: Signature " << sig
                    << " is missing a corresponding name.\n\n";
                DB_CLOSE(db);
                usage(argv[0]);
            }

            // We skip initial whitespace in each manifold name (which will
            // always be present for the first name, since the initial
            // `in >> sig` does not eat the separating whitespace).
            // Note: we do _not_ skip final whitespace in the list of names,
            // but instead we verify that there is none (remember, the Regina
            // developers and not the users produce these databases).

#if defined(REGINA_KVSTORE_TKRZW)
            // This database backend insists on unique keys.
            // We therefore keep all manifold names together in a single
            // tab-separated string.
            auto pos = name.begin();
            while (pos != name.end() && std::isspace(*pos))
                ++pos;
            if (pos == name.end()) {
                std::cerr << "ERROR: Signature " << sig
                    << " has an empty name.\n\n";
                db.Close();
                usage(argv[0]);
            }

            // At this point, we know that names has positive string
            // length since *pos is currently dereferenceable and non-space.
            auto end = name.end();
            if (std::isspace(*(end - 1))) {
                std::cerr << "ERROR: Signature " << sig
                    << " has a name with trailing whitespace.\n\n";
                db.Close();
                usage(argv[0]);
            }

            status = db.Set(sig, { pos, end }, false /* overwrite */);
            if (status == tkrzw::Status::DUPLICATION_ERROR) {
                std::cerr << "ERROR: Attempting to store duplicate "
                    "signature " << sig << " in the database." << std::endl;
                db.Close();
                std::exit(1);
            } else if (status != tkrzw::Status::SUCCESS) {
                std::cerr << "ERROR: Could not store the record for "
                    << sig << " in the database." << std::endl;
                if (status.HasMessage())
                    std::cerr << "Detail: " << status.GetMessage()
                        << std::endl;
                db.Close();
                std::exit(1);
            }

            ++tot;
#else
            // All remaining database backends support duplicate keys.
            // We therefore write each manifold name as a separate record.
            const char* pos = name.c_str();
            while (true) {
                while (*pos && std::isspace(*pos))
                    ++pos;
                if (! *pos) {
                    std::cerr << "ERROR: Signature " << sig
                        << " has an empty name.\n\n";
                    DB_CLOSE(db);
                    usage(argv[0]);
                }

                // Locate the end of the name.
                // At this point, we know the name has positive string length
                // since *pos is currently non-space and non-null.
                const char* end = pos + 1;
                while (*end && *end != '\t')
                    ++end;
                if (std::isspace(*(end - 1))) {
                    std::cerr << "ERROR: Signature " << sig
                        << " has a name with trailing whitespace.\n\n";
                    DB_CLOSE(db);
                    usage(argv[0]);
                }

                // The name spans precisely the range [pos, end).
                // Write it to the database.
#if defined(REGINA_KVSTORE_TOKYOCABINET)
                if (! tcbdbputdup(db, sig.c_str(), sig.size(),
                        pos, end - pos)) {
                    std::cerr << "ERROR: Could not store the record for "
                        << sig << " in the database." << std::endl;
                    std::cerr << "Detail: " << tcbdberrmsg(tcbdbecode(db))
                        << std::endl;
                    tcbdbclose(db);
                    tcbdbdel(db);
                    std::exit(1);
                }
#elif defined(REGINA_KVSTORE_LMDB)
                MDB_val key { sig.size(), sig.data() };
                MDB_val value { static_cast<size_t>(end - pos),
                    const_cast<char*>(pos) };
                if (int rv = ::mdb_put(txn, dbi, &key, &value, 0)) {
                    std::cerr << "ERROR: Could not store the record for "
                        << sig << " in the database." << std::endl;
                    std::cerr << "LMDB error code: " << rv << std::endl;
                    ::mdb_txn_abort(txn);
                    ::mdb_env_close(db);
                    std::exit(1);
                }
#endif
                ++tot;

                if (*end == '\t')
                    pos = end + 1; // move to the next name for the same sig
                else
                    break; // end of names for this sig
            }
#endif // databases that can handle duplicate keys
        }
    } catch (const std::exception& e) {
        std::cerr << "ERROR: Could not read input: " << e.what() << std::endl;
        DB_CLOSE(db);
        std::exit(1);
    }

    // Close and tidy up.
#if defined(REGINA_KVSTORE_TKRZW)
    status = db.Close();
    if (status != tkrzw::Status::SUCCESS) {
        std::cerr << "ERROR: Could not close Tkrzw database: "
            << outputFile << std::endl;
        if (status.HasMessage())
            std::cerr << "Detail: " << status.GetMessage() << std::endl;
        std::exit(1);
    }
#elif defined(REGINA_KVSTORE_TOKYOCABINET)
    // The following call to tcbdboptimise() does not change any options
    // other than the bitwise compression option given in the final argument.
    if (! tcbdboptimize(db, 0, 0, 0, -1, -1, BDBTBZIP)) {
        std::cerr << "ERROR: Could not optimise Tokyo Cabinet database: "
            << outputFile << std::endl;
        std::cerr << "Detail: " << tcbdberrmsg(tcbdbecode(db)) << std::endl;
        tcbdbclose(db);
        tcbdbdel(db);
        std::exit(1);
    }

    if (! tcbdbclose(db)) {
        std::cerr << "ERROR: Could not close Tokyo Cabinet database: "
            << outputFile << std::endl;
        std::cerr << "Detail: " << tcbdberrmsg(tcbdbecode(db)) << std::endl;
        tcbdbdel(db);
        std::exit(1);
    }
    tcbdbdel(db);
#elif defined(REGINA_KVSTORE_LMDB)
    if (int rv = ::mdb_txn_commit(txn)) {
        std::cerr << "ERROR: Could not commit LMDB transaction: "
            << outputFile << std::endl;
        std::cerr << "LMDB error code: " << rv << std::endl;
        ::mdb_env_close(db);
        std::exit(1);
    }
    ::mdb_env_close(db);
#endif

    // Note: the number of records displayed here will change according to
    // whether we use a database backend that insists on unique keys or that
    // can handle duplicate keys.
    std::cout << "Success: " << tot << " records." << std::endl;
    return 0;
}
