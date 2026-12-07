//-----------------------------------------------------------------------------
// File: ObjectRemoveDialog.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 08.08.2011
//
// Description:
// Dialog for selecting items to be removed.
//-----------------------------------------------------------------------------

#include "objectremovedialog.h"

#include "ObjectSelectionListItem.h"

#include <QMessageBox>
#include <QStringList>

//-----------------------------------------------------------------------------
// Function: objectremovedialog::ObjectRemoveDialog()
//-----------------------------------------------------------------------------
ObjectRemoveDialog::ObjectRemoveDialog(QWidget *parent, Qt::WindowFlags f):
ObjectSelectionDialog(tr("Delete"), QStringLiteral(":icons/common/graphics/delete.png"),
    QStringLiteral(":icons/common/graphics/cross.png"), tr("Select items to delete"), parent, f)
{
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    setupLayout();
}

//-----------------------------------------------------------------------------
// Function: objectremovedialog::~ObjectRemoveDialog()
//-----------------------------------------------------------------------------
ObjectRemoveDialog::~ObjectRemoveDialog()
{

}

//-----------------------------------------------------------------------------
// Function: objectremovedialog::accept()
//-----------------------------------------------------------------------------
void ObjectRemoveDialog::accept()
{
    QStringList itemsWithWarnings;
    for (ObjectSelectionListItem const* item : getSelectedItems())
    {
        if (item->getWarning().isEmpty() == false)
        {
            itemsWithWarnings.append(item->getPath() + QStringLiteral(": ") + item->getWarning());
        }
    }

    if (itemsWithWarnings.isEmpty() == false)
    {
        QMessageBox confirmBox(QMessageBox::Warning, tr("Confirm delete"),
            tr("Some of the selected items are referenced by other documents. Deleting them will leave "
                "those references broken.\n\nDelete the selected items anyway?"),
            QMessageBox::Yes | QMessageBox::No, this);
        confirmBox.setDefaultButton(QMessageBox::No);
        confirmBox.setDetailedText(itemsWithWarnings.join(QStringLiteral("\n")));

        if (confirmBox.exec() != QMessageBox::Yes)
        {
            return;
        }
    }

    ObjectSelectionDialog::accept();
}

//-----------------------------------------------------------------------------
// Function: objectremovedialog::setupLayout()
//-----------------------------------------------------------------------------
void ObjectRemoveDialog::setupLayout()
{
    QString introLabel = tr("Delete");
    QString introText = tr("Delete the selected items. The items will be removed from the library and the hard drive.");
    QWidget* introWidget = setupIntroWidget(introLabel, introText);

    QVBoxLayout* overallLayout = new QVBoxLayout(this);
    overallLayout->addWidget(introWidget);
    overallLayout->addWidget(getItemView(), 1);
    overallLayout->addLayout(setupButtonLayout());
}
