// versus_object_save_order.cpp -- the orders in which a package's names, imports and exports are saved
//
// The executable does not name these functions or the global. LinkerNameSort, LinkerImportSort,
// LinkerExportSort and GTempSave follow common usage for this engine and are not confirmed by
// evidence. SavePackage passes the functions to qsort.

#include "versus_object_saving.h"

// LinkerNameSort: the names the saved objects use most come first.
INT __cdecl LinkerNameSort(const void *A, const void *B)
{
    return GTempSave->MapName((FName *)B) - GTempSave->MapName((FName *)A);
}

// LinkerImportSort: the same order for the imports.
INT __cdecl LinkerImportSort(const void *A, const void *B)
{
    return GTempSave->MapObject(((FObjectImport *)B)->XObject)
        - GTempSave->MapObject(((FObjectImport *)A)->XObject);
}

// LinkerExportSort: the same order for the exports.
INT __cdecl LinkerExportSort(const void *A, const void *B)
{
    return GTempSave->MapObject(((FObjectExport *)B)->Object)
        - GTempSave->MapObject(((FObjectExport *)A)->Object);
}
