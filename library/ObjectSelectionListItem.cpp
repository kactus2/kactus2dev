//-----------------------------------------------------------------------------
// File: ObjectSelectionListItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 07.07.2017
//
// Description:
// List item for VLNVs and files.
//-----------------------------------------------------------------------------

#include "ObjectSelectionListItem.h"

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::ObjectSelectionListItem()
//-----------------------------------------------------------------------------
ObjectSelectionListItem::ObjectSelectionListItem(QIcon const& itemIcon, QString const& itemPath,
    bool isLocked, VLNV const& vlnv):
itemVlnv_(vlnv),
itemPath_(itemPath),
icon_(itemIcon),
type_(VLNVOJBECT),
locked_(isLocked)
{
    if (!vlnv.isValid())
    {
        type_ = ObjectSelectionListItem::FILE;
    }
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::getVLNV()
//-----------------------------------------------------------------------------
VLNV ObjectSelectionListItem::getVLNV() const
{
    return itemVlnv_;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::getPath()
//-----------------------------------------------------------------------------
QString ObjectSelectionListItem::getPath() const
{
    return itemPath_;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::getType()
//-----------------------------------------------------------------------------
ObjectSelectionListItem::ItemType ObjectSelectionListItem::getType() const
{
    return type_;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::itemIsLocked()
//-----------------------------------------------------------------------------
bool ObjectSelectionListItem::itemIsLocked() const
{
    return locked_;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::getIcon()
//-----------------------------------------------------------------------------
QIcon ObjectSelectionListItem::getIcon() const
{
    return icon_;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::isChecked()
//-----------------------------------------------------------------------------
bool ObjectSelectionListItem::isChecked() const
{
    return checked_;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::setChecked()
//-----------------------------------------------------------------------------
void ObjectSelectionListItem::setChecked(bool checked)
{
    checked_ = checked;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::getWarning()
//-----------------------------------------------------------------------------
QString ObjectSelectionListItem::getWarning() const
{
    return warning_;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionListItem::setWarning()
//-----------------------------------------------------------------------------
void ObjectSelectionListItem::setWarning(QString const& warning)
{
    warning_ = warning;
}
