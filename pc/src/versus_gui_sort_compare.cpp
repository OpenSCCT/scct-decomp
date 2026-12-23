// versus_gui_sort_compare.cpp -- the comparison the column lists sort by
#include "versus_gui_control_layout.h"
#include "versus_object_globals.h"

// 1 for an ascending sort, -1 for a descending one. The name is invented.

// Orders two items by their sort text without regard to case.
int __cdecl CompareSortData(const void *A, const void *B)
{
    return _wcsicmp(*((const FMultiColumnSortData *)A)->SortString,
        *((const FMultiColumnSortData *)B)->SortString) * SortDirection;
}
