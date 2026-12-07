//-----------------------------------------------------------------------------
// File: ObjectSelectionDialog.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 14.07.2017
//
// Description:
// Dialog for selecting the items.
//-----------------------------------------------------------------------------

#include "ObjectSelectionDialog.h"

#include "ObjectSelectionColumns.h"
#include "ObjectSelectionListItem.h"

#include <common/KactusUtils.h>

#include <QHeaderView>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QIcon>
#include <QLabel>

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::ObjectSelectionDialog()
//-----------------------------------------------------------------------------
ObjectSelectionDialog::ObjectSelectionDialog(QString const& okButtonText, QString const& iconPath,
    QString const& okIconPath, QString const& windowTitle, QWidget* parent, Qt::WindowFlags f):
QDialog(parent, f),
dialogIconPath_(iconPath),
okButton_(okButtonText, this),
cancelButton_(tr("Cancel"), this),
checkAllBox_(tr("Select/deselect all"), this),
itemModel_(this),
itemView_(this),
busDefinitionIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/bus-def.png")),
abstractionDefinition_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/abs-def.png")),
componentIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/hw-component.png")),
designIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/hw-design.png")),
designConfigurationIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/configuration.png")),
generatorChainIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/generatorChain.png")),
abstractorIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/connect.png")),
catalogIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/catalog.png")),
comDefinitionIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/new-com_definition.png")),
apiDefinitionIcon_(KactusUtils::getIconStyledToTheme(":icons/common/graphics/new-api_definition.png")),
fileIcon_(":icons/common/graphics/file.png")
{
    okButton_.setIcon(QIcon(okIconPath));
    checkAllBox_.setChecked(true);

    itemView_.setModel(&itemModel_);
    itemView_.setSelectionBehavior(QAbstractItemView::SelectRows);
    itemView_.setSelectionMode(QAbstractItemView::SingleSelection);
    itemView_.setEditTriggers(QAbstractItemView::NoEditTriggers);
    itemView_.setShowGrid(false);
    itemView_.setWordWrap(false);
    itemView_.setTextElideMode(Qt::ElideRight);
    itemView_.verticalHeader()->hide();

    // Columns are resized only by the user. Text that does not fit is elided and shown in full
    // in the tooltip.
    itemView_.horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    itemView_.horizontalHeader()->setStretchLastSection(true);
    itemView_.setColumnWidth(ObjectSelectionColumns::ITEM, sizeHint().width() / 2);

    itemView_.setColumnHidden(ObjectSelectionColumns::WARNING, true);

    setWindowTitle(windowTitle);
    connectSignals();
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::~ObjectSelectionDialog()
//-----------------------------------------------------------------------------
ObjectSelectionDialog::~ObjectSelectionDialog()
{

}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::connectSignals()
//-----------------------------------------------------------------------------
void ObjectSelectionDialog::connectSignals()
{
    connect(&okButton_, SIGNAL(clicked(bool)), this, SLOT(accept()), Qt::UniqueConnection);
    connect(&cancelButton_, SIGNAL(clicked(bool)), this, SLOT(reject()), Qt::UniqueConnection);
    connect(&checkAllBox_, SIGNAL(stateChanged(int)), this, SLOT(onCheckAllChanged(int)), Qt::UniqueConnection);
    connect(&itemView_, &QTableView::clicked,
        this, &ObjectSelectionDialog::onItemClicked, Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::sizeHint()
//-----------------------------------------------------------------------------
QSize ObjectSelectionDialog::sizeHint() const
{
	return QSize(700, 700);
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::createItem()
//-----------------------------------------------------------------------------
void ObjectSelectionDialog::createItem(const QString& path, const VLNV& vlnv, bool locked)
{
    itemModel_.addItem(getUsedIcon(vlnv), path, vlnv, locked);
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::getUsedIcon()
//-----------------------------------------------------------------------------
QIcon ObjectSelectionDialog::getUsedIcon(const VLNV& itemVLNV) const
{
    QIcon usedIcon = fileIcon_;

    if (itemVLNV.isValid())
    {
        if (itemVLNV.getType() == VLNV::BUSDEFINITION)
        {
            usedIcon = busDefinitionIcon_;
        }
        else if (itemVLNV.getType() == VLNV::ABSTRACTIONDEFINITION)
        {
            usedIcon = abstractionDefinition_;
        }
        else if (itemVLNV.getType() == VLNV::COMPONENT)
        {
            usedIcon = componentIcon_;
        }
        else if (itemVLNV.getType() == VLNV::DESIGN)
        {
            usedIcon = designIcon_;
        }
        else if (itemVLNV.getType() == VLNV::DESIGNCONFIGURATION)
        {
            usedIcon = designConfigurationIcon_;
        }
        else if (itemVLNV.getType() == VLNV::GENERATORCHAIN)
        {
            usedIcon = generatorChainIcon_;
        }
        else if (itemVLNV.getType() == VLNV::ABSTRACTOR)
        {
            usedIcon = abstractorIcon_;
        }
        else if (itemVLNV.getType() == VLNV::CATALOG)
        {
            usedIcon = catalogIcon_;
        }
        else if (itemVLNV.getType() == VLNV::COMDEFINITION)
        {
            usedIcon = comDefinitionIcon_;
        }
        else if (itemVLNV.getType() == VLNV::APIDEFINITION)
        {
            usedIcon = apiDefinitionIcon_;
        }
    }

    return usedIcon;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::onCheckAllChanged()
//-----------------------------------------------------------------------------
void ObjectSelectionDialog::onCheckAllChanged(int checkAllState)
{
    itemModel_.setAllChecked(checkAllState != Qt::Unchecked);
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::onItemClicked()
//-----------------------------------------------------------------------------
void ObjectSelectionDialog::onItemClicked(QModelIndex const& index)
{
    itemModel_.toggleItem(index);
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::getSelectedItems()
//-----------------------------------------------------------------------------
QVector<ObjectSelectionListItem*> ObjectSelectionDialog::getSelectedItems() const
{
    return itemModel_.getSelectedItems();
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::getItems()
//-----------------------------------------------------------------------------
QList<ObjectSelectionListItem*> ObjectSelectionDialog::getItems() const
{
    return itemModel_.getItems();
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::setItemWarning()
//-----------------------------------------------------------------------------
void ObjectSelectionDialog::setItemWarning(VLNV const& vlnv, QString const& warning)
{
    itemModel_.setItemWarning(vlnv, warning);
    itemView_.setColumnHidden(ObjectSelectionColumns::WARNING, !itemModel_.hasWarnings());
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::enableOkButton()
//-----------------------------------------------------------------------------
void ObjectSelectionDialog::enableOkButton()
{
    okButton_.setEnabled(true);
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::disableOkButton()
//-----------------------------------------------------------------------------
void ObjectSelectionDialog::disableOkButton()
{
    okButton_.setEnabled(false);
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::setupIntroWidget()
//-----------------------------------------------------------------------------
QWidget* ObjectSelectionDialog::setupIntroWidget(QString const& introName, QString const& introText) const
{
    QLabel* introLabel = new QLabel(introName);
    QLabel* introTextLabel = new QLabel(introText);
    QFont introFont = introLabel->font();
    introFont.setBold(true);
    introLabel->setFont(introFont);

    QLabel* iconLabel = new QLabel();
    iconLabel->setPixmap(QPixmap(dialogIconPath_));

    QVBoxLayout* introTextLayout = new QVBoxLayout();
    introTextLayout->addWidget(introLabel);
    introTextLayout->addWidget(introTextLabel);

    QHBoxLayout* mainIntroLayout = new QHBoxLayout();
    mainIntroLayout->addLayout(introTextLayout, 1);
    mainIntroLayout->addWidget(iconLabel);

    QWidget* introWidget = new QWidget();
    introWidget->setLayout(mainIntroLayout);

    return introWidget;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::setupButtonLayout()
//-----------------------------------------------------------------------------
QHBoxLayout* ObjectSelectionDialog::setupButtonLayout()
{
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(&checkAllBox_, 0, Qt::AlignLeft);
    buttonLayout->addStretch();
    buttonLayout->addWidget(&okButton_, 0, Qt::AlignRight);
    buttonLayout->addWidget(&cancelButton_, 0, Qt::AlignRight);

    return buttonLayout;
}

//-----------------------------------------------------------------------------
// Function: ObjectSelectionDialog::getItemView()
//-----------------------------------------------------------------------------
QTableView* ObjectSelectionDialog::getItemView()
{
    return &itemView_;
}
