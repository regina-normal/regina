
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

// Regina core includes:
#include "maths/matrix.h"
#include "surface/normalsurfaces.h"
#include "surface/surfacefilter.h"
#include "triangulation/dim3.h"

// UI includes:
#include "coordinatechooser.h"
#include "surfacescoordinateui.h"
#include "reginasupport.h"
#include "packetfilter.h"
#include "reginamain.h"
#include "reginaprefset.h"
#include "choosers/packetchooser.h"

#include <QHeaderView>
#include <QLabel>
#include <QLayout>
#include <QStyle>
#include <QTreeView>

using regina::NormalSurfaces;
using regina::Packet;

// The string to return in cases where a computation fails due to integer
// overflow:
#define OVERFLOW_RESULT tr("?")

SurfaceModel::SurfaceModel(NormalSurfaces* surfaces) :
        surfaces_(surfaces), coordSystem_(surfaces->coords()) {
    nFiltered = surfaces_->size();
    if (nFiltered == 0)
        realIndex = nullptr;
    else {
        realIndex = new unsigned[nFiltered];
        for (unsigned i = 0; i < nFiltered; ++i)
            realIndex[i] = i;
    }
}

void SurfaceModel::rebuild(regina::NormalCoords coordSystem) {
    beginResetModel();
    coordSystem_ = coordSystem;
    endResetModel();
}

bool SurfaceModel::rebuild(regina::NormalCoords coordSystem,
        regina::SurfaceFilter* filter) {
    beginResetModel();

    coordSystem_ = coordSystem;

    delete[] realIndex;
    nFiltered = 0;
    if (surfaces_->size() == 0)
        realIndex = nullptr;
    else {
        // Beware: SurfaceFilter::accept() could throw an exception.
        realIndex = new unsigned[surfaces_->size()];
        try {
            for (unsigned i = 0; i < surfaces_->size(); ++i)
                if ((! filter) || filter->accept((*surfaces_)[i]))
                    realIndex[nFiltered++] = i;
        } catch (const regina::UnsolvedCase&) {
            // Remove the filter from the model and notify the caller of the
            // problem.
            nFiltered = surfaces_->size();
            for (unsigned i = 0; i < nFiltered; ++i)
                realIndex[i] = i;
            endResetModel();
            return false;
        }
    }

    endResetModel();
    return true;
}

void SurfaceModel::rebuildUnicode() {
    // Only the edge weight / triangle arc headers need change here.
    if (coordSystem_ == regina::NormalCoords::Edge ||
            coordSystem_ == regina::NormalCoords::Arc)
        emit headerDataChanged(Qt::Horizontal, propertyColCount(),
            columnCount(QModelIndex()) - 1);
}

QModelIndex SurfaceModel::index(int row, int column,
        const QModelIndex& parent) const {
    return createIndex(row, column,
        quint32(columnCount(parent) * row + column));
}

int SurfaceModel::rowCount(const QModelIndex& /* unused parent*/) const {
    return nFiltered;
}

int SurfaceModel::columnCount(const QModelIndex& /* unused parent*/) const {
    return propertyColCount() +
        Coordinates::numColumns(coordSystem_, surfaces_->triangulation());
}

QVariant SurfaceModel::data(const QModelIndex& index, int role) const {
    unsigned surfaceIndex = realIndex[index.row()];

    if (role == Qt::DisplayRole) {
        const regina::NormalSurface& s = (*surfaces_)[surfaceIndex];

        if (index.column() == 0)
            return tr("%1.").arg(surfaceIndex);
        else if (index.column() == 1)
            return s.name().c_str();
        else if (index.column() == 2) {
            try {
                return s.eulerChar().stringValue().c_str();
            } catch (const regina::ReginaException&) {
                // This only happens for non-compact surfaces.
                // We could have either FailedPrecondition or UnsolvedCase.
                return QVariant();
            }
        } else if (surfaces_->isEmbeddedOnly() && index.column() == 3) {
            if (! s.isCompact())
                return QVariant();

            try {
                if (s.isOrientable())
                    return QString(QChar(0x2713 /* tick */));
                    // return tr("Yes");
                else
                    return tr("Non-or.");
            } catch (const regina::UnsolvedCase&) {
                return OVERFLOW_RESULT;
            }
        } else if (surfaces_->isEmbeddedOnly() && index.column() == 4) {
            if (! s.isCompact())
                return QVariant();

            if (s.isTwoSided())
                return "2";
            else
                return "1";
        } else if ((surfaces_->isEmbeddedOnly() && index.column() == 5) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 3)) {
            if (! s.isCompact()) {
                try {
                    if (s.triangulation().isSnapPea()) {
                        // Since we have peripheral curves, it is meaningful
                        // to display precise boundary slopes (if we can).
                        regina::MatrixInt slopes = s.boundaryIntersections();
                        QString ans = tr("Spun:");
                        // Display each boundary slope as (nu(L), -nu(M)).
                        for (unsigned i = 0; i < slopes.rows(); ++i)
                            ans += QString(" (%1, %2)")
                                .arg(slopes(i,1).stringValue().c_str())
                                .arg((-slopes(i,0)).stringValue().c_str());
                        return ans;
                    } else {
                        // We don't supply our own peripheral curves, so
                        // boundary slopes don't make sense.  But we can still
                        // try to count boundary components.
                        return tr("Spun: %1 × ∂").arg(
                            s.countBoundaries().stringValue().c_str());
                    }
                } catch (const regina::ReginaException&) {
                    // This could be a FailedPrecondition or an UnsolvedCase.
                    return tr("Spun");
                }
            } else if (s.hasRealBoundary()) {
                if (surfaces_->isEmbeddedOnly()) {
                    return s.countBoundaries().stringValue().c_str();
                } else
                    return tr("Real");
            } else
                return QString(QChar(0x2014 /* emdash */));
        } else if ((surfaces_->isEmbeddedOnly() && index.column() == 6) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 4)) {
            const regina::Vertex<3>* v = s.isVertexLink();
            auto [ eLinks, eThin ] = s.isNormalEdgeLink();
            auto [ fLinks, fThin ] = s.isNormalTriangleLink();
            auto ePos = eLinks.begin();
            auto fPos = fLinks.begin();

            bool hasThin = (v || eThin || fThin);
            bool hasNormal = (eLinks.size() > eThin || fLinks.size() > fThin);

            QString ans;

            if (hasThin) {
                ans = tr("Thin: ");
                if (v)
                    ans += tr("vtx %1").arg(v->index());
                if (eThin) {
                    if (v)
                        ans += tr(", ");
                    ans += tr("edge %1").arg((*ePos++)->index());
                    if (eThin == 2)
                        ans += tr(",%1").arg((*ePos++)->index());
                }
                if (fThin) {
                    if (v || eThin)
                        ans += tr(", ");
                    ans += tr("tri %1").arg((*fPos++)->index());
                    if (fThin == 2)
                        ans += tr(",%1").arg((*fPos++)->index());
                }
            }

            if (hasNormal) {
                if (hasThin)
                    ans += tr("; ");
                ans += tr("Normal: ");
                if (eLinks.size() > eThin) {
                    ans += tr("edge %1").arg((*ePos++)->index());
                    while (ePos != eLinks.end())
                        ans += tr(",%1").arg((*ePos++)->index());
                }
                if (fLinks.size() > fThin) {
                    if (eLinks.size() > eThin)
                        ans += tr(", ");
                    ans += tr("tri %1").arg((*fPos++)->index());
                    while (fPos != fLinks.end())
                        ans += tr(",%1").arg((*fPos++)->index());
                }
            }

            if (ans.isEmpty())
                return QVariant();
            else
                return ans;
        } else if ((surfaces_->isEmbeddedOnly() && index.column() == 7) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 5)) {
            if (s.isSplitting())
                return tr("Splitting");
            else if (size_t tot = s.isCentral())
                return tr("Central (%1)").arg(tot);
            else
                return QVariant();
        } else if (surfaces_->allowsAlmostNormal() &&
                ((surfaces_->isEmbeddedOnly() && index.column() == 8) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 6))) {
            regina::DiscType oct = s.octPosition();
            if (! oct)
                return QVariant();
            else {
                regina::LargeInteger tot = s.octs(oct.tetIndex, oct.type);
                if (tot == 1) {
                    return tr("K%1: %2 (1 oct)").
                        arg(oct.tetIndex).
                        arg(regina::quadString[oct.type].c_str());
                } else {
                    return tr("K%1: %2 (%3 octs)").
                        arg(oct.tetIndex).
                        arg(regina::quadString[oct.type].c_str()).
                        arg(tot.stringValue().c_str());
                }
            }
        } else {
            // The default case:
            regina::LargeInteger ans = Coordinates::getCoordinate(coordSystem_,
                s, index.column() - propertyColCount());
            if (ans == (long)0)
                return QVariant();
            else if (ans.isInfinite())
                return QString(QChar(0x221e /* &infin; */));
            else
                return ans.stringValue().c_str();
        }
    } else if (role == Qt::EditRole) {
        if (index.column() == 1)
            return (*surfaces_)[surfaceIndex].name().c_str();
        else
            return QVariant();
    } else if (role == Qt::ToolTipRole) {
        int propertyCols = propertyColCount();

        if (index.column() < propertyCols)
            return propertyColDesc(index.column());
        else
            return Coordinates::columnDesc(coordSystem_,
                index.column() - propertyCols, this, surfaces_->triangulation());
    } else if (role == Qt::ForegroundRole) {
        const regina::NormalSurface& s = (*surfaces_)[surfaceIndex];

        if (surfaces_->isEmbeddedOnly() && index.column() == 3) {
            if (! s.isCompact())
                return QVariant();

            try {
                if (s.isOrientable())
                    return QColor(Qt::darkGreen);
                else
                    return QColor(Qt::darkRed);
            } catch (const regina::UnsolvedCase&) {
                return QColor(Qt::darkYellow); // could not compute
            }
        } else if (surfaces_->isEmbeddedOnly() && index.column() == 4) {
            if (! s.isCompact())
                return QVariant();

            if (s.isTwoSided())
                return QColor(Qt::darkGreen);
            else
                return QColor(Qt::darkRed);
        } else if ((surfaces_->isEmbeddedOnly() && index.column() == 5) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 3)) {
            if (! s.isCompact())
                return QColor(Qt::darkYellow);
            else if (s.hasRealBoundary())
                return QColor(Qt::darkRed);
            else
                return QColor(Qt::darkGreen);
        } else if (surfaces_->allowsAlmostNormal() &&
                ((surfaces_->isEmbeddedOnly() && index.column() == 8) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 6))) {
            regina::DiscType oct = s.octPosition();
            if (oct) {
                if (s.octs(oct.tetIndex, oct.type) > 1)
                    return QColor(Qt::darkRed);
                else
                    return QColor(Qt::darkGreen);
            }
        } else
            return QVariant();
    } else if (role == Qt::TextAlignmentRole) {
        if (index.column() == 1)
            return Qt::AlignLeft; // Name
        else if (surfaces_->isEmbeddedOnly() && index.column() == 3)
            return Qt::AlignLeft; // Orientable
        else if ((surfaces_->isEmbeddedOnly() && index.column() == 5) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 3))
            return Qt::AlignLeft; // Boundary
        else if ((surfaces_->isEmbeddedOnly() && index.column() == 6) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 4))
            return Qt::AlignLeft; // Vertex / edge link
        else if ((surfaces_->isEmbeddedOnly() && index.column() == 7) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 5))
            return Qt::AlignLeft; // Splitting / central
        else if (surfaces_->allowsAlmostNormal() &&
                ((surfaces_->isEmbeddedOnly() && index.column() == 8) ||
                ((! surfaces_->isEmbeddedOnly()) && index.column() == 6)))
            return Qt::AlignLeft; // Octahedron
        else
            return Qt::AlignRight; // All other fields are numbers.
    }

    return QVariant();
}

QVariant SurfaceModel::headerData(int section, Qt::Orientation orientation,
        int role) const {
    if (orientation != Qt::Horizontal)
        return QVariant();

    if (role == Qt::DisplayRole) {
        int propCols = propertyColCount();

        if (section < propCols)
            return propertyColName(section);
        else
            return Coordinates::columnName(coordSystem_, section - propCols,
                surfaces_->triangulation());
    } else if (role == Qt::ForegroundRole) {
        if (coordSystem_ == regina::NormalCoords::Edge) {
            if (section >= propertyColCount() && surfaces_->triangulation().
                    edge(section - propertyColCount())->isBoundary())
                return QColor(Qt::darkYellow);
        } else if (coordSystem_ == regina::NormalCoords::Arc) {
            if (section >= propertyColCount() && surfaces_->triangulation().
                    triangle((section - propertyColCount()) / 3)->isBoundary())
                return QColor(Qt::darkYellow);
        }
        return QVariant();
    } else if (role == Qt::ToolTipRole) {
        int propertyCols = propertyColCount();

        if (section < propertyCols)
            return propertyColDesc(section);
        else
            return Coordinates::columnDesc(coordSystem_, section - propertyCols,
                this, surfaces_->triangulation());
    } else if (role == Qt::TextAlignmentRole)
        return Qt::AlignCenter;
    else
        return QVariant();
}

Qt::ItemFlags SurfaceModel::flags(const QModelIndex& index) const {
    if (index.column() == 1)
        return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
    else
        return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

bool SurfaceModel::setData(const QModelIndex& index, const QVariant& value,
        int role) {
    if (index.column() == 1 && role == Qt::EditRole) {
        // At present, NormalSurface::setName() does not fire a change
        // event (since a normal surface does not know what list it
        // belongs to).  Fire it here instead.
        NormalSurfaces::PacketChangeSpan span(*surfaces_);
        const_cast<regina::NormalSurface&>(
            (*surfaces_)[realIndex[index.row()]]).
            setName(value.toString().toUtf8().constData());
        return true;
    } else
        return false;
}

int SurfaceModel::propertyColCount() const {
    return (surfaces_->isEmbeddedOnly() ? 8 : 6) +
        (surfaces_->allowsAlmostNormal() ? 1 : 0);
}

QString SurfaceModel::propertyColName(int whichCol) const {
    if (surfaces_->isEmbeddedOnly()) {
        switch (whichCol) {
            case 0 : return QString(); // Surface number
            case 1 : return tr("Name");
            case 2 : return tr("Euler");
            case 3 : return tr("Orient");
            case 4 : return tr("Sides");
            case 5 : return tr("Bdry");
            case 6 : return tr("Link");
            case 7 : return tr("Type");
        }
        if (whichCol == 8 && surfaces_->allowsAlmostNormal())
            return tr("Octagon");
    } else {
        switch (whichCol) {
            case 0 : return QString(); // Surface number
            case 1 : return tr("Name");
            case 2 : return tr("Euler");
            case 3 : return tr("Bdry");
            case 4 : return tr("Link");
            case 5 : return tr("Type");
        }
        if (whichCol == 6 && surfaces_->allowsAlmostNormal())
            return tr("Octagon");
    }

    return tr("Unknown");
}

QString SurfaceModel::propertyColDesc(int whichCol) const {
    if (surfaces_->isEmbeddedOnly()) {
        switch (whichCol) {
            case 0: return tr("The index of this surface within the "
                "overall list (surfaces are numbered 0,1,2,...)");
            case 1: return tr("Name (this has no special meaning and "
                "can be edited)");
            case 2: return tr("Euler characteristic");
            case 3: return tr("Is this surface orientable?");
            case 4: return tr("1-sided or 2-sided");
            case 5: return tr("What kind of boundary does this "
                "surface have?");
            case 6: return tr("Has this surface been identified as "
                "the link of a particular subcomplex?");
            case 7: return tr("Other interesting properties");
        }
        if (whichCol == 8 && surfaces_->allowsAlmostNormal())
            return tr("The coordinate position containing the octagonal "
                "disc type, and the number of discs of that type");
    } else {
        switch (whichCol) {
            case 0: return tr("The index of this surface within the "
                "overall list (surfaces are numbered 0,1,2,...)");
            case 1: return tr("Name (this has no special meaning and "
                "can be edited)");
            case 2: return tr("Euler characteristic");
            case 3: return tr("What kind of boundary does this "
                "surface have?");
            case 4: return tr("Has this surface been identified as "
                "the link of a particular subcomplex?");
            case 5: return tr("Other interesting properties");
        }
        if (whichCol == 6 && surfaces_->allowsAlmostNormal())
            return tr("The coordinate position containing the octagonal "
                "disc type, and the number of discs of that type");
    }

    return tr("Unknown");
}

SurfacesCoordinateUI::SurfacesCoordinateUI(
        regina::PacketOf<NormalSurfaces>* packet,
        PacketTabbedUI* useParentUI) :
        PacketEditorTab(useParentUI), surfaces(packet), appliedFilter(nullptr),
        currentlyResizing(false) {
    // Set up the UI.
    ui = new QWidget();
    QBoxLayout* uiLayout = new QVBoxLayout(ui);
    uiLayout->setContentsMargins(0, 0, 0, 0);
    uiLayout->addSpacing(5);

    QBoxLayout* hdrLayout = new QHBoxLayout();
    uiLayout->addLayout(hdrLayout);

    // Set up the coordinate selector.
    auto* label = new QLabel(tr("Display coordinates:"));
    hdrLayout->addWidget(label);
    coords = new CoordinateChooser();
    coords->insertAllViewers(surfaces);
    coords->setCurrentSystem(surfaces->coords());
    connect(coords, &QComboBox::activated, this,
        &SurfacesCoordinateUI::refresh);
    hdrLayout->addWidget(coords);
    QString msg = tr("Allows you to view these normal surfaces in a "
        "different coordinate system.");
    label->setWhatsThis(msg);
    coords->setWhatsThis(msg);

    hdrLayout->addStretch(1);

    // Set up the filter selector.
    label = new QLabel(tr("Apply filter:"));
    hdrLayout->addWidget(label);
    filter = new PacketChooser(surfaces->root(),
        new SingleTypeFilter<regina::SurfaceFilter>(),
        PacketChooser::RootRole::Packet, true, nullptr, ui);
    filter->setAutoUpdate(true);
    connect(filter, &QComboBox::activated, this,
        &SurfacesCoordinateUI::refresh);
    hdrLayout->addWidget(filter);
    msg = tr("<qt>Allows you to filter this list so that only normal "
        "surfaces satisfying particular properties are displayed.<p>"
        "To use this feature you need a separate surface filter.  You "
        "can create new surface filters through the <i>Packet Tree</i> "
        "menu.</qt>");
    label->setWhatsThis(msg);
    filter->setWhatsThis(msg);

    // Set up the coordinate table.
    model = new SurfaceModel(surfaces);

    table = new QTreeView();
    table->setItemsExpandable(false);
    table->setRootIsDecorated(false);
    table->setAlternatingRowColors(true);
    table->header()->setStretchLastSection(false);
    table->setSelectionMode(QTreeView::SingleSelection);
    table->setWhatsThis(tr("Displays details of the individual normal "
        "surfaces in this list.<p>"
        "Each row represents a single normal (or almost normal) surface.  "
        "As well as various properties of the surface, each row contains "
        "a detailed representation of the surface in the currently selected "
        "coordinate system.<p>"
        "For details on what each property means or what each coordinate "
        "represents, hover the mouse over the column header (or refer "
        "to the users' handbook).</qt>"));
    // Add grid lines:
    // For some reason, when we set cell borders, the selection
    // background changes to white (-> white on white, which is unreadable).
    // So reluctantly we also break the native system style and explicitly
    // set a background ourselves.  I would love a better way of dealing
    // with this. :/
    table->setStyleSheet("QTreeView::item:selected { "
                            "background: qlineargradient(x1: 0, y1: 0, "
                                "x2: 0, y2: 1, stop: 0 #6ea1f1, "
                                "stop: 1 #567dbc); "
                         "} "
                         "QTreeView::item { "
                            "border: 1px solid #d9d9d9; "
                            "border-top-color: transparent; "
                            "border-left-color: transparent; "
                         "}");
    table->setModel(model);
    table->header()->resizeSections(QHeaderView::ResizeToContents);
    uiLayout->addWidget(table, 1);

    connect(table->header(), &QHeaderView::sectionResized, this,
        &SurfacesCoordinateUI::columnResized);

    actCutAlong = new QAction(this);
    actCutAlong->setText(tr("Cu&t Along Surface"));
    actCutAlong->setIcon(ReginaSupport::regIcon("cutalong"));
    actCutAlong->setToolTip(tr("Cut the triangulation along the "
        "selected surface"));
    actCutAlong->setEnabled(false);
    actCutAlong->setWhatsThis(tr("Cuts open the surround triangulation "
        "along the selected surface.  This triangulation will not "
        "be changed; instead a new cut-open triangulation will be created.<p>"
        "This operation will never change the topology of the underlying "
        "3-manifold beyond just cutting along the surface (as opposed to "
        "the related <i>crushing</i> operation, which might).  However, "
        "because the new surface boundaries are created from real "
        "boundary triangles, the resulting number of tetrahedra might be very "
        "large."));
    connect(actCutAlong, &QAction::triggered, this,
        &SurfacesCoordinateUI::cutAlong);
    surfaceActionList.push_back(actCutAlong);

    actCrush = new QAction(this);
    actCrush->setText("Crus&h Surface");
    actCrush->setIcon(ReginaSupport::regIcon("crush"));
    actCrush->setToolTip(tr("Crush the selected surface to a point"));
    actCrush->setEnabled(false);
    actCrush->setWhatsThis(tr("Crushes the selected surface to a point "
        "within the surrounding triangulation.  This triangulation will not "
        "be changed; instead a new crushed triangulation will be created.<p>"
        "<b>Warning:</b> This routine simply removes all tetrahedra "
        "containing quadrilateral discs and rejoins the others "
        "appropriately.  In some circumstances this might change the "
        "topology of the underlying 3-manifold beyond just slicing along "
        "the surface and shrinking the resulting boundary/boundaries "
        "to points."));
    surfaceActionList.push_back(actCrush);
    connect(actCrush, &QAction::triggered, this,
        &SurfacesCoordinateUI::crush);

    connect(table->selectionModel(), &QItemSelectionModel::selectionChanged,
        this, &SurfacesCoordinateUI::updateActionStates);

    // If we've changed the unicode setting, then we may need some redrawing.
    connect(&ReginaPrefSet::global(), &ReginaPrefSet::preferencesChanged,
        model, &SurfaceModel::rebuildUnicode);
}

SurfacesCoordinateUI::~SurfacesCoordinateUI() {
    delete model;
}

const std::vector<QAction*>& SurfacesCoordinateUI::getPacketTypeActions() {
    return surfaceActionList;
}

regina::Packet* SurfacesCoordinateUI::getPacket() {
    return surfaces;
}

QWidget* SurfacesCoordinateUI::getInterface() {
    return ui;
}

void SurfacesCoordinateUI::refresh() {
    // Update the current filter.
    filter->refreshContents();

    bool filterChanged = false;
    if (filter->selectedPacket().get() != appliedFilter) {
        filterChanged = true;
        if (appliedFilter)
            appliedFilter->unlisten(this);
        appliedFilter = static_cast<regina::SurfaceFilter*>(
            filter->selectedPacket().get());
        if (appliedFilter)
            appliedFilter->listen(this);
    }

    // Rebuild the underlying data model.
    regina::NormalCoords selectedSystem = coords->getCurrentSystem();
    bool coordsChanged = (model->coordSystem() != selectedSystem);
    if (filterChanged) {
        if (! model->rebuild(selectedSystem, appliedFilter)) {
            // It was not possible to apply the filter.
            if (appliedFilter) {
                appliedFilter->unlisten(this);
                appliedFilter = nullptr;
                filter->selectPacket({});
                ReginaSupport::warn(ui,
                    QObject::tr("I could not apply the chosen filter."),
                    QObject::tr("Typically this means that some surface has "
                        "normal coordinates so enormous that the necessary "
                        "test(s) could not be performed."));
            }
        }
    } else
        model->rebuild(selectedSystem); // Faster if the filter is the same.

    // Tidy up.
    updateActionStates();
    if (coordsChanged) {
        currentlyResizing = true;
        table->header()->resizeSections(QHeaderView::ResizeToContents);
        currentlyResizing = false;
    }
}

void SurfacesCoordinateUI::packetBeingDestroyed(regina::PacketShell) {
    // Our currently applied filter is being destroyed.
    filter->setCurrentIndex(0); // (i.e., None)
    refresh();
}

void SurfacesCoordinateUI::cutAlong() {
    if (table->selectionModel()->selectedIndexes().empty()) {
        ReginaSupport::info(ui,
            tr("Please select a normal surface to cut along."));
        return;
    }

    size_t whichSurface = model->surfaceIndex(
        table->selectionModel()->selectedIndexes().front());
    const regina::NormalSurface& toCutAlong = model->surfaces()[whichSurface];
    if (! toCutAlong.isCompact()) {
        ReginaSupport::info(ui,
            tr("I can only cut along compact surfaces."),
            tr("The surface you have selected is non-compact "
                "(i.e., has infinitely many normal discs)."));
        return;
    }
    if (! toCutAlong.embedded()) {
        ReginaSupport::info(ui,
            tr("I can only cut along properly embedded surfaces."),
            tr("The surface you have selected is either immersed or "
                "singular."));
        return;
    }

    // Go ahead and cut along the surface.
    // Note that cutAlong() will simplify the triangulation automatically.
    try {
        auto ans = regina::make_packet(toCutAlong.cutAlong(),
            "Cut #" + std::to_string(whichSurface));
        surfaces->append(ans);
        enclosingPane->getMainWindow()->packetView(*ans, true, true);
    } catch (const regina::UnsolvedCase&) {
        ReginaSupport::warn(ui,
            QObject::tr("This surface is too large to cut along."),
            QObject::tr("Its normal coordinates are so enormous that "
                "attempting to cut along it would create an impossible "
                "memory requirement."));
    }
}

void SurfacesCoordinateUI::crush() {
    if (table->selectionModel()->selectedIndexes().empty()) {
        ReginaSupport::info(ui,
            tr("Please select a normal surface to crush."));
        return;
    }

    size_t whichSurface = model->surfaceIndex(
        table->selectionModel()->selectedIndexes().front());
    const regina::NormalSurface& toCrush = model->surfaces()[whichSurface];
    if (! toCrush.isCompact()) {
        ReginaSupport::info(ui,
            tr("I can only crush compact surfaces."),
            tr("The surface you have selected is non-compact "
                "(i.e., has infinitely many normal discs)."));
        return;
    }
    if (! toCrush.embedded()) {
        ReginaSupport::info(ui,
            tr("I can only crush properly embedded surfaces."),
            tr("The surface you have selected is either immersed or "
                "singular."));
        return;
    }
    if (! toCrush.normal()) {
        ReginaSupport::info(ui,
            tr("I cannot crush almost normal surfaces."),
            tr("The surface you have selected contains one or more "
                "octagonal discs."));
        return;
    }

    // Go ahead and crush it.
    auto ans = regina::make_packet(toCrush.crush(),
        "Crushed #" + std::to_string(whichSurface));
    surfaces->append(ans);
    enclosingPane->getMainWindow()->packetView(*ans, true, true);
}

void SurfacesCoordinateUI::updateActionStates() {
    actCutAlong->setEnabled(table->selectionModel()->hasSelection());
    actCrush->setEnabled(table->selectionModel()->hasSelection());
}

void SurfacesCoordinateUI::columnResized(int section, int, int newSize) {
    int nNonCoordSections = model->propertyColCount();
    if (currentlyResizing || section < nNonCoordSections)
        return;

    // A coordinate column has been resized.
    // Resize all coordinate columns.
    currentlyResizing = true;
    for (int i = nNonCoordSections; i < model->columnCount(QModelIndex()); i++)
        table->setColumnWidth(i, newSize);
    currentlyResizing = false;
}

