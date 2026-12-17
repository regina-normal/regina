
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

/*! \file pythonmanager.h
 *  \brief Provides management for Python consoles.
 *
 *  This header may be used whether or not Python scripting has been built in.
 */

#ifndef __PYTHONMANAGER_H
#define __PYTHONMANAGER_H

#include "reginaqt.h"
#include <QString>
#include <memory>
#include <set>

class PythonConsole;
class QString;
class QWidget;

namespace regina {
    class Packet;
    class Script;
}

/**
 * Provides simple management for Python consoles.  Consoles launched
 * through a PythonManager are tracked, so that when a PythonManager is
 * destroyed it simultaneously destroys any consoles that it launched
 * that still exist.
 *
 * This class may be used whether or not Python scripting has been built in.
 */
class PythonManager {
    private:
        std::set<PythonConsole*> consoles;
            /**< The set of currently registered consoles. */

    public:
        /**
         * Destroys this Python manager.  Any consoles that were either
         * launched through this Python manager or externally
         * registered with this Python manager will also be destroyed
         * if they still exist.
         */
        virtual ~PythonManager();

        /**
         * Launches a new Python console to interact with the given packet tree
         * and selected packet.  Either of these packets may be null.  The new
         * console is automatically registered with this Python manager.
         *
         * If Python scripting is not built in, a notice is displayed
         * to the user and null is returned.
         */
        PythonConsole* launchPythonConsole(QWidget* parent,
                std::shared_ptr<regina::Packet> tree = nullptr,
                std::shared_ptr<regina::Packet> selectedPacket = nullptr);

        /**
         * Launches a new Python console to run the given script.
         * The new console is automatically registered with this Python
         * manager.
         *
         * If Python scripting is not built in, a notice is displayed
         * to the user and 0 is returned.
         */
        PythonConsole* launchPythonConsole(QWidget* parent,
                regina::Script* script);

        /**
         * Destroys any consoles still in existence that were either
         * launched through this Python manager or externally registered
         * with this Python manager.
         */
        void closeAllConsoles();

        /**
         * Asks this Python manager to claim responsibility for the
         * given console.  When this Python manager is destroyed, if the
         * given console still exists then it is destroyed also.
         */
        void registerConsole(PythonConsole* console);
        /**
         * Asks this Python manager to relinquish responsibility for the
         * given console.
         */
        void deregisterConsole(PythonConsole* console);

        /**
         * Opens a new browser displaying the calculation engine
         * documentation.
         */
        static void openPythonReference(QWidget* topLevelWindow);
        static void openPythonReferenceOnline(QWidget* topLevelWindow);
};

#endif

