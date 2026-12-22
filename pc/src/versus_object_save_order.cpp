// versus_object_save_order.cpp -- the orders in which a package's names, imports and exports are saved

#include "versus_object_saving.h"

// LinkerNameSort
INT __cdecl LinkerNameSort(const void *A, const void *B)
{
    return GTempSave->MapName((FName *)B) - GTempSave->MapName((FName *)A);
}

// LinkerImportSort
INT __cdecl LinkerImportSort(const void *A, const void *B)
{
    return GTempSave->MapObject(((FObjectImport *)B)->XObject)
        - GTempSave->MapObject(((FObjectImport *)A)->XObject);
}

// LinkerExportSort
INT __cdecl LinkerExportSort(const void *A, const void *B)
{
    return GTempSave->MapObject(((FObjectExport *)B)->Object)
        - GTempSave->MapObject(((FObjectExport *)A)->Object);
}
