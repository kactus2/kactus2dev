//-----------------------------------------------------------------------------
// File: ObjectSelectionListItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 07.07.2017
//
// Description:
// List item for VLNVs and files.
//-----------------------------------------------------------------------------

#ifndef OBJECTSELECTIONLISTITEM_H
#define OBJECTSELECTIONLISTITEM_H

#include <IPXACTmodels/common/VLNV.h>

#include <QIcon>
#include <QString>

//-----------------------------------------------------------------------------
//! List item for VLNVs and files.
//-----------------------------------------------------------------------------
class ObjectSelectionListItem
{

public:

    //! Type of the item.
    enum ItemType
    {
        VLNVOJBECT = 0,     // VLNV object item.
        FILE                // file item.
    };

	/*!
     *  The constructor.
	 *
     *    @param [in] itemIcon    Icon used by the item.
     *    @param [in] itemPath    File path of the item.
     *    @param [in] isLocked    The lock status of the item.
     *    @param [in] vlnv        VLNV associated with the item.
	 *
     */
    ObjectSelectionListItem(QIcon const& itemIcon, QString const& itemPath, bool isLocked,
        VLNV const& vlnv = VLNV());

	//! The destructor.
    ~ObjectSelectionListItem() = default;

    //! No copying. No assignment.
    ObjectSelectionListItem(const ObjectSelectionListItem& other) = delete;
    ObjectSelectionListItem& operator=(const ObjectSelectionListItem& other) = delete;

    /*!
     *  Get the VLNV associated with the item.
     *
     *    @return The VLNV of the item.
     */
    VLNV getVLNV() const;

    /*!
     *  Get the file path of the item.
     *
     *    @return The file path of the item.
     */
    QString getPath() const;

    /*!
     *  Get the item type.
     *
     *    @return The type of the item.
     */
    ObjectSelectionListItem::ItemType getType() const;

    /*!
     *  Check if the item is locked.
     *
     *    @return True, if the item is locked, false otherwise.
     */
    bool itemIsLocked() const;

    /*!
     *  Get the icon of the item.
     *
     *    @return The icon used by the item.
     */
    QIcon getIcon() const;

    /*!
     *  Check if the item is checked.
     *
     *    @return True, if the item is checked, false otherwise.
     */
    bool isChecked() const;

    /*!
     *  Set the check state of the item.
     *
     *    @param [in] checked     The new check state.
     */
    void setChecked(bool checked);

    /*!
     *  Get the warning shown for the item.
     *
     *    @return The warning text, or an empty string if there is no warning.
     */
    QString getWarning() const;

    /*!
     *  Set the warning shown for the item.
     *
     *    @param [in] warning     The new warning text.
     */
    void setWarning(QString const& warning);

private:

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! VLNV associated with the item.
    VLNV itemVlnv_;

    //! File path of the item.
    QString itemPath_;

    //! Icon of the item.
    QIcon icon_;

    //! Type of the item.
    ObjectSelectionListItem::ItemType type_;

    //! Lock status of the item.
    bool locked_;

    //! Check status of the item.
    bool checked_ = true;

    //! Warning shown for the item.
    QString warning_;
};

#endif // OBJECTSELECTIONLISTITEM_H
