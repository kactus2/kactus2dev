//-----------------------------------------------------------------------------
// File: ObjectExportDialog.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 04.07.2017
//
// Description:
// Dialog for selecting the exported items.
//-----------------------------------------------------------------------------

#include "ObjectExportDialog.h"

#include <common/KactusUtils.h>

#include <KactusAPI/include/KactusColors.h>

#include <QLabel>
#include <QFileDialog>

//-----------------------------------------------------------------------------
// Function: ObjectExportDialog::ObjectExportDialog()
//-----------------------------------------------------------------------------
ObjectExportDialog::ObjectExportDialog(QWidget* parent, Qt::WindowFlags f):
ObjectSelectionDialog(tr("Export"), QStringLiteral(":icons/common/graphics/export.png"),
    QStringLiteral(":icons/common/graphics/arrowRight.png"), tr("Select items to be exported"), parent, f),
folderPathEditor_(QString(), this),
folderBrowseButton_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/opened-folder.png"), QString(), this),
currentPath_(QString())
{
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    disableOkButton();
    setupLayout();
    connectSignals();
}

//-----------------------------------------------------------------------------
// Function: ObjectExportDialog::~ObjectExportDialog()
//-----------------------------------------------------------------------------
ObjectExportDialog::~ObjectExportDialog()
{

}

//-----------------------------------------------------------------------------
// Function: ObjectExportDialog::connectSignals()
//-----------------------------------------------------------------------------
void ObjectExportDialog::connectSignals()
{
    ObjectSelectionDialog::connectSignals();

    connect(&folderBrowseButton_, SIGNAL(clicked()), this, SLOT(onBrowseTarget()), Qt::UniqueConnection);
    connect(&folderPathEditor_, SIGNAL(textChanged(const QString&)),
        this, SLOT(onDestinationFolderChanged(const QString&)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: ObjectExportDialog::onBrowseTarget()
//-----------------------------------------------------------------------------
void ObjectExportDialog::onBrowseTarget()
{
    QFileDialog browseDialog(this, tr("Select destination folder for export"), currentPath_);
    browseDialog.setFileMode(QFileDialog::Directory);
    if (browseDialog.exec() == QDialog::Accepted)
    {
        QStringList selectedFiles = browseDialog.selectedFiles();

        if (!selectedFiles.isEmpty())
        {
            QString selectedFolder = selectedFiles.first();
            onDestinationFolderChanged(selectedFolder);
        }
    }
}

//-----------------------------------------------------------------------------
// Function: ObjectExportDialog::onDestinationFolderChanged()
//-----------------------------------------------------------------------------
void ObjectExportDialog::onDestinationFolderChanged(const QString& newDestination)
{
    folderPathEditor_.setText(newDestination);
    currentPath_ = newDestination;

    // The editor is a mandatory field, whose text color is set by the application style sheet.
    // Palette colors are overridden by it, so the error color is set with the editor's own style sheet.
    if (QFileInfo(newDestination).isDir())
    {
        folderPathEditor_.setStyleSheet(QString());
        enableOkButton();
    }
    else
    {
        folderPathEditor_.setStyleSheet(
            QStringLiteral("QLineEdit { color: ") + KactusUtils::colorToRgbString(KactusColors::ERROR_COLOR) + QStringLiteral("; }"));
        disableOkButton();
    }
}

//-----------------------------------------------------------------------------
// Function: ObjectExportDialog::getTargetDirectory()
//-----------------------------------------------------------------------------
QString ObjectExportDialog::getTargetDirectory() const
{
    return currentPath_;
}

//-----------------------------------------------------------------------------
// Function: ObjectExportDialog::setupLayout()
//-----------------------------------------------------------------------------
void ObjectExportDialog::setupLayout()
{
    QString introLabel = tr("Export");
    QString introText = tr("Export the selected items to the destination folder. ") +
        tr(" The original files will be retained in their containing folders.\n") +
        tr("Selected files are exported to the folder of their containing component.") +
        tr(" Unselected files are given paths to their original location.");
    QWidget* introWidget = setupIntroWidget(introLabel, introText);

    QString folderToolTip(tr("The destination folder for the export."));
    QLabel* folderLabel = new QLabel(tr("Destination folder:"), this);
    folderLabel->setToolTip(folderToolTip);
    folderPathEditor_.setToolTip(folderToolTip);
    folderPathEditor_.setProperty("mandatoryField", true);
    folderBrowseButton_.setToolTip("Browse.");

    QHBoxLayout* folderBrowseLayout = new QHBoxLayout();
    folderBrowseLayout->addWidget(folderLabel);
    folderBrowseLayout->addWidget(&folderPathEditor_);
    folderBrowseLayout->addWidget(&folderBrowseButton_);

    QHBoxLayout* buttonLayout = setupButtonLayout();

    QVBoxLayout* overallLayout = new QVBoxLayout(this);
    overallLayout->addWidget(introWidget);
    overallLayout->addLayout(folderBrowseLayout, 0);
    overallLayout->addWidget(getItemView(), 1);
    overallLayout->addLayout(buttonLayout, 0);
}
