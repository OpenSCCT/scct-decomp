// multi_column_sort_data.h -- GUI.GUIMultiColumnList.MultiColumnSortData
//
// One row of a list with several columns: the text it is sorted by, and which item it shows.
#ifndef VERSUS_GUI_MULTI_COLUMN_SORT_DATA_H
#define VERSUS_GUI_MULTI_COLUMN_SORT_DATA_H

#include "../core/containers.h"

struct FMultiColumnSortData {
    FString SortString;
    INT     SortItem;           // +0x0c
};

#endif // VERSUS_GUI_MULTI_COLUMN_SORT_DATA_H
