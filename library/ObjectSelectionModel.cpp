//-----------------------------------------------------------------------------
// File: ObjectSelectionModel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Anton Hagqvist
// Date: 7.12.2026
//
// Description:
// Table model for the items of an object selection dialog.
//-----------------------------------------------------------------------------

#include "ObjectSelectionModel.h"

#include "ObjectSelectionColumns.h"

#include <KactusAPI/include/KactusColors.h>

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::ObjectSelectionModel()
//-----------------------------------------------------------------------------
ObjectSelectionModel::ObjectSelectionModel(QObject* parent):
QAbstractTableModel(parent)
{

}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::rowCount()
//-----------------------------------------------------------------------------
int ObjectSelectionModel::rowCount(QModelIndex const& parent) const
{
    if (parent.isValid())
    {
        return 0;
    }

    return items_.size();
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::columnCount()
//-----------------------------------------------------------------------------
int ObjectSelectionModel::columnCount(QModelIndex const& parent) const
{
    if (parent.isValid())
    {
        return 0;
    }

    return ObjectSelectionColumns::COLUMN_COUNT;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::data()
//-----------------------------------------------------------------------------
QVariant ObjectSelectionModel::data(QModelIndex const& index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= items_.size())
    {
        return QVariant();
    }

    QSharedPointer<ObjectSelectionListItem> item = items_.at(index.row());

    if (index.column() == ObjectSelectionColumns::ITEM)
    {
        if (role == Qt::DisplayRole || role == Qt::ToolTipRole)
        {
            return item->getPath();
        }
        else if (role == Qt::DecorationRole)
        {
            return item->getIcon();
        }
        else if (role == Qt::CheckStateRole)
        {
            return item->isChecked() ? Qt::Checked : Qt::Unchecked;
        }
    }
    else if (index.column() == ObjectSelectionColumns::WARNING)
    {
        if (role == Qt::DisplayRole || role == Qt::ToolTipRole)
        {
            return item->getWarning();
        }
        else if (role == Qt::ForegroundRole)
        {
            return KactusColors::ERROR_COLOR;
        }
    }

    return QVariant();
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::headerData()
//-----------------------------------------------------------------------------
QVariant ObjectSelectionModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
    {
        return QVariant();
    }

    if (section == ObjectSelectionColumns::ITEM)
    {
        return tr("Item");
    }
    else if (section == ObjectSelectionColumns::WARNING)
    {
        return tr("Warning");
    }

    return QVariant();
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::flags()
//-----------------------------------------------------------------------------
Qt::ItemFlags ObjectSelectionModel::flags(QModelIndex const& index) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= items_.size() ||
        items_.at(index.row())->itemIsLocked())
    {
        return Qt::NoItemFlags;
    }

    // Not user checkable: the check state is toggled by clicking anywhere on the row.
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::addItem()
//-----------------------------------------------------------------------------
bool ObjectSelectionModel::addItem(QIcon const& icon, QString const& path, VLNV const& vlnv, bool locked)
{
    if (itemExists(path, vlnv))
    {
        return false;
    }

    beginInsertRows(QModelIndex(), items_.size(), items_.size());
    items_.append(QSharedPointer<ObjectSelectionListItem>(
        new ObjectSelectionListItem(icon, path, locked, vlnv)));
    endInsertRows();

    return true;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::toggleItem()
//-----------------------------------------------------------------------------
void ObjectSelectionModel::toggleItem(QModelIndex const& index)
{
    if (!index.isValid() || index.row() < 0 || index.row() >= items_.size())
    {
        return;
    }

    QSharedPointer<ObjectSelectionListItem> item = items_.at(index.row());
    if (item->itemIsLocked())
    {
        return;
    }

    item->setChecked(!item->isChecked());

    QModelIndex checkIndex = this->index(index.row(), ObjectSelectionColumns::ITEM);
    emit dataChanged(checkIndex, checkIndex, { Qt::CheckStateRole });
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::setAllChecked()
//-----------------------------------------------------------------------------
void ObjectSelectionModel::setAllChecked(bool checked)
{
    if (items_.isEmpty())
    {
        return;
    }

    for (QSharedPointer<ObjectSelectionListItem> item : items_)
    {
        if (!item->itemIsLocked())
        {
            item->setChecked(checked);
        }
    }

    emit dataChanged(index(0, ObjectSelectionColumns::ITEM),
        index(items_.size() - 1, ObjectSelectionColumns::ITEM), { Qt::CheckStateRole });
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::setItemWarning()
//-----------------------------------------------------------------------------
void ObjectSelectionModel::setItemWarning(VLNV const& vlnv, QString const& warning)
{
    for (int row = 0; row < items_.size(); ++row)
    {
        QSharedPointer<ObjectSelectionListItem> item = items_.at(row);
        if (item->getType() == ObjectSelectionListItem::VLNVOJBECT && item->getVLNV() == vlnv)
        {
            item->setWarning(warning);

            QModelIndex warningIndex = index(row, ObjectSelectionColumns::WARNING);
            emit dataChanged(warningIndex, warningIndex);
        }
    }
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::getSelectedItems()
//-----------------------------------------------------------------------------
QList<ObjectSelectionListItem*> ObjectSelectionModel::getSelectedItems() const
{
    QList<ObjectSelectionListItem*> selectedItems;

    for (QSharedPointer<ObjectSelectionListItem> const& item : items_)
    {
        if (item->isChecked())
        {
            selectedItems.append(item.data());
        }
    }

    return selectedItems;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::getItems()
//-----------------------------------------------------------------------------
QList<ObjectSelectionListItem*> ObjectSelectionModel::getItems() const
{
    QList<ObjectSelectionListItem*> allItems;

    for (QSharedPointer<ObjectSelectionListItem> const& item : items_)
    {
        allItems.append(item.data());
    }

    return allItems;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::hasWarnings()
//-----------------------------------------------------------------------------
bool ObjectSelectionModel::hasWarnings() const
{
    return std::any_of(items_.cbegin(), items_.cend(),
        [](QSharedPointer<ObjectSelectionListItem> const& item) { return !item->getWarning().isEmpty(); });
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionModel::itemExists()
//-----------------------------------------------------------------------------
bool ObjectSelectionModel::itemExists(QString const& itemPath, VLNV const& itemVLNV) const
{
    for (QSharedPointer<ObjectSelectionListItem> const& item : items_)
    {
        if (item->getPath() == itemPath && item->getVLNV() == itemVLNV)
        {
            return true;
        }
    }

    return false;
}
