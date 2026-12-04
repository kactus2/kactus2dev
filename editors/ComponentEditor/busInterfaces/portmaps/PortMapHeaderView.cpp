//-----------------------------------------------------------------------------
// File: PortMapHeaderView.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 08.06.2016
//
// Description:
// Header view for port map editor.
//-----------------------------------------------------------------------------

#include "PortMapHeaderView.h"

#include <editors/ComponentEditor/busInterfaces/portmaps/PortMapsColumns.h>

#include <KactusAPI/include/KactusColors.h>

#include <QPainter>

//-----------------------------------------------------------------------------
// Function: PortMapHeaderView::PortMapHeaderView()
//-----------------------------------------------------------------------------
PortMapHeaderView::PortMapHeaderView(Qt::Orientation orientation, QWidget* parent):
QHeaderView(orientation, parent)
{

}

//-----------------------------------------------------------------------------
// Function: PortMapHeaderView::~PortMapHeaderView()
//-----------------------------------------------------------------------------
PortMapHeaderView::~PortMapHeaderView()
{

}

//-----------------------------------------------------------------------------
// Function: PortMapHeaderView::paintSection()
//-----------------------------------------------------------------------------
void PortMapHeaderView::paintSection(QPainter *painter, const QRect &rect, int logicalIndex) const
{
    painter->save();
    QHeaderView::paintSection(painter, rect, logicalIndex);
    painter->restore();

    if (logicalIndex == PortMapsColumns::LOGICAL_PRESENCE || logicalIndex == PortMapsColumns::ISINFORMATIVE)
    {
        QPen oldPen = painter->pen();
        QPen newPen(KactusColors::TABLE_GRIDLINE);
        newPen.setWidth(2);

        painter->setPen(newPen);
        painter->drawLine(rect.topRight(), rect.bottomRight());
        painter->setPen(oldPen);
    }
}
