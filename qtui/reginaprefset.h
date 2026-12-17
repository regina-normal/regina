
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

/*! \file reginaprefset.h
 *  \brief Provides a single data structure for all Regina preferences.
 */

#ifndef __REGINAPREFSET_H
#define __REGINAPREFSET_H

#include "hypersurface/hypercoords.h"
#include "hypersurface/hyperflags.h"
#include "surface/normalcoords.h"
#include "surface/normalflags.h"

#include "reginaqt.h"
#include <QFont>
#include <QList>
#include <QMutex>
#include <QObject>
#include <QString>
#include <QSize>
#include <QUrl>

class QSettings;
class QWidget;

#include <QStringConverter> // for QStringConverter::Encoding

/**
 * A structure holding all Regina preferences.
 *
 * There is only one global object of type ReginaPrefSet; this ensures
 * that preferences are consistent across different main windows.
 *
 * You can access this global object by calling ReginaPrefSet.global().
 *
 * Normally you should only read the data members in this class.  If you
 * change them and you need other interface elements to notice your
 * changes (for instance, if some elements may need to redraw or refresh
 * themselves), then you should call propagate() to ensure that these
 * elements notice your changes.
 */
class ReginaPrefSet : public QObject {
    Q_OBJECT

    private:
        static ReginaPrefSet instance_;

        QList<QUrl> fileRecent_;
            /**< The actions that correspond to recently-opened files. */
        int fileRecentMax { 10 };
            /**< The maximum number of recent files to remember.
                 For now this is treated as read-only at runtime, though its
                 initial value is read from the configuration file. */

    public:
        // The type used to represent text encodings:
        using Codec = QStringConverter::Encoding;

        // Some defaults that other classes may need to access:
        #ifdef Q_OS_WIN
        static constexpr const char* defaultGAPExec = "gap.exe";
            /**< The default setting for \a triGAPExec. */
        #else
        static constexpr const char* defaultGAPExec = "gap";
            /**< The default setting for \a triGAPExec. */
        #endif

        // The preferences themselves:

        enum class CompatMatrix { Local, Global };
            /**< Possible compatibility matrices that can be displayed for a
                 normal surface list. */
        enum class CrossingStyle { Pictorial, Text };
            /**< Possible styles for displaying crossings for links. */
        enum class GroupSimplification { Regina, GAP };
            /**< Available methods for simplifying group presentations. */
        enum class HomflyStyle { AZ, LM };
            /**< Possible flavours of the HOMFLY-PT polynomial to display. */
        enum class TriSigVariant { Gen1, Gen2, Gen2Oriented };
            /**< Variants of isomorphism signature that can be displayed
                 for triangulations. */
        enum class LinkCode { Gauss, DowkerThistlethwaite, KnotSig, Jenkins,
            PlanarDiagram };
            /**< Possible export codes that can be displayed for links. */
        enum class ThreadCount { Single, Polite, All };
            /**< Options for how aggressively we use multithreading in long
                 computation. */
        enum class TriGraph { DualGraph, TreeDecomposition,
                NiceTreeDecomposition };
            /**< Possible types of graph that can be displayed in a
                 (2,3,4)-manifold graph viewer. */

        bool anglesCreationTaut { false };
            /**< When enumerating angle structures, should the taut
                 structures option be enabled by default? */
        bool displaySimpleToolbars { false };
            /**< Should we use simple toolbars with few actions and text labels
                 (as opposed to rich toolbars with many actions and icons
                 only)? */
        bool displayTagsInTree { false };
            /**< Should we display packet tags in the visual tree? */
        bool displayUnicode { true };
            /**< Should we use unicode liberally throughout the GUI? */
        QByteArray fileImportExportCodec { "UTF-8" };
            /**< The codec to use for imports and exports. */
        GroupSimplification groupSimplification { GroupSimplification::Regina };
            /**< The preferred method for simplifying group presentations. */
        bool helpIntroOnStartup { true };
            /**< Should we display introductory help on startup? */
        regina::HyperCoords hypersurfacesCreationCoords
                { regina::HyperCoords::Standard };
            /**< The default coordinate system for normal hypersurface
                 creation in a 4-manifold triangulation. */
        regina::Flags<regina::HyperList> hypersurfacesCreationList
                { regina::HyperList::Default };
            /**< The default options for which normal hypersurfaces to
                 enumerate in a 4-manifold triangulation. */
        LinkCode linkCodeType { LinkCode::Gauss };
            /**< The export code to display for knots and links. */
        int linkCreationType { 0 };
            /**< The initial option to select in the list of link types
                 when creating a new link.  This is given as an
                 index into the list of options. */
        CrossingStyle linkCrossingsStyle { CrossingStyle::Pictorial };
            /**< The style for displaying crossings for knots and links. */
        HomflyStyle linkHomflyType { HomflyStyle::AZ };
            /**< The flavour of HOMFLY-PT polynomial to display for
                 knots and links. */
        TriGraph linkInitialGraphType { TriGraph::TreeDecomposition };
            /**< Indicates which graph to initially display in a
                 link viewer.  Must not be DualGraph. */
        int linkParityBase { 2 };
            /**< The last-used modular base for parity projection. */
        bool pythonAutoIndent { true };
            /**< Should auto-indent be enabled in Python consoles? */
        unsigned pythonSpacesPerTab { 4 };
            /**< The number of spaces to insert when <TAB> is pressed in a
                 Python console. */
        bool pythonWordWrap { false };
            /**< Should Python consoles be word wrapped? */
        int snapPeaCreationType { 0 };
            /**< The initial option to select in the list of creation options
                 when creating a new SnapPea triangulation.  This is given as
                 an index into the list. */
        unsigned surfacesCompatThreshold { 100 };
            /**< The maximum number of normal surfaces in a list for which the
                 compatibility matrices will be automatically calculated. */
        regina::NormalCoords surfacesCreationCoords
                { regina::NormalCoords::Standard };
            /**< The default coordinate system for normal surface creation
                 in a 3-manifold triangulation. */
        regina::Flags<regina::NormalList> surfacesCreationList
                { regina::NormalList::Default };
            /**< The default options for which normal surfaces to enumerate
                 in a 3-manifold triangulation. */
        CompatMatrix surfacesInitialCompat { CompatMatrix::Local };
            /**< The matrix first shown when the compatibility tab is opened
                 for a normal surface list in a 3-manifold triangulation. */
        bool surfacesSupportOriented { false };
            /**< Should we offer support for transversely oriented normal
                 surfaces in 3-manifold triangulations?  This is still
                 highly experimental. */
        int tabDim2Tri { 0 };
            /**< The index of the initial tab to open in a 2-manifold
                 triangulation viewer. */
        int tabDim2TriSkeleton { 0 };
            /**< The index of the initial sub-tab to open in a 2-manifold
                 triangulation skeleton viewer. */
        int tabDim3Tri { 0 };
            /**< The index of the initial tab to open in a 3-manifold
                 triangulation viewer. */
        int tabDim3TriAlgebra { 0 };
            /**< The index of the initial sub-tab to open in a 3-manifold
                 triangulation algebra viewer. */
        int tabDim3TriSkeleton { 0 };
            /**< The index of the initial sub-tab to open in a 3-manifold
                 triangulation skeleton viewer. */
        int tabDim4Tri { 0 };
            /**< The index of the initial tab to open in a 4-manifold
                 triangulation viewer. */
        int tabDim4TriAlgebra { 0 };
            /**< The index of the initial sub-tab to open in a 4-manifold
                 triangulation algebra viewer. */
        int tabDim4TriSkeleton { 0 };
            /**< The index of the initial sub-tab to open in a 4-manifold
                 triangulation skeleton viewer. */
        int tabHypersurfaceList { 0 };
            /**< The index of the initial sub-tab to open in a normal
                 hypersurface list viewer. */
        int tabLink { 0 };
            /**< The index of the initial sub-tab to open in a knot/link
                 viewer. */
        int tabLinkAlgebra { 0 };
            /**< The index of the initial sub-tab to open in a knot/link
                 algebra viewer. */
        int tabSnapPeaTri { 0 };
            /**< The index of the initial tab to open in a SnapPea
                 triangulation viewer. */
        int tabSnapPeaTriAlgebra { 0 };
            /**< The index of the initial sub-tab to open in a SnapPea
                 triangulation algebra viewer. */
        int tabSurfaceList { 0 };
            /**< The index of the initial sub-tab to open in a normal
                 surface list viewer. */
        ThreadCount threadCount { ThreadCount::Polite };
            /**< Indicates how aggressively we should use multithreading in
                 long computations. */
        unsigned treeJumpSize { 10 };
            /**< The number of steps corresponding to a jump up or down in
                 the packet tree. */
        int triDim2CreationType { 0 };
            /**< The initial option to select in the list of triangulation
                 types when creating a new 2-dimensional triangulation.
                 This is given as an index into the list of options. */
        int triDim3CreationType { 0 };
            /**< The initial option to select in the list of triangulation
                 types when creating a new 3-dimensional triangulation.
                 This is given as an index into the list of options. */
        int triDim4CreationType { 0 };
            /**< The initial option to select in the list of triangulation
                 types when creating a new 4-dimensional triangulation.
                 This is given as an index into the list of options. */
        QString triGAPExec { defaultGAPExec };
            /**< The executable for starting GAP.  This need not include a
                 directory (in which case the search path will be used). */
        bool triGraphvizLabels { true };
            /**< Indicates whether tetrahedron/pentachoron numbers should
                 be used to label vertices in face/facet pairing graphs
                 for 3/4-manifold triangulations. */
        TriGraph triInitialGraphType { TriGraph::DualGraph };
            /**< Indicates which graph to initially display in a
                 (2,3,4)-manifold graph viewer. */
        TriSigVariant triSigVariant { TriSigVariant::Gen2 };
            /**< The variant of isomorphism signature to first display to
                 the user when opening a new triangulation viewer. */
        unsigned triSurfacePropsThreshold { 6 };
            /**< The maximum number of tetrahedra for which surface-related
                 properties of 3-manifold triangulations will be automatically
                 calculated. */

        bool warnOnNonEmbedded { true };
            /**< Whether to warn when attempting to enumerate normal surfaces
                 that are not embedded */

        QSize windowMainSize;
            /**< The initial size of a new main topology data window.
                 Note: as of Regina 5.96 (the first prerelease for Regina 6.0),
                 the key for this option in the configuration file has changed
                 from \c MainSizeV3 to \c MainSizeV4 (since another packet type
                 was added, and so the window needs to be a little wider). */
        QSize windowPythonSize;
            /**< The initial size of a new Python console. */

    public:
        /**
         * Access the global ReginaPrefSet instance.
         */
        static ReginaPrefSet& global();

        /**
         * Read the current preference list from the platform-specific
         * settings file.
         */
        static void read();

        /**
         * Save the current preference list to the platform-specific
         * settings file.
         */
        static void save();

        /**
         * Push a new URL to the front of the recent files list,
         * updating and reorganising the list as required.
         */
        static void addRecentFile(const QUrl& url);

        /**
         * Returns a read-only reference to the current list of recent URLs.
         */
        static const QList<QUrl>& recentFiles();

        /**
         * Returns a sensible fixed-width font.  The font size is not
         * specified.
         */
        static QFont fixedWidthFont();

        /**
         * Returns the preferred codec for imports and exports.
         * If the preferred codec could not be found, the UTF-8 codec
         * will be returned instead.
         *
         * This routine will never return null.
         */
        static Codec importExportCodec();

        /**
         * Returns a sensible number of threads to use for a long computation,
         * according to the user's thread count setting.
         */
        static int threads();

        /**
         * Returns the Qt tool button style corresponding to the "simple
         * toolbars" setting.
         */
        static Qt::ToolButtonStyle toolButtonStyle();

        /**
         * Opens the given section of an arbitrary handbook in an appropriate
         * manner.  If the handbook is in fact the users' handbook then
         * the argument \a handbook should be 0 (which enables specialised
         * code for the users' handbook only).
         */
        static void openHandbook(const char* section, const char* handbook,
            QWidget* parentWidget);
        static void openHandbookOnline(const char* section,
            const char* handbook, QWidget* parentWidget);

        /**
         * Inform everyone who needs to know that this preference set
         * might have changed.
         *
         * This simply causes the global ReginaPrefSet to emit the
         * signal preferencesChanged().
         */
        static void propagate();

        /**
         * Empty the recent files list.
         */
        void clearRecentFiles();

    signals:
        /**
         * Emitted from the global ReginaPrefSet instance when the
         * global preferences have changed.  If the recent files list
         * changes, this signal will _not_ be emitted; however, one or
         * more of the recent files signals will be emitted instead.
         */
        void preferencesChanged();

        /**
         * Emitted from the global ReginaPrefSet instance when a new URL
         * is prepended to the beginning of the recent files list.
         */
        void recentFileAdded(const QUrl& url);

        /**
         * Emitted from the global ReginaPrefSet instance when an existing URL
         * is moved to the front of the recent files list.
         */
        void recentFilePromoted(const QUrl& url);

        /**
         * Emitted from the global ReginaPrefSet instance when the last URL
         * is removed from the recent files list.
         */
        void recentFileRemovedLast();

        /**
         * Emitted from the global ReginaPrefSet instance when the
         * recent files list is emptied completely.
         */
        void recentFilesCleared();

        /**
         * Emitted from the global ReginaPrefSet instance when the
         * recent files list is refilled from scratch, possibly bearing
         * no resemblance to its original contents.
         */
        void recentFilesFilled();

    private:
        // Constructor that provides a reasonable set of defaults.
        ReginaPrefSet() = default;

        // Non-static internal read/write routines:
        void readInternal();
        void saveInternal() const;
};

inline ReginaPrefSet& ReginaPrefSet::global() {
    return instance_;
}

inline void ReginaPrefSet::read() {
    instance_.readInternal();
}

inline void ReginaPrefSet::save() {
    instance_.saveInternal();
}

inline void ReginaPrefSet::propagate() {
    emit instance_.preferencesChanged();
}

inline const QList<QUrl>& ReginaPrefSet::recentFiles() {
    return instance_.fileRecent_;
}

inline Qt::ToolButtonStyle ReginaPrefSet::toolButtonStyle() {
    return (global().displaySimpleToolbars ?
        Qt::ToolButtonTextBesideIcon : Qt::ToolButtonIconOnly);
}

#endif

