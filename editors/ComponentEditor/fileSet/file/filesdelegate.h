//-----------------------------------------------------------------------------
// File: filesdelegate.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 6.6.2012
//
// Description:
// Delegate for creating editors for files.
//-----------------------------------------------------------------------------

#ifndef FILESDELEGATE_H
#define FILESDELEGATE_H

#include <editors/ComponentEditor/common/MultilineDescriptionDelegate.h>

#include <IPXACTmodels/common/Document.h>

#include <QStyledItemDelegate>

//-----------------------------------------------------------------------------
//! Delegate for creating editors for files.
//-----------------------------------------------------------------------------
class FilesDelegate : public MultilineDescriptionDelegate
{
	Q_OBJECT

public:

	//! The minimum height for the editor.
	static const int LIST_EDITOR_MIN_HEIGHT = 100;

	/*!
     *  The constructor.
	 *
	 *    @param [in] parent  Pointer to the owner of the delegate.
	 */
	FilesDelegate(Document::Revision docRevision, QObject *parent);
	
	//! The destructor.
	virtual ~FilesDelegate();

	//! No copying. No assignment.
	FilesDelegate(const FilesDelegate& other) = delete;
	FilesDelegate& operator=(const FilesDelegate& other) = delete;

	/*!
     *  Create a new editor for the given item.
	 *
	 *    @param [in] parent  Owner for the editor.
	 *    @param [in] option  Contains options for the editor.
	 *    @param [in] index   Model index identifying the item.
	 *
	 *    @return Pointer to the editor to be used to edit the item.
	 */
	virtual QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index)
        const;

	/*!
     *  Set the data for the editor.
	 *
	 *    @param [in] editor  Pointer to the editor where the data is to be set.
	 *    @param [in] index   Model index identifying the item that's data is to be set.
	 */
	virtual void setEditorData(QWidget* editor, const QModelIndex& index) const;

	/*!
     *  Save the data from the editor to the model.
	 *
	 *    @param [in] editor  Pointer to the editor that contains the data to store.
	 *    @param [in] model   Model that contains the data structure where data is to be saved to.
	 *    @param [in] index   Model index identifying the item that's data is to be saved.
	 */
	virtual void setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const;

    /*!
     *  Handle mouse events on items. A click on the file picker icon in the file path column requests a
     *  file to be browsed for the item.
     *
     *    @param [in] event   The event to handle.
     *    @param [in] model   The model containing the item.
     *    @param [in] option  Style options of the item.
     *    @param [in] index   Model index identifying the item.
     *
     *    @return True, if the event was handled, otherwise false.
     */
    bool editorEvent(QEvent* event, QAbstractItemModel* model, QStyleOptionViewItem const& option,
        QModelIndex const& index) override;

signals:

    /*!
     *  Emitted when the file picker icon of a file path cell is clicked.
     *
     *    @param [in] index   Model index of the clicked file path cell.
     */
    void browseFilePath(QModelIndex const& index);

protected:

    //! Gets the descriptions column.
    virtual int descriptionColumn() const;

private slots:

	/*!
     *  Commit the data from the sending editor and close the editor.
	 */
	void commitAndCloseEditor();

private:

    /*!
     *  Check if the given position is on the file picker icon of a file path cell.
     *
     *    @param [in] position    The position to check.
     *    @param [in] option      Style options of the item.
     *    @param [in] index       Model index identifying the item.
     *
     *    @return True, if the position is on the icon, otherwise false.
     */
    bool isOnFilePickerIcon(QPoint const& position, QStyleOptionViewItem const& option,
        QModelIndex const& index) const;

	Document::Revision revision_;
};

#endif // FILESDELEGATE_H
