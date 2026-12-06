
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

/*! \file elidedlabel.h
 *  \brief Provides a label that supports text elision.
 */

#ifndef __ELIDEDLABEL_H
#define __ELIDEDLABEL_H

#include "reginaqt.h"
#include <QFontMetrics>
#include <QWidget>

/**
 * A label whose text is elided on the right (truncated with an ellipsis)
 * if it does not fit within the widget's current size.
 *
 * Currently this class is very basic:
 *
 * - the text is always elided to the right;
 * - the text is always centred vertically, and left-aligned horizontally;
 * - the width hint is always the width of the full text;
 * - the height hint is the full height of the font, even if the text is empty;
 * - rich text is not supported at all.
 *
 * More functionality will be added if/when this becomes necessary.
 */
class ElidedLabel : public QWidget {
    private:
        QString fullText_;

    public:
        ElidedLabel(QWidget* parent = nullptr) : QWidget(parent) {
        }
        ElidedLabel(const QString& text, QWidget* parent = nullptr) :
                QWidget(parent), fullText_(text) {
        }

        const QString& text() const {
            return fullText_;
        }
        void setText(const QString& text) {
            fullText_ = text;
            update();
        }

        QSize sizeHint() const override;

    protected:
        void paintEvent(QPaintEvent* event) override;
};

#endif
