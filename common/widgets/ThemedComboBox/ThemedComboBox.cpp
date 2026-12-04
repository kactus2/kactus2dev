//-----------------------------------------------------------------------------
// File: ThemedComboBox.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Anton Hagqvist
// Date: 26.06.2026
//
// Description:
// Combo box with theme-aware text colors, also for mandatory fields.
//-----------------------------------------------------------------------------

#include "ThemedComboBox.h"

#include <common/KactusUtils.h>

#include <KactusAPI/include/KactusColors.h>

#include <QPalette>

//-----------------------------------------------------------------------------
// Function: ThemedComboBox::ThemedComboBox()
//-----------------------------------------------------------------------------
ThemedComboBox::ThemedComboBox(QWidget* parent, bool isMandatory) :
QComboBox(parent),
textColor_(KactusColors::REGULAR_TEXT)
{
    if (isMandatory)
    {
        setProperty("mandatoryField", true);
    }
}

//-----------------------------------------------------------------------------
// Function: ThemedComboBox::setTextColor()
//-----------------------------------------------------------------------------
void ThemedComboBox::setTextColor(QColor const& color)
{
    textColor_ = color;

    QPalette coloredPalette = palette();
    coloredPalette.setColor(QPalette::Text, color);
    setPalette(coloredPalette);

    // The application style sheet overrides the palette on mandatory fields. Regular text uses the style
    // sheet color, other colors are set with the combo box's own style sheet.
    if (property("mandatoryField") == true)
    {
        if (color == KactusColors::REGULAR_TEXT)
        {
            setStyleSheet(QString());
        }
        else
        {
            setStyleSheet(QStringLiteral("QComboBox { color: ") + KactusUtils::colorToRgbString(color) +
                QStringLiteral("; }"));
        }
    }
}

//-----------------------------------------------------------------------------
// Function: ThemedComboBox::showPopup()
//-----------------------------------------------------------------------------
void ThemedComboBox::showPopup()
{
    // Popup items follow the theme and the selected item is black. Can't be set in the style sheet of
    // setTextColor(), as it also affects the current item shown when the popup is closed.
    if (property("mandatoryField") == true && KactusUtils::darkThemeEnabled())
    {
        setStyleSheet(QStringLiteral("QComboBox { color: ") +
            KactusUtils::colorToRgbString(KactusColors::REGULAR_TEXT) +
            QStringLiteral("; selection-color: black; }"));
    }

    QComboBox::showPopup();
}

//-----------------------------------------------------------------------------
// Function: ThemedComboBox::hidePopup()
//-----------------------------------------------------------------------------
void ThemedComboBox::hidePopup()
{
    QComboBox::hidePopup();

    if (property("mandatoryField") == true && KactusUtils::darkThemeEnabled())
    {
        setTextColor(textColor_);
    }
}
