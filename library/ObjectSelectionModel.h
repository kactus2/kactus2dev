//-----------------------------------------------------------------------------
// File: ObjectSelectionModel.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Anton Hagqvist
// Date: 7.12.2026
//
// Description:
// Table model for the items of an object selection dialog.
//-----------------------------------------------------------------------------

#ifndef OBJECTSELECTIONMODEL_H
#define OBJECTSELECTIONMODEL_H

#include "ObjectSelectionListItem.h"

#include <IPXACTmodels/common/VLNV.h>

#include <QAbstractTableModel>
#include <QList>
#include <QSharedPointer>

//-----------------------------------------------------------------------------
//! Table model for the items of an object selection dialog.
//-----------------------------------------------------------------------------
class ObjectSelectionModel : public QAbstractTableModel
{
    Q_OBJECT

public:

    /*!
     *  The constructor.
     *
     *    @param [in] parent  The parent object.
     */
    explicit ObjectSelectionModel(QObject* parent = nullptr);

    //! The destructor.
    ~ObjectSelectionModel() override = default;

    //! No copying. No assignment.
    ObjectSelectionModel(const ObjectSelectionModel& other) = delete;
    ObjectSelectionModel& operator=(const ObjectSelectionModel& other) = delete;

    /*!
     *  Get the number of rows in the model.
     *
     *    @param [in] parent  Model index of the parent of the item. Must be invalid for a table model.
     *
     *    @return The number of items.
     */
    int rowCount(QModelIndex const& parent = QModelIndex()) const override;

    /*!
     *  Get the number of columns in the model.
     *
     *    @param [in] parent  Model index of the parent of the item. Must be invalid for a table model.
     *
     *    @return The number of columns.
     */
    int columnCount(QModelIndex const& parent = QModelIndex()) const override;

    /*!
     *  Get the data for the specified item for the specified role.
     *
     *    @param [in] index   Identifies the item that's data is wanted.
     *    @param [in] role    Specifies what kind of data is wanted.
     *
     *    @return The data for the given index and role.
     */
    QVariant data(QModelIndex const& index, int role = Qt::DisplayRole) const override;

    /*!
     *  Get the data for the headers.
     *
     *    @param [in] section     The column or row that's header is wanted.
     *    @param [in] orientation Orientation of the header.
     *    @param [in] role        The role of the data.
     *
     *    @return The header data for the given section.
     */
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    /*!
     *  Get the item flags of the given index.
     *
     *    @param [in] index   The index of the item.
     *
     *    @return The item flags.
     */
    Qt::ItemFlags flags(QModelIndex const& index) const override;

    /*!
     *  Add a new item to the model, unless an item with the same path and VLNV already exists.
     *
     *    @param [in] icon    Icon of the item.
     *    @param [in] path    Location path of the item file.
     *    @param [in] vlnv    VLNV of the item.
     *    @param [in] locked  If true, the item stays checked and cannot be toggled.
     *
     *    @return True, if the item was added, false if it already existed.
     */
    bool addItem(QIcon const& icon, QString const& path, VLNV const& vlnv, bool locked);

    /*!
     *  Toggle the check state of the item on the given row. Locked items are not changed.
     *
     *    @param [in] index   Any index on the row of the item.
     */
    void toggleItem(QModelIndex const& index);

    /*!
     *  Set the check state of all items that are not locked.
     *
     *    @param [in] checked     The new check state.
     */
    void setAllChecked(bool checked);

    /*!
     *  Set the warning shown for the item with the given VLNV.
     *
     *    @param [in] vlnv        VLNV of the item.
     *    @param [in] warning     The warning text. An empty text clears the warning.
     */
    void setItemWarning(VLNV const& vlnv, QString const& warning);

    /*!
     *  Get the checked items.
     *
     *    @return The checked items. The model keeps the ownership of the items.
     */
    QList<ObjectSelectionListItem*> getSelectedItems() const;

    /*!
     *  Get all the items.
     *
     *    @return All the items. The model keeps the ownership of the items.
     */
    QList<ObjectSelectionListItem*> getItems() const;

    /*!
     *  Check if any item has a warning.
     *
     *    @return True, if at least one item has a warning, false otherwise.
     */
    bool hasWarnings() const;

private:

    /*!
     *  Check if an item exists in the model.
     *
     *    @param [in] itemPath    Path of the item.
     *    @param [in] itemVLNV    VLNV of the item.
     *
     *    @return True, if the item exists, false otherwise.
     */
    bool itemExists(QString const& itemPath, VLNV const& itemVLNV) const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The items of the model.
    QList<QSharedPointer<ObjectSelectionListItem> > items_;
};

#endif // OBJECTSELECTIONMODEL_H
