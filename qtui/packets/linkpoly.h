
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

/*! \file linkpoly.h
 *  \brief Provides a tab for viewing link polynomials.
 */

#ifndef __LINKPOLY_H
#define __LINKPOLY_H

#include "elidedlabel.h"
#include "packettabui.h"
#include "patiencedialog.h"
#include "progressdialogs.h"
#include "reginasupport.h"
#include <thread>
#include <QAction>
#include <QApplication>
#include <QBoxLayout>
#include <QClipboard>
#include <QDialog>
#include <QFont>
#include <QLabel>
#include <QMenu>
#include <QPushButton>

class QRadioButton;
class LinkPolynomialUI;

namespace regina {
    class Link;
    class Packet;
};

/**
 * A dialog that allows the user to view the full details of a link polynomial
 * and/or copy it to the clipboard.
 */
class PolynomialDetail : public QDialog {
    private:
        QString text_;
        QString plainText_;

        QAbstractButton* copy_;
        QAbstractButton* copyPlain_;
        QAbstractButton* close_;

    public:
        PolynomialDetail(const QString& polynomialName, const QString& value,
            const QString& plainValue, QWidget* parent);

    private:
        void clicked(QAbstractButton* src);
};

/**
 * Manages a section of the link polynomials tab for displaying and computing
 * a single polynomial.
 */
class LinkPolynomial : public QWidget {
    public:
        template <size_t n> using Decorations = std::array<QWidget*, n>;

    private:
        ElidedLabel* value_;
        QAbstractButton* compute_;
        QAbstractButton* view_;
        QWidget* options_;
        bool known_ { false };

    public:
        /**
         * Constructor for properties that are computed on demand.
         *
         * \a compute should be a lambda whose job is to compute the relevant
         * polynomial and not return until this computation is done.
         * It may take one of two forms:
         *
         * - `compute(regina::ProgressTracker*), to be used for expensive
         *   algorithms for which percentage-based progress tracking is
         *   available;
         *
         * - `compute()`, to be used for expensive polynomial-time algorithms
         *   (such as Alexander and theta polynomials), for which there is no
         *   progress tracking at all.
         *
         * \a plain should be a lambda that takes no arguments, and that
         * returns a `std::string` that presents the link polynomial in
         * plain ASCII format (suitable for copying to the clipboard via
         * "Copy plain text").
         *
         * Both lambdas will be copied around, which means they should not
         * capture any large objects by value.
         */
        template <typename Compute, std::invocable<> PlainValue,
                size_t nDecorations>
        LinkPolynomial(LinkPolynomialUI* ui,
            const QString& label,
            const QString& title,
            const QString& toolTip,
            const QString& valueWhatsThis,
            const QString& buttonWhatsThis,
            Compute compute, PlainValue plain,
            Decorations<nDecorations> decorations);

        /**
         * Constructor for properties that are always computed.
         *
         * \a plain should be a lambda that takes no arguments, and that
         * returns a `std::string` that presents the link polynomial in
         * plain ASCII format (suitable for copying to the clipboard via
         * "Copy plain text").
         *
         * This lambda will be copied around, which means it should not
         * capture any large objects by value.
         */
        template <std::invocable<> PlainValue>
        LinkPolynomial(LinkPolynomialUI* ui,
            const QString& label,
            const QString& title,
            const QString& valueWhatsThis,
            PlainValue plain);

    public:
        void set(const std::string& value) {
            if (compute_)
                compute_->setVisible(false);

            value_->setText(value.c_str());
            QPalette pal = value_->palette();
            pal.setColor(value_->foregroundRole(), Qt::black);
            value_->setPalette(pal);

            known_ = true;
            view_->setVisible(true);
            setVisible(true);
        }

        void set(const regina::Polynomial<regina::Integer>& poly, bool unicode,
                const char* varUnicode, const char* varPlain = nullptr) {
            if (unicode)
                set(poly.utf8(varUnicode));
            else
                set(poly.str(varPlain ? varPlain : varUnicode));
        }

        void set(const regina::Laurent<regina::Integer>& poly, bool unicode,
                const char* varUnicode, const char* varPlain = nullptr) {
            if (unicode)
                set(poly.utf8(varUnicode));
            else
                set(poly.str(varPlain ? varPlain : varUnicode));
        }

        void set(const regina::Laurent<regina::Integer, 2>& poly, bool unicode,
                const char* varXUnicode, const char* varYUnicode,
                const char* varXPlain, const char* varYPlain) {
            if (unicode)
                set(poly.utf8(varXUnicode, varYUnicode));
            else
                set(poly.str(varXPlain, varYPlain));
        }

        void set(const regina::Arrow& poly, bool unicode) {
            if (unicode)
                set(poly.utf8());
            else
                set(poly.str());
        }

        void setUnknown() {
            known_ = false;
            view_->setVisible(false);

            value_->setText(tr("Unknown"));
            QPalette pal = value_->palette();
            pal.setColor(value_->foregroundRole(), Qt::darkGray);
            value_->setPalette(pal);

            if (compute_)
                compute_->setVisible(true);
            setVisible(true);
        }

        void setUnavailable(const QString& forWhat) {
            known_ = false;
            view_->setVisible(false);
            if (compute_)
                compute_->setVisible(false);

            value_->setText(tr("Not available for %1").arg(forWhat));
            QPalette pal = value_->palette();
            pal.setColor(value_->foregroundRole(), Qt::darkGray);
            value_->setPalette(pal);

            setVisible(true);
        }

        void hide() {
            setVisible(false);
        }
};

/**
 * A packet viewer tab for viewing graphs related to a link.
 */
class LinkPolynomialUI : public QObject, public PacketViewerTab {
    private:
        /**
         * The link itself
         */
        regina::PacketOf<regina::Link>* link;

        /**
         * Internal components
         */
        QWidget* ui;
        LinkPolynomial* alexander;
        LinkPolynomial* jones;
        LinkPolynomial* homfly;
        LinkPolynomial* theta;
        LinkPolynomial* bracket;
        LinkPolynomial* affineIndex;
        LinkPolynomial* arrow;
        QRadioButton* btnAZ;
        QRadioButton* btnLM;

    public:
        /**
         * Constructor and destructor.
         */
        LinkPolynomialUI(regina::PacketOf<regina::Link>* useLink,
            PacketTabbedUI* useParentUI);

        /**
         * PacketViewerTab overrides.
         */
        regina::Packet* getPacket() override;
        QWidget* getInterface() override;
        void refresh() override;

        /**
         * Change the display style.
         */
        void homflyTypeChanged(bool checked);

        /**
         * Notify that preferences have changed.
         */
        void updatePreferences();

        /**
         * Support clipboard actions.
         */
        std::string jonesPlain();

    private:
        /**
         * Update the UI to reflect the current unicode setting.
         */
        void updateLabels();
};

template <typename Compute, std::invocable<> PlainValue, size_t nDecorations>
LinkPolynomial::LinkPolynomial(LinkPolynomialUI* ui,
        const QString& label,
        const QString& title,
        const QString& toolTip,
        const QString& valueWhatsThis,
        const QString& buttonWhatsThis,
        Compute compute, PlainValue plain,
        Decorations<nDecorations> decorations) : QWidget() {
    QWidget* parent = ui->getInterface();

    auto* blockLayout = new QVBoxLayout(this);
    blockLayout->setContentsMargins(0, 0, 0, 0);
    blockLayout->setSpacing(0);

    auto* header = new QLabel(label, parent);
    QFont font = header->font();
    font.setBold(true);
    header->setFont(font);
    header->setWhatsThis(valueWhatsThis);

    if constexpr (nDecorations == 0) {
        blockLayout->addWidget(header);
    } else {
        auto* sublayout = new QHBoxLayout();
        sublayout->setContentsMargins(0, 0, 0, 0);
        sublayout->setSpacing(0);
        sublayout->addWidget(header);
        sublayout->addStretch(1);
        for (auto d : decorations) {
            sublayout->addSpacing(5);
            sublayout->addWidget(d);
        }
        blockLayout->addLayout(sublayout);
    }

    blockLayout->addSpacing(5);

    auto* sublayout = new QHBoxLayout();
    sublayout->setContentsMargins(0, 0, 0, 0);
    sublayout->setSpacing(0);
    value_ = new ElidedLabel(parent);
    value_->setWhatsThis(valueWhatsThis);
    sublayout->addWidget(value_, 1);
    sublayout->addSpacing(5);
    view_ = new QPushButton(ReginaSupport::regIcon("expand-frame"),
        tr("Detail"), parent);
    view_->setToolTip(tr("View full details of the polynomial"));
    view_->setWhatsThis(tr("Open a pop-up window with full details "
        "of the polynomial, including options to copy it to the clipboard."));
    view_->setVisible(false);
    sublayout->addWidget(view_);
    compute_ = new QPushButton(ReginaSupport::themeIcon("system-run"),
        tr("Calculate"), parent);
    compute_->setToolTip(toolTip);
    compute_->setWhatsThis(buttonWhatsThis);
    compute_->setVisible(false);
    sublayout->addWidget(compute_);

    connect(view_, &QPushButton::clicked, this, [this, title, plain]() {
        PolynomialDetail(title, value_->text(), plain().c_str(), this).exec();
    });
    connect(compute_, &QPushButton::clicked, ui, [ui, compute]() {
        if constexpr (std::invocable<Compute, regina::ProgressTracker*>) {
            // This computation offers numerical progress tracking.
            regina::ProgressTracker tracker;
            ProgressDialogNumeric dlg(&tracker, tr("Computing polynomial"),
                ui->getInterface());
            std::thread(compute, std::addressof(tracker)).detach();
            if (! dlg.run())
                return;
            dlg.hide();
        } else {
            // This is an expensive polynomial-time computation (e.g., Alexander
            // or theta), and it does not offer progress tracking at all.
            static_assert(std::invocable<Compute>);
            PatienceDialog* dlg = PatienceDialog::warn(tr(
                "This is a polynomial-time computation, but it\n"
                "can still be a little slow for larger diagrams.\n\n"
                "Please be patient."), ui->getInterface());
            compute();
            delete dlg;
        }

        // Now querying the polynomial should be instantaneous.
        ui->refresh();
    });
    blockLayout->addLayout(sublayout);

    blockLayout->addSpacing(10);

    value_->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(value_, &QWidget::customContextMenuRequested, this,
            [this, plain](const QPoint& pos) {
        if (! known_)
            return;

        QMenu m(tr("Context menu"), value_);

        QAction copy("Copy", this);
        QAction copyPlain("Copy plain text", this);
        connect(&copy, &QAction::triggered, this, [this]() {
            QApplication::clipboard()->setText(value_->text());
        });
        connect(&copyPlain, &QAction::triggered, this, [plain]() {
            QApplication::clipboard()->setText(plain().c_str());
        });
        m.addAction(&copy);
        m.addAction(&copyPlain);

        m.exec(value_->mapToGlobal(pos));
    });
}

template <std::invocable<> PlainValue>
LinkPolynomial::LinkPolynomial(LinkPolynomialUI* ui,
        const QString& label,
        const QString& title,
        const QString& valueWhatsThis,
        PlainValue plain) : QWidget(), compute_(nullptr) {
    QWidget* parent = ui->getInterface();

    auto* blockLayout = new QVBoxLayout(this);
    blockLayout->setContentsMargins(0, 0, 0, 0);
    blockLayout->setSpacing(0);

    auto* header = new QLabel(label, parent);
    QFont font = header->font();
    font.setBold(true);
    header->setFont(font);
    header->setWhatsThis(valueWhatsThis);
    blockLayout->addWidget(header);

    blockLayout->addSpacing(5);

    auto* sublayout = new QHBoxLayout();
    sublayout->setContentsMargins(0, 0, 0, 0);
    sublayout->setSpacing(0);
    value_ = new ElidedLabel(parent);
    value_->setWhatsThis(valueWhatsThis);
    sublayout->addWidget(value_, 1);
    sublayout->addSpacing(5);
    view_ = new QPushButton(ReginaSupport::regIcon("expand-frame"),
        tr("Detail"), parent);
    view_->setToolTip(tr("View full details of the polynomial"));
    view_->setWhatsThis(tr("Open a pop-up window with full details "
        "of the polynomial, including options to copy it to the clipboard."));
    view_->setVisible(false);
    sublayout->addWidget(view_);
    blockLayout->addLayout(sublayout);

    connect(view_, &QPushButton::clicked, this, [this, title, plain]() {
        PolynomialDetail(title, value_->text(), plain().c_str(), this).exec();
    });

    blockLayout->addSpacing(10);

    value_->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(value_, &QWidget::customContextMenuRequested, this,
            [this, plain](const QPoint& pos) {
        if (! known_)
            return;

        QMenu m(tr("Context menu"), value_);

        QAction copy("Copy", this);
        QAction copyPlain("Copy plain text", this);
        connect(&copy, &QAction::triggered, this, [this]() {
            QApplication::clipboard()->setText(value_->text());
        });
        connect(&copyPlain, &QAction::triggered, this, [plain]() {
            QApplication::clipboard()->setText(plain().c_str());
        });
        m.addAction(&copy);
        m.addAction(&copyPlain);

        m.exec(value_->mapToGlobal(pos));
    });
}

#endif
