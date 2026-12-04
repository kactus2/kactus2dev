//-----------------------------------------------------------------------------
// File: ThemedComboBox.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Anton Hagqvist
// Date: 26.06.2026
//
// Description:
// Combo box with theme-aware text colors, also for mandatory fields.
//-----------------------------------------------------------------------------

#ifndef THEMEDCOMBOBOX_H
#define THEMEDCOMBOBOX_H

#include <QComboBox>
#include <QColor>

//-----------------------------------------------------------------------------
//! Combo box with theme-aware text colors, also for mandatory fields.
//!
//! Mandatory fields get their background and black text color from the application style sheet, which
//! overrides palette colors. Text colors of mandatory fields are therefore set with the combo box's own
//! style sheet.
//-----------------------------------------------------------------------------
class ThemedComboBox : public QComboBox
{
    Q_OBJECT

public:

    /*!
     *  The constructor.
     *
     *    @param [in] parent        The parent widget.
     *    @param [in] isMandatory   Whether the combo box is a mandatory field.
     */
    explicit ThemedComboBox(QWidget* parent = nullptr, bool isMandatory = false);

    //! The destructor.
    virtual ~ThemedComboBox() = default;

    //! No copying. No assignment.
    ThemedComboBox(ThemedComboBox const& other) = delete;
    ThemedComboBox& operator=(ThemedComboBox const& other) = delete;

    /*!
     *  Sets the color of the current text. On mandatory fields, the regular text color is left to the
     *  application style sheet, which keeps the text readable on the mandatory field background.
     *
     *    @param [in] color   The color to set.
     */
    void setTextColor(QColor const& color);

    /*!
     *  Shows the popup. In dark mode, the popup items of mandatory fields use the regular text color, since
     *  the popup does not have the light mandatory field background.
     */
    void showPopup() override;

    /*!
     *  Hides the popup and restores the text color of the current item.
     */
    void hidePopup() override;

private:

    //! The color of the current text.
    QColor textColor_;
};

#endif // THEMEDCOMBOBOX_H
