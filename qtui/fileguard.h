
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Qt User Interface                                                     *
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

/*! \file fileguard.h
 *  \brief Supports read/write operations on user-selected files.
 */

#ifndef __FILEGUARD_H
#define __FILEGUARD_H

// UI includes:
#include "reginaqt.h"
#include <QFile>

/**
 * Maintains any security/permission requirements while read from or writing
 * to a user-selected file.
 *
 * At present, the main purpose of this class is to activate security scoping
 * in the sandboxed macOS build.
 *
 * User-selected files should be always chosen through a QFileDialog.
 * You should then create a FileGuard with the chosen filename, and that
 * FileGuard should remain in scope for the duration of the read/write
 * operation.
 *
 * Regarding the sandboxed macOS implementation:
 *
 * - For a sandboxed macOS app, security scoping is managed differently
 *   in Qt ≥ 6.11: there is now an app-level cache of security-scoped URLs
 *   whose scopes are activated automatically as needed.
 *
 * - In order to use this cache and activate the security scoping throughout
 *   the life of this FileGuard, we need two things:
 *
 *   + We need to be doing something with a QFile with the same filename;
 *     calling exists() (which we do in the constructor) is harmless and
 *     seems to be enough.  I believe this is what creates the necessary
 *     internal security-scoped file engine.
 *
 *   + We also need to keep the encoded QByteArray (which holds the filename)
 *     alive throughout the read/write operation.  If we just cast it to a
 *     (const char*) and dispose of it, the security scoping does not remain
 *     active.  I presume this Qt object is what the cache ties the lifetime
 *     of the security scoping to.
 *
 * It would be nice to understand this mechanism more clearly.  Unfortunately
 * the Qt docs say very little about it at all; what is written above has been
 * gleamed from experimentation plus reading the Qt source code.
 */
class FileGuard {
    private:
        QString filename_;
        QByteArray encodedName_;
#ifdef Q_OS_MACOS
        QFile file_;
#endif

    public:
#ifdef Q_OS_MACOS
        FileGuard(const QString& filename) :
                filename_(filename),
                encodedName_(QFile::encodeName(filename)),
                file_(filename_) {
            file_.exists();
        }
#else
        FileGuard(const QString& filename) :
                filename_(filename),
                encodedName_(QFile::encodeName(filename)) {
        }
#endif

        bool isEmpty() const {
            return filename_.isEmpty();
        }

        const QString& filename() const {
            return filename_;
        }

        const char* encodedName() const {
            return static_cast<const char*>(encodedName_);
        }

        QString htmlName() const {
            return filename_.toHtmlEscaped();
        }
};

#endif

