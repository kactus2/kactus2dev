//-----------------------------------------------------------------------------
// File: ObjectSelectionDialog.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 14.07.2017
//
// Description:
// Dialog for selecting the items.
//-----------------------------------------------------------------------------

#ifndef OBJECTSELECTIONDIALOG_H
#define OBJECTSELECTIONDIALOG_H

#include "ObjectSelectionModel.h"

#include <IPXACTmodels/common/VLNV.h>

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QSize>
#include <QCheckBox>
#include <QTableView>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

class ObjectSelectionListItem;

//-----------------------------------------------------------------------------
//! Dialog for selecting the items.
//-----------------------------------------------------------------------------
class ObjectSelectionDialog : public QDialog
{
    Q_OBJECT

public:

    /*!
	 *  The Constructor.
	 *
     *    @param [in] okButtonText    QString containing the text for the ok button.
     *    @param [in] iconPath        Path to the icon used by the selection dialog.
     *    @param [in] okIconPath      Path to the icon used by the ok button.
     *    @param [in] windowTitle     Window title of the selection dialog.
	 *    @param [in] parent          The parent widget.
	 *    @param [in] f               Widget flags for the dialog.
	 */
    ObjectSelectionDialog(QString const& okButtonText, QString const& iconPath, QString const& okIconPath,
        QString const& windowTitle, QWidget* parent = 0, Qt::WindowFlags f = Qt::WindowFlags());

    /*!
	 *  The destructor.
	 */
    virtual ~ObjectSelectionDialog();

    /*!
     *  Create an item for the dialog.
     *
     *    @param [in] path    Location path of the item file.
     *    @param [in] vlnv    VLNV of the item.
     *    @param [in] locked  Value for separating exportable items.
     */
    void createItem(const QString& path, const VLNV& vlnv = VLNV(), bool locked = false);

	/*!
     *  Get the size hint of this dialog.
	 *
     *    @return QSize contains the desired size for this dialog.
     */
	virtual QSize sizeHint() const;

    /*!
     *  Get the items to be exported.
     *
     *    @return A list of items to be exported.
     */
    QVector<ObjectSelectionListItem*> getSelectedItems() const;

    /*!
     *  Get all the items in the dialog, checked or not.
     *
     *    @return All the items. The dialog keeps the ownership of the items.
     */
    QList<ObjectSelectionListItem*> getItems() const;

    /*!
     *  Set the warning shown for the item with the given VLNV. The warning column is shown only when
     *  at least one item has a warning.
     *
     *    @param [in] vlnv        VLNV of the item.
     *    @param [in] warning     The warning text. An empty text clears the warning.
     */
    void setItemWarning(VLNV const& vlnv, QString const& warning);

private slots:

    /*!
     *  Handles the selection of all the items in the list.
     *
     *    @param [in] checkAllState   The new state of the items.
     */
    void onCheckAllChanged(int checkAllState);

    /*!
     *  Toggles the check state of the clicked item.
     *
     *    @param [in] index   Index of the clicked item.
     */
    void onItemClicked(QModelIndex const& index);

protected:

    /*!
     *  Connect the signals.
     */
    virtual void connectSignals();

    /*!
     *  Enable the ok button.
     */
    void enableOkButton();

    /*!
     *  Disable the ok button.
     */
    void disableOkButton();

    /*!
     *  Construct the intro labels for the dialog.
     *
     *    @param [in] introName   Name of the introduction.
     *    @param [in] introText   Text explaining the use of this selection dialog.
     *
     *    @return QWidget containing the information of the selection dialog.
     */
    QWidget* setupIntroWidget(QString const& introName, QString const& introText) const;

    /*!
     *  Setup the layout for the buttons used in the selection dialog.
     *
     *    @return The layout containing the dialog buttons.
     */
    QHBoxLayout* setupButtonLayout();

    /*!
     *  Get the view containing the selectable items.
     *
     *    @return The view containing the selectable items.
     */
    QTableView* getItemView();
    
    /*!
     *  Setup the dialog layout.
     */
    virtual void setupLayout() = 0;

private:

	//! No copying. No assignment.
    ObjectSelectionDialog(const ObjectSelectionDialog& other);
    ObjectSelectionDialog& operator=(const ObjectSelectionDialog& other);

    /*!
     *  Get the icon used by the selected item VLNV.
     *
     *    @param [in] itemVLNV    VLNV of the selected item.
     *
     *    @return Icon corresponding to the selected VLNV.
     */
    QIcon getUsedIcon(const VLNV& itemVLNV) const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! Path to the icon used by the selection dialog.
    QString dialogIconPath_;

	//! Ok button to accept the dialog.
	QPushButton okButton_;

	//! Cancel button to reject the dialog.
	QPushButton cancelButton_;

	//! Check box to select/deselect all items.
    QCheckBox checkAllBox_;

    //! Model containing the items of the selection dialog.
    ObjectSelectionModel itemModel_;

    //! View showing the items of the selection dialog.
    QTableView itemView_;

    //! Icon used by bus definitions.
    QIcon busDefinitionIcon_;

    //! Icon used by abstraction definitions.
    QIcon abstractionDefinition_;

    //! Icon used by components.
    QIcon componentIcon_;

    //! Icon used by designs.
    QIcon designIcon_;

    //! Icon used by design configurations.
    QIcon designConfigurationIcon_;

    //! Icon used by generator chains.
    QIcon generatorChainIcon_;

    //! Icon used by abstractors.
    QIcon abstractorIcon_;

    //! Icon used by catalogues.
    QIcon catalogIcon_;

    //! Icon used by COM definitions.
    QIcon comDefinitionIcon_;

    //! Icon used by API definitions.
    QIcon apiDefinitionIcon_;

    //! Icon used by files.
    QIcon fileIcon_;
};

#endif // OBJECTEXPORTDIALOG_H
