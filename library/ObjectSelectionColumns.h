//-----------------------------------------------------------------------------
// File: ObjectSelectionColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Anton Hagqvist
// Date: 7.12.2026
//
// Description:
// Common declarations for the object selection dialog table.
//-----------------------------------------------------------------------------

#ifndef OBJECTSELECTIONCOLUMNS_H
#define OBJECTSELECTIONCOLUMNS_H

namespace ObjectSelectionColumns
{
    //! The columns in the object selection table.
    enum Columns
    {
        ITEM = 0,       //!< Check box, icon and path/VLNV of the item.
        WARNING,        //!< Warning about selecting the item.
        COLUMN_COUNT
    };
}

#endif // OBJECTSELECTIONCOLUMNS_H
