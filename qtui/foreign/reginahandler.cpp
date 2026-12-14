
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

#include "packet/packet.h"
#include "utilities/exception.h"
#include "fileguard.h"
#include "reginahandler.h"
#include "reginamain.h"
#include "reginasupport.h"
#include "../packetfilter.h"

#include <QFile>
#include <QTextDocument>

std::shared_ptr<regina::Packet> ReginaHandler::importData(
        const QString& filename, ReginaMain* parentWidget) const {
    FileGuard guard(filename);
    try {
        auto ans = regina::open(guard.encodedName());
        if (ans->label().empty())
            ans->setLabel("Imported data");
        return ans;
    } catch (const regina::FileError&) {
        ReginaSupport::sorry(parentWidget,
            QObject::tr("I could not read the selected file."),
            QObject::tr("<qt>Please check that you have permissions to read "
                "the file <tt>%1</tt>.</qt>").
                arg(guard.htmlName()));
        return {};
    } catch (const regina::InvalidInput&) {
        ReginaSupport::sorry(parentWidget,
            QObject::tr("I could not open the selected file."),
            QObject::tr("<qt>The file <tt>%1</tt> does not appear to be a "
                "Regina data file.</qt>").
                arg(guard.htmlName()));
        return {};
    }
}

PacketFilter* ReginaHandler::canExport() const {
    return new AllPacketsFilter();
}

bool ReginaHandler::exportData(const regina::Packet& data,
        const QString& filename, QWidget* parentWidget) const {
    FileGuard guard(filename);
    try {
        data.save(guard.encodedName(), compressed_, format_);
        return true;
    } catch (const regina::FileError&) {
        ReginaSupport::warn(parentWidget,
            QObject::tr("The export failed."), 
            QObject::tr("<qt>An unknown error occurred, probably related "
            "to file I/O.  Please check that you have permissions to write "
            "to the file <tt>%1</tt>.</qt>").arg(guard.htmlName()));
        return false;
    }
}

