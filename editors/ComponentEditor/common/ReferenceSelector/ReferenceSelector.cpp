/* 
 *  	Created on: 21.6.2012
 *      Author: Antti Kamppi
 * 		filename: memorymapselector.cpp
 *		Project: Kactus2
 */

#include "ReferenceSelector.h"

#include <KactusAPI/include/KactusColors.h>

#include <QPalette>
#include <QEvent>

//-----------------------------------------------------------------------------
// Function: ReferenceSelector::ReferenceSelector()
//-----------------------------------------------------------------------------
ReferenceSelector::ReferenceSelector(QWidget *parent, bool isMandatory):
ThemedComboBox(parent, isMandatory)
{
	setEditable(false);

	connect(this, SIGNAL(currentIndexChanged(int)),	this, SLOT(onIndexChange(int)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: ReferenceSelector::~ReferenceSelector()
//-----------------------------------------------------------------------------
ReferenceSelector::~ReferenceSelector()
{

}

//-----------------------------------------------------------------------------
// Function: ReferenceSelector::refresh()
//-----------------------------------------------------------------------------
void ReferenceSelector::refresh(QStringList const& itemNames)
{
	disconnect(this, SIGNAL(currentIndexChanged(int)), this, SLOT(onIndexChange(int)));

	// Remove the previous items
	clear();

	// Add an empty item and list of memory maps.
	addItem("");
	addItems(itemNames);

	connect(this, SIGNAL(currentIndexChanged(int)), this, SLOT(onIndexChange(int)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: ReferenceSelector::selectMemoryMap()
//-----------------------------------------------------------------------------
void ReferenceSelector::selectItem(QString const& itemName)
{
	disconnect(this, SIGNAL(currentIndexChanged(int)), this, SLOT(onIndexChange(int)));

	int index = findText(itemName);
    if (!itemName.isEmpty() && index == -1)
    {
        setTextColor(KactusColors::ERROR_COLOR);

        addItem(itemName);
        index = findText(itemName);

        setItemData(index, KactusColors::ERROR_COLOR, Qt::ForegroundRole);
        setItemIcon(index, QIcon(QPixmap(":/icons/common/graphics/exclamation.png")));
    }
    else if (!isEnabled())
    {
        setTextColor(KactusColors::DISABLED_TEXT);
    }
    else
    {
        setTextColor(KactusColors::REGULAR_TEXT);
    }

    setCurrentIndex(index);

	connect(this, SIGNAL(currentIndexChanged(int)),	this, SLOT(onIndexChange(int)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: ReferenceSelector::onIndexChange()
//-----------------------------------------------------------------------------
void ReferenceSelector::onIndexChange(int newIndex)
{
    if (itemIcon(newIndex).isNull())
    {
        setTextColor(KactusColors::REGULAR_TEXT);
    }
    else
    {
        setTextColor(KactusColors::ERROR_COLOR);
    }

	// find the text for the index
	QString text = itemText(newIndex);
	emit itemSelected(text);
}

//-----------------------------------------------------------------------------
// Function: ReferenceSelector::changeEvent()
//-----------------------------------------------------------------------------
void ReferenceSelector::changeEvent(QEvent *currentEvent)
{
    QComboBox::changeEvent(currentEvent);

    if (currentEvent->type() == QEvent::EnabledChange)
    {
        if (palette().color(QPalette::Text) != KactusColors::ERROR_COLOR)
        {
            if (isEnabled())
            {
                setTextColor(KactusColors::REGULAR_TEXT);
            }
            else
            {
                setTextColor(KactusColors::DISABLED_TEXT);
            }
        }
    }
}