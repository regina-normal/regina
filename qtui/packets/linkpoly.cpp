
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
#include "link/link.h"
#include "maths/laurent.h"

// UI includes:
#include "linkpoly.h"
#include "reginamain.h"

#include <QDialogButtonBox>
#include <QRadioButton>
#include <QTextEdit>
#include <QToolTip>
#include <QWhatsThis>

#define MAX_LINK_AUTO_POLYNOMIALS 6

using regina::Algorithm;
using regina::Link;
using regina::Packet;
using regina::ProgressTracker;

// If we ever want to make this non-modal:
// - remove setModal(true);
// - in the code that opens it: change exec() to show(), leave the pointer
//   dangling, and use setAttribute(Qt::WA_DeleteOnClose) to ensure it
//   destroys properly;
// - ensure that the polynomials get updated (or removed entirely) when the
//   link changes;
// - ensure that we only have one window open at a time for each polynomial.

PolynomialDetail::PolynomialDetail(const QString& polynomialName,
        const QString& value, const QString& plainValue, QWidget* parent) :
        QDialog(parent, Qt::Dialog), text_(value), plainText_(plainValue) {
    setWindowTitle(polynomialName);
    setModal(true);
    auto* layout = new QVBoxLayout(this);

    auto* text = new QTextEdit();
    text->setPlainText(text_);
    text->setReadOnly(true);
    layout->addWidget(text, 1);

    auto* box = new QDialogButtonBox();
    copy_ = box->addButton(tr("Copy"), QDialogButtonBox::ActionRole);
    copyPlain_ = box->addButton(tr("Copy Plain"), QDialogButtonBox::ActionRole);
    close_ = box->addButton(tr("Close"), QDialogButtonBox::AcceptRole);
    layout->addWidget(box);

    copy_->setShortcut(QKeySequence::Copy);
    close_->setShortcut(QKeySequence::Close);

    connect(box, &QDialogButtonBox::clicked, this, &PolynomialDetail::clicked);
}

void PolynomialDetail::clicked(QAbstractButton* src) {
    if (src == close_)
        reject();
    else if (src == copy_)
        QApplication::clipboard()->setText(text_);
    else if (src == copyPlain_)
        QApplication::clipboard()->setText(plainText_);
}

LinkPolynomialUI::LinkPolynomialUI(regina::PacketOf<regina::Link>* packet,
        PacketTabbedUI* useParentUI) :
        PacketViewerTab(useParentUI), link(packet) {
    ui = new QWidget();
    QBoxLayout* layout = new QVBoxLayout(ui);

    alexander = new LinkPolynomial(this,
        tr("Alexander"),
        tr("Alexander Polynomial"),
        tr("Calculate the Alexander polynomial"),
        tr("The Alexander polynomial of this link.<p>"
            "At present, Regina only computes Alexander polynomials for "
            "knots, not multiple-component links."),
        tr("<qt>Calculate the Alexander polynomial of this link.<p>"
            "<b>Warning:</b> This calculation is polynomial time, but it may "
            "still be a little slow for larger links (which is why the "
            "Alexander polynomial is not always computed automatically).</qt>"),
        [this]() { link->alexander(); },
        [this]() { return link->alexander().str(Link::alexanderVar); },
        LinkPolynomial::Decorations<0>());
    layout->addWidget(alexander);

    jones = new LinkPolynomial(this,
        tr("Jones"),
        tr("Jones Polynomial"),
        tr("Calculate the Jones polynomial"),
        tr("The Jones polynomial of this link."),
        tr("<qt>Calculate the Jones polynomial of this link.<p>"
            "<b>Warning:</b> This calculation may be slow for "
            "larger links (which is why the Jones polynomial is not "
            "always computed automatically).</qt>"),
        [this](ProgressTracker* t) {
            link->jones(Algorithm::Default, ReginaPrefSet::threads(), t);
        },
        [this]() { return jonesPlain(); },
        LinkPolynomial::Decorations<0>());
    layout->addWidget(jones);

    btnAZ = new QRadioButton(ui);
    btnAZ->setToolTip(tr("Present the HOMFLY-PT polynomial "
        "using the variant in variables (α, <i>z</i>)."));
    btnAZ->setWhatsThis(tr("Presents the HOMFLY-PT polynomial "
        "using the variant in variables (α, <i>z</i>).<p>"
        "There are two tightly related variants of the HOMFLY-PT polynomial: "
        "one as a Laurent polynomial in the variables (α, <i>z</i>), and "
        "one as a Laurent polynomial in the variables (<i>l</i>, <i>m</i>).  "
        "These buttons allow you to switch between these two variants."));

    btnLM = new QRadioButton(ui);
    btnLM->setToolTip(tr("Present the HOMFLY-PT polynomial "
        "using the variant in variables (<i>l</i>, <i>m</i>)."));
    btnLM->setWhatsThis(tr("Presents the HOMFLY-PT polynomial "
        "using the variant in variables (<i>l</i>, <i>m</i>).<p>"
        "There are two tightly related variants of the HOMFLY-PT polynomial: "
        "one as a Laurent polynomial in the variables (α, <i>z</i>), and "
        "one as a Laurent polynomial in the variables (<i>l</i>, <i>m</i>).  "
        "These buttons allow you to switch between these two variants."));

    homfly = new LinkPolynomial(this,
        tr("HOMFLY-PT"),
        tr("HOMFLY-PT Polynomial"),
        tr("Calculate the HOMFLY-PT polynomial"),
        tr("The HOMFLY-PT polynomial of this link.<p>"
            "There are two tightly related variants of this polynomial: "
            "one as a Laurent polynomial in the variables (α, <i>z</i>), and "
            "one as a Laurent polynomial in the variables (<i>l</i>, <i>m</i>).  "
            "You can switch between these two variants using the buttons "
            "provided."),
        tr("<qt>Calculate the HOMFLY-PT polynomial of this link.<p>"
            "<b>Warning:</b> This calculation may be slow for "
            "larger links (which is why the HOMFLY-PT polynomial is not "
            "always computed automatically).</qt>"),
        [this](ProgressTracker* t) { link->homfly(Algorithm::Default, t); },
        [this]() {
            if (! btnLM->isChecked())
                return link->homflyAZ().str("a", "z");
            else
                return link->homflyLM().str("l", "m");
        },
        LinkPolynomial::Decorations<2>{btnAZ, btnLM});
    layout->addWidget(homfly);

    if (ReginaPrefSet::global().linkHomflyType ==
            ReginaPrefSet::HomflyStyle::LM)
        btnLM->setChecked(true);
    else
        btnAZ->setChecked(true);

    connect(btnAZ, &QRadioButton::toggled, this,
        &LinkPolynomialUI::homflyTypeChanged);
    connect(btnLM, &QRadioButton::toggled, this,
        &LinkPolynomialUI::homflyTypeChanged);

    theta = new LinkPolynomial(this,
        tr("Theta"),
        tr("Theta Polynomial"),
        tr("Calculate the θ polynomial"),
        tr("The θ polynomial of this link.<p>"
            "The θ polynomial (due to Bar-Natan and van der Veen) is a "
            "Laurent polynomial in the variables (<i>T</i>₁, <i>T</i>₂).  "
            "Regina only computes θ polynomials for knots, not "
            "multiple-component links."),
        tr("<qt>Calculate the θ polynomial of this link.<p>"
            "<b>Warning:</b> This calculation is polynomial time, but it may "
            "still be a little slow for larger links (which is why the "
            "θ polynomial is not always computed automatically).</qt>"),
        [this]() { link->theta(); },
        [this]() { return link->theta().str("T1", "T2"); },
        LinkPolynomial::Decorations<0>());
    layout->addWidget(theta);

    bracket = new LinkPolynomial(this,
        tr("Kauffman bracket"),
        tr("Kauffman Bracket"),
        tr("Calculate the Kauffman bracket"),
        tr("The Kauffman bracket polynomial of this link."),
        tr("<qt>Calculate the Kauffman bracket of this link.<p>"
            "<b>Warning:</b> This calculation may be slow for "
            "larger links (which is why the Kauffman bracket is not "
            "always computed automatically).</qt>"),
        [this](ProgressTracker* t) {
            link->jones(Algorithm::Default, ReginaPrefSet::threads(), t);
        },
        [this]() { return link->bracket().str(Link::bracketVar); },
        LinkPolynomial::Decorations<0>());
    layout->addWidget(bracket);

    affineIndex = new LinkPolynomial(this,
        tr("Affine index"),
        tr("Affine Index Polynomial"),
        tr("The affine index polynomial of this virtual link.<p>"
            "At present, Regina only computes affine index polynomials for "
            "knots, not multiple-component links."),
        [this]() { return link->affineIndex().str(Link::affineIndexVar); });
    layout->addWidget(affineIndex);

    arrow = new LinkPolynomial(this,
        tr("Arrow"),
        tr("Arrow Polynomial"),
        tr("Calculate the arrow polynomial"),
        tr("The arrow polynomial of this virtual link."),
        tr("<qt>Calculate the arrow polynomial of this link.<p>"
            "<b>Warning:</b> This calculation may be slow for "
            "larger links (which is why the arrow polynomial is not "
            "always computed automatically).</qt>"),
        [this](ProgressTracker* t) {
            link->arrow(Algorithm::Default, ReginaPrefSet::threads(), t);
        },
        [this]() { return link->arrow().str(); },
        LinkPolynomial::Decorations<0>());
    layout->addWidget(arrow);

    layout->addStretch(1);

    updateLabels();

    connect(&ReginaPrefSet::global(), &ReginaPrefSet::preferencesChanged,
        this, &LinkPolynomialUI::updatePreferences);
}

regina::Packet* LinkPolynomialUI::getPacket() {
    return link;
}

QWidget* LinkPolynomialUI::getInterface() {
    return ui;
}

void LinkPolynomialUI::refresh() {
    bool unicode = ReginaPrefSet::global().displayUnicode;

    if (! link->isClassical())
        alexander->hide();
    else if (link->isEmpty())
        alexander->setUnavailable("empty links");
    else if (link->countComponents() > 1)
        alexander->setUnavailable("multiple-component links");
    else if (link->knowsAlexander() ||
            link->size() <= MAX_LINK_AUTO_POLYNOMIALS)
        alexander->set(link->alexander(), unicode, Link::alexanderVar);
    else
        alexander->setUnknown();

    if (link->knowsJones() || link->size() <= MAX_LINK_AUTO_POLYNOMIALS) {
        auto poly = link->jones();

        // Currently this is a polynomial in \sqrt{t}.
        // Try to express it as a polynomial in t.
        try {
            poly.scaleDown(2);
            jones->set(poly, unicode, "t");
        } catch (const regina::FailedPrecondition&) {
            jones->set(poly, unicode, regina::Link::jonesVar, "sqrt_t");
        }
    } else {
        jones->setUnknown();
    }

    if (! link->isClassical()) {
        homfly->hide();
    } else {
        if (link->knowsHomfly() || link->size() <= MAX_LINK_AUTO_POLYNOMIALS) {
            if (btnLM->isChecked())
                homfly->set(link->homflyLM(), unicode,
                    regina::Link::homflyLMVarX, regina::Link::homflyLMVarY,
                    "l", "m");
            else
                homfly->set(link->homflyAZ(), unicode,
                    regina::Link::homflyAZVarX, regina::Link::homflyAZVarY,
                    "a", "z");
        } else
            homfly->setUnknown();
    }

    if (! link->isClassical())
        theta->hide();
    else if (link->isEmpty())
        theta->setUnavailable("empty links");
    else if (link->countComponents() > 1)
        theta->setUnavailable("multiple-component links");
    else if (link->knowsTheta() ||
            link->size() <= MAX_LINK_AUTO_POLYNOMIALS)
        theta->set(link->theta(), unicode,
            Link::thetaVarX, Link::thetaVarY, "T1", "T2");
    else
        theta->setUnknown();

    if (link->knowsBracket() || link->size() <= MAX_LINK_AUTO_POLYNOMIALS)
        bracket->set(link->bracket(), unicode, Link::bracketVar);
    else
        bracket->setUnknown();

    if (link->isClassical())
        affineIndex->hide();
    else if (link->isEmpty())
        affineIndex->setUnavailable("empty links");
    else if (link->countComponents() > 1)
        affineIndex->setUnavailable("multiple-component links");
    else
        affineIndex->set(link->affineIndex(), unicode, Link::affineIndexVar);

    if (link->isClassical())
        arrow->hide();
    else if (link->knowsArrow() || link->size() <= MAX_LINK_AUTO_POLYNOMIALS)
        arrow->set(link->arrow(), unicode);
    else
        arrow->setUnknown();
}

std::string LinkPolynomialUI::jonesPlain() {
    const auto& polySqrtT = link->jones();
    if (polySqrtT.isZero() || polySqrtT.minExp() % 2 == 0) {
        // We can express this as a polynomial in t.
        regina::Laurent<regina::Integer> scaled(polySqrtT);
        scaled.scaleDown(2);
        return scaled.str("t");
    } else {
        // Keep it as a polynomial in sqrt(t).
        return polySqrtT.str("sqrt_t");
    }
}

void LinkPolynomialUI::homflyTypeChanged(bool checked) {
    if (checked) {
        ReginaPrefSet::global().linkHomflyType = (btnLM->isChecked() ?
            ReginaPrefSet::HomflyStyle::LM : ReginaPrefSet::HomflyStyle::AZ);
        refresh();
    }
}

void LinkPolynomialUI::updatePreferences() {
    updateLabels();
    refresh();
}

void LinkPolynomialUI::updateLabels() {
    if (ReginaPrefSet::global().displayUnicode) {
        btnAZ->setText(tr("(α, z)"));
        btnLM->setText(tr("(𝓁, m)"));
    } else {
        btnAZ->setText(tr("(a, z)"));
        btnLM->setText(tr("(l, m)"));
    }
}

