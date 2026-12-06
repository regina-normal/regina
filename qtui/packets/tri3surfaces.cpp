
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Qt User Interface                                                     *
 *                                                                        *
 *  Copyright (c) 1999-2026, Ben Burton                                   *
 *  For further details contact Ben Burton (bab@debian.org).              *
 *                                                                        *
 *  This program is free software; you can redistribute it and/or         *
 *  modify it under the terms of the GNU General Public License as        *
 *  published by the Free Software Foundation; either version 2 of the    *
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
#include "manifold/handlebody.h"
#include "snappea/snappeatriangulation.h"
#include "subcomplex/standardsubcomplex.h"
#include "triangulation/dim3.h"

// UI includes:
#include "tri3surfaces.h"
#include "reginamain.h"
#include "packets/censuswidget.h"

#include <QApplication>
#include <QClipboard>
#include <QMenu>
#include <QToolTip>
#include <QWhatsThis>

#define HAKEN_AUTO_CALC_ADJUSTMENT 2
#define STRICT_AUTO_CALC_THRESHOLD 50

using regina::Packet;

Tri3SurfacesUI::Tri3SurfacesUI(regina::Triangulation<3>* tri,
        regina::Packet* triAsPacket, PacketTabbedUI* useParentUI) :
        PacketViewerTab(useParentUI), tri_(tri), triAsPacket_(triAsPacket) {
    ui = new QWidget();
    QBoxLayout* layout = new QVBoxLayout(ui);

    layout->addStretch(2);

    QLabel* label;
    if (tri_->isSnapPea())
        label = new QLabel(tr(
            "<qt><b>Unfilled Manifold:<br>"
            "High-level Recognition Routines</b></qt>"), ui);
    else
        label = new QLabel(tr(
            "<qt><b>High-level Recognition Routines</b></qt>"), ui);
    label->setAlignment(Qt::AlignCenter);
    layout->addWidget(label);

    layout->addStretch(1);

    auto* grid = new QGridLayout();
    layout->addLayout(grid);
    grid->setColumnStretch(0, 1);
    grid->setColumnMinimumWidth(2, 5); // Horizontal gap
    grid->setColumnMinimumWidth(4, 5); // Horizontal gap
    grid->setColumnStretch(6, 1);

    QString msg;
    int row = 0;

    threeSphere = new Tri3Property(this, grid, row++,
        tr("3-sphere?"),
        tr("Calculate whether this is a 3-sphere"),
        tr("Is this a triangulation of the 3-sphere?"),
        tr("<qt>Calculate whether this is a triangulation of a 3-sphere.<p>"
            "<b>Warning:</b> This calculation is occasionally quite slow for "
            "larger triangulations (which is why 3-sphere recognition is not "
            "always run automatically).</qt>"),
        [this]() { tri_->isSphere(); });

    handlebody = new Tri3Property(this, grid, row++,
        tr("Handlebody?"),
        tr("Calculate whether this is an orientable handlebody"),
        tr("Is this a triangulation of an orientable handlebody?  "
            "If so, the genus of the handlebody will be shown here."),
        tr("<qt>Calculate whether this "
            "is a triangulation of an orientable handlebody.  "
            "The triangulation may have real boundary triangles, "
            "or it may be ideal (in which case I will assume that "
            "any ideal vertices are truncated).<p>"
            "<b>Warning:</b> This calculation is occasionally quite slow for "
            "larger triangulations (which is why handlebody recognition is not "
            "always run automatically).</qt>"),
        [this]() { tri_->recogniseHandlebody(); });

    TxI = new Tri3Property(this, grid, row++,
        tr("T × I?"),
        tr("Calculate whether this is the product of the torus "
            "with an interval"),
        tr("Is this a triangulation of the product of the torus "
            "with an interval?"),
        tr("<qt>Calculate whether this "
            "is a triangulation of the product of the torus with an interval.  "
            "The triangulation may have real boundary triangles "
            "and/or ideal vertices (which I will treated as though they were "
            "truncated).<p>"
            "<b>Warning:</b> This calculation is occasionally quite slow for "
            "larger triangulations (which is why this recognition is not "
            "always run automatically).</qt>"),
        [this]() { tri_->isTxI(); });

    zeroEff = new Tri3Property(this, grid, row++,
        tr("Zero-efficient?"),
        tr("Calculate 0-efficiency"),
        tr("Is this a 0-efficient triangulation?  "
            "A <i>0-efficient triangulation</i> is one whose only normal "
            "spheres or discs are vertex linking, and which has no 2-sphere "
            "boundary components."),
        tr("<qt>Calculate whether this triangulation is 0-efficient.<p>"
            "<b>Warning:</b> This calculation can be quite slow for larger "
            "triangulations (which is why 0-efficiency is not always "
            "calculated automatically).</qt>"),
        [this]() { tri_->isZeroEfficient(); });

    splitting = new Tri3Property(this, grid, row++,
        tr("Splitting surface?"),
        tr("Does this triangulation contain a splitting surface?  "
            "A <i>splitting surface</i> is a normal surface containing "
            "precisely one quadrilateral per tetrahedron and no other normal "
            "(or almost normal) discs."));

    irreducible = new Tri3Property(this, grid, row++,
        tr("Irreducible?"),
        tr("Calculate whether this 3-manifold is irreducible"),
        tr("Does this triangulation represent an "
            "irreducible 3-manifold?  A closed orientable 3-manifold is "
            "<i>irreducible</i> if every embedded sphere bounds a ball."),
        tr("<qt>Calculate whether this "
            "triangulation represents an irreducible 3-manifold.<p>"
            "<b>Warning:</b> This calculation can be quite slow for larger "
            "triangulations (which is why irreducibility is not always "
            "tested automatically).</qt>"),
        [this]() { tri_->isIrreducible(); });

    haken = new Tri3Property(this, grid, row++,
        tr("Haken?"),
        tr("Calculate whether this 3-manifold is Haken"),
        tr("Does this triangulation represent a Haken 3-manifold?  "
            "A closed orientable irreducible 3-manifold is "
            "<i>Haken</i> if it contains an embedded closed two-sided "
            "incompressible surface.<p>"
            "Hakenness testing is only available for irreducible 3-manifolds."),
        tr("<qt>Calculate whether this "
            "triangulation represents a Haken 3-manifold.<p>"
            "Hakenness testing is only available for irreducible "
            "3-manifolds.<p>"
            "<b>Warning:</b> This calculation can be quite slow for larger "
            "triangulations (which is why Hakenness is not always "
            "tested automatically).</qt>"),
        [this]() { tri_->isHaken(); });

    strict = new Tri3Property(this, grid, row++,
        tr("Strict angle structure?"),
        tr("Calculate whether this triangulation supports a "
            "strict angle structure"),
        tr("Does this triangulation support a strict angle structure?  "
            "A <i>strict</i> angle structure is one in which all angles "
            "are strictly positive."),
        tr("<qt>Calculate whether this "
            "triangulation supports a strict angle structure.<p>"
            "<b>Warning:</b> This calculation is fast for moderate-sized "
            "triangulations, but can become slow if the triangulation "
            "is extremely large (which is why this property is not always "
            "tested automatically).</qt>"),
        [this]() { tri_->hasStrictAngleStructure(); });

    hyperbolic = new Tri3Property(this, grid, row++,
        tr("Hyperbolic?"),
        tr("<qt>Does this triangulation "
            "represent a finite-volume hyperbolic 3-manifold?<p>"
            "Any answer shown here will be rigorously certified.</qt>"));

    layout->addStretch(1);

    QBoxLayout* mfdArea = new QHBoxLayout();
    manifold = new QLabel();
    manifold->setAlignment(Qt::AlignCenter);
    manifold->setWordWrap(true);
    mfdArea->addWidget(manifold, 1);
    msg = tr("<qt>Displays the name of the underlying 3-manifold if "
        "this is known, or if it can be recognised from the combinatorial "
        "structure of the triangulation.</qt>");
    manifold->setWhatsThis(msg);
    layout->addLayout(mfdArea);

    census = new CensusWidget<regina::Triangulation<3>>(tri_, ui);
    census->setWhatsThis(tr("<qt>Indicates whether this triangulation "
        "appears in any of Regina's in-built census databases.  "
        "If so, the name of the triangulation and/or the underlying "
        "3-manifold will be shown.</qt>"));
    layout->addWidget(census);

    layout->addStretch(2);

    // If the automatic calculation threshold changes, we should refresh.
    connect(&ReginaPrefSet::global(), &ReginaPrefSet::preferencesChanged,
        this, &Tri3SurfacesUI::refresh);

    manifold->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(manifold, &QWidget::customContextMenuRequested, this,
        &Tri3SurfacesUI::contextManifold);
}

regina::Packet* Tri3SurfacesUI::getPacket() {
    return triAsPacket_;
}

QWidget* Tri3SurfacesUI::getInterface() {
    return ui;
}

void Tri3SurfacesUI::refresh() {
    size_t autoCalcThreshold = ReginaPrefSet::global().triSurfacePropsThreshold;

    std::optional<bool> isHyp;
    if (! tri_->isValid())
        isHyp = false;

    name.clear();

    // Begin with the combinatorial recognition.
    auto std = regina::StandardSubcomplex<3>::recognise(*tri_);
    if (std) {
        auto mfd = std->manifold();
        if (mfd) {
            try {
                isHyp = mfd->isHyperbolic();
            } catch (const regina::NotImplemented&) {
                // No change to what we currently know regarding isHyp.
            }
            name = mfd->name();

            // If we have the 3-sphere, 3-ball or solid torus, then
            // automatically run the large recognition routines: these
            // should finish quickly and give results consistent with
            // the combinatorial routines.
            if (name == "S3") {
                tri_->isSphere();
            } else if (name == "B3") {
                tri_->isBall();
            } else if (name == "B2 x S1") {
                tri_->isSolidTorus();
            }
        }
    }

    if (! tri_->isSnapPea()) {
        if (tri_->knowsZeroEfficient() || tri_->size() <= autoCalcThreshold)
            zeroEff->setTrueFalse(tri_->isZeroEfficient());
        else
            zeroEff->setUnknown();

        // Now that hasSplittingSurface() is fast, we always compute it.
        splitting->setTrueFalse(tri_->hasSplittingSurface());
    } else {
        zeroEff->hide();
        splitting->hide();
    }

    if (tri_->isClosed()) {
        if (tri_->knowsSphere() || tri_->size() <= autoCalcThreshold) {
            if (tri_->isSphere()) {
                threeSphere->setTrueFalse(true);
                isHyp = false;
                if (name.empty())
                    name = "S3";
            } else {
                threeSphere->setTrueFalse(false);
            }
        } else {
            threeSphere->setUnknown();
        }
    } else {
        threeSphere->hide();
    }

    if (tri_->isOrientable() && tri_->countBoundaryComponents() > 0) {
        if (tri_->knowsHandlebody() || tri_->size() <= autoCalcThreshold) {
            ssize_t genus = tri_->recogniseHandlebody();

            if (genus >= 0) {
                handlebody->setValue(tr("Genus %1").arg(genus), Qt::darkGreen);
                isHyp = false;
                if (name.empty())
                    name = regina::Handlebody(genus).name();
            } else {
                handlebody->setTrueFalse(false);
            }
        } else {
            handlebody->setUnknown();
        }

        if (tri_->knowsTxI() || tri_->size() <= autoCalcThreshold) {
            if (tri_->isTxI()) {
                TxI->setTrueFalse(true);
                isHyp = false;
                if (name.empty())
                    name = "T × I";
            } else {
                TxI->setTrueFalse(false);
            }
        } else {
            TxI->setUnknown();
        }
    } else {
        handlebody->hide();
        TxI->hide();
    }

    if (tri_->isOrientable() && tri_->isClosed() && tri_->isValid() &&
            tri_->isConnected()) {
        if (tri_->knowsIrreducible() || tri_->size() <= autoCalcThreshold) {
            if (tri_->isIrreducible()) {
                irreducible->setTrueFalse(true);
            } else {
                irreducible->setTrueFalse(false);
                isHyp = false;
            }
        } else {
            irreducible->setUnknown();
        }
    } else {
        irreducible->hide();
    }

    // Use the same threshold adjustment as for 3-sphere recognition.
    if (tri_->isOrientable() && tri_->isClosed() && tri_->isValid() &&
            tri_->isConnected()) {
        if (tri_->knowsIrreducible() && ! tri_->isIrreducible()) {
            // We are not allowed to test Hakenness in this situation.
            haken->setValue(tr("N/A"), Qt::darkYellow);
        } else if (tri_->knowsHaken() ||
                tri_->size() + HAKEN_AUTO_CALC_ADJUSTMENT
                <= autoCalcThreshold) {
            // This will not trigger new knowledge about irreducibility,
            // since if the triangulation has few tetrahedra we would
            // have just run an irreducibility test in the previous section.
            haken->setTrueFalse(tri_->isHaken());
        } else {
            haken->setUnknown();
        }
    } else {
        haken->hide();
    }

    if (tri_->isIdeal() && ! tri_->hasBoundaryTriangles()) {
        if (tri_->knowsStrictAngleStructure() ||
                tri_->size() <= STRICT_AUTO_CALC_THRESHOLD) {
            if (tri_->hasStrictAngleStructure()) {
                strict->setYesNo(true);
                if (tri_->isValid() && tri_->isStandard())
                    isHyp = true;
            } else {
                strict->setYesNo(false);
            }
        } else {
            strict->setUnknown();
        }

        if (isHyp.has_value())
            hyperbolic->setYesNo(*isHyp);
        else
            hyperbolic->setUnknown();
    } else {
        strict->hide();
        hyperbolic->hide();
    }

    if (! name.empty()) {
        manifold->setText(tr("<qt><b>Manifold:</b>&nbsp;&nbsp;%1</qt>")
            .arg(QString(name.c_str()).toHtmlEscaped()));
    } else {
        manifold->setText(tr("<qt><b>Manifold:</b>&nbsp;&nbsp;"
            "Not recognised</qt>"));
    }

    census->refresh();
}

void Tri3SurfacesUI::contextManifold(const QPoint& pos) {
    if (name.empty())
        return;

    QMenu m(tr("Context menu"), manifold);
    QAction a("Copy manifold", manifold);
    connect(&a, &QAction::triggered, this, [this]() {
        QApplication::clipboard()->setText(name.c_str());
    });
    m.addAction(&a);
    m.exec(manifold->mapToGlobal(pos));
}

