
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

/*! \file tri3surfaces.h
 *  \brief Provides a normal surface properties viewer for triangulations.
 */

#ifndef __TRI3SURFACES_H
#define __TRI3SURFACES_H

#include "census/census.h"
#include "triangulation/dim3.h"
#include "../packettabui.h"
#include "../patiencedialog.h"
#include "../reginasupport.h"

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

class Tri3SurfacesUI;
template <regina::CensusSearchable ObjectType> class CensusWidget;

/**
 * Manages a single row of the triangulate properties grid (corresponding to
 * a single triangulation property).
 */
class Tri3Property : public QObject {
    private:
        QLabel* title_;
        QLabel* value_;
        QAbstractButton* compute_;

    public:
        /**
         * Constructor for properties that are computed on demand.
         *
         * \a compute should be a lambda that takes no arguments, and whose
         * job is to compute the relevant property and not return until this
         * computation is done.
         *
         * This lambda will be copied around, which means it should not
         * capture any large objects by value.
         */
        template <std::invocable<> Compute>
        Tri3Property(Tri3SurfacesUI* ui, QGridLayout* grid, int row,
                const QString& title,
                const QString& toolTip,
                const QString& valueWhatsThis,
                const QString& buttonWhatsThis,
                Compute compute);

        /**
         * Constructor for properties that are always computed.
         */
        Tri3Property(Tri3SurfacesUI* ui, QGridLayout* grid, int row,
                const QString& title,
                const QString& valueWhatsThis);

        void setVisible(bool visible) {
            title_->setVisible(visible);
            value_->setVisible(visible);
            if (compute_)
                compute_->setVisible(visible);
        }

        void hide() {
            title_->setVisible(false);
            value_->setVisible(false);
            if (compute_)
                compute_->setVisible(false);
        }

        void setValue(const QString& value, Qt::GlobalColor colour) {
            value_->setText(value);
            QPalette pal = value_->palette();
            pal.setColor(value_->foregroundRole(), colour);
            value_->setPalette(pal);

            title_->setVisible(true);
            value_->setVisible(true);
            if (compute_)
                compute_->setVisible(false);
        }

        void setTrueFalse(bool value) {
            if (value)
                setValue(tr("True"), Qt::darkGreen);
            else
                setValue(tr("False"), Qt::darkRed);
        }

        void setYesNo(bool value) {
            if (value)
                setValue(tr("Yes"), Qt::darkGreen);
            else
                setValue(tr("No"), Qt::darkRed);
        }

        void setUnknown() {
            value_->setText(tr("Unknown"));
            QPalette pal = value_->palette();
            pal.setColor(value_->foregroundRole(), Qt::darkGray);
            value_->setPalette(pal);

            title_->setVisible(true);
            value_->setVisible(true);
            if (compute_) {
                compute_->setVisible(true);
                compute_->setEnabled(true);
            }
        }
};

/**
 * A triangulation page for viewing normal surface properties.
 */
class Tri3SurfacesUI : public QObject, public PacketViewerTab {
    private:
        /**
         * Packet details
         */
        /**
         * Packet details:
         * - tri_ and triAsPacket_ are the same object, which may be either
         *   a Triangulation<3> or a SnapPeaTriangulation packet.
         */
        regina::Triangulation<3>* tri_;
        regina::Packet* triAsPacket_;
        std::string name;

        /**
         * Internal components
         */
        QWidget* ui;
        Tri3Property* threeSphere;
        Tri3Property* handlebody;
        Tri3Property* TxI;
        Tri3Property* zeroEff;
        Tri3Property* splitting;
        Tri3Property* irreducible;
        Tri3Property* haken;
        Tri3Property* strict;
        Tri3Property* hyperbolic;
        QLabel* manifold;
        CensusWidget<regina::Triangulation<3>>* census;

    public:
        /**
         * Constructor.
         */
        Tri3SurfacesUI(regina::Triangulation<3>* tri,
            regina::Packet* triAsPacket, PacketTabbedUI* useParentUI);

        /**
         * PacketViewerTab overrides.
         */
        regina::Packet* getPacket() override;
        QWidget* getInterface() override;
        void refresh() override;

        /**
         * Support clipboard actions.
         */
        void contextManifold(const QPoint& pos);
};

// This constructor must be defined after Tri3SurfaceUI.

template <std::invocable<> Compute>
Tri3Property::Tri3Property(Tri3SurfacesUI* ui, QGridLayout* grid, int row,
        const QString& title,
        const QString& toolTip,
        const QString& valueWhatsThis,
        const QString& buttonWhatsThis,
        Compute compute) : QObject(ui) {
    QWidget* parent = ui->getInterface();

    title_ = new QLabel(title, parent);
    title_->setWhatsThis(valueWhatsThis);
    grid->addWidget(title_, row, 1);

    value_ = new QLabel(parent);
    value_->setWhatsThis(valueWhatsThis);
    grid->addWidget(value_, row, 3);

    compute_ = new QPushButton(ReginaSupport::themeIcon("system-run"),
        tr("Calculate"), parent);
    compute_->setToolTip(toolTip);
    compute_->setWhatsThis(buttonWhatsThis);
    grid->addWidget(compute_, row, 5);

    connect(compute_, &QPushButton::clicked, ui, [ui, compute]() {
        PatienceDialog* dlg = PatienceDialog::warn(
            tr("Calculating…"), ui->getInterface());
        try {
            compute();
        } catch (const regina::UnsolvedCase&) {
            delete dlg;
            ReginaSupport::warn(ui->getInterface(),
                tr("Calculation not possible"),
                tr("This computation encountered a normal surface with "
                    "coordinates so large that it created an impossible "
                    "memory requirement for this hardware."));
            return;
        }
        delete dlg;
        ui->refresh();
    });
}

inline Tri3Property::Tri3Property(Tri3SurfacesUI* ui, QGridLayout* grid,
        int row, const QString& title, const QString& valueWhatsThis) :
        QObject(ui), compute_(nullptr) {
    QWidget* parent = ui->getInterface();

    title_ = new QLabel(title, parent);
    title_->setWhatsThis(valueWhatsThis);
    grid->addWidget(title_, row, 1);

    value_ = new QLabel(parent);
    value_->setWhatsThis(valueWhatsThis);
    grid->addWidget(value_, row, 3);
}

#endif
