// save_order.cpp -- the order of the tables of a package: what the saved objects use most comes first
//
// SavePackage gives the three functions to the sort of the C library. Their names are those of Versus, unproved.
#include "save_archives.h"

// LinkerNameSort (0x3d6d90): the order of the names
INT __cdecl LinkerNameSort(const void *A, const void *B)
{
    return GTempSave->MapName((FName *)B) - GTempSave->MapName((FName *)A);
}

// LinkerImportSort (0x3d6dd0): the order of the imports
INT __cdecl LinkerImportSort(const void *A, const void *B)
{
    return GTempSave->MapObject(((FObjectImport *)B)->XObject) - GTempSave->MapObject(((FObjectImport *)A)->XObject);
}

// LinkerExportSort (0x3d6e20): the order of the exports
INT __cdecl LinkerExportSort(const void *A, const void *B)
{
    return GTempSave->MapObject(((FObjectExport *)B)->Object) - GTempSave->MapObject(((FObjectExport *)A)->Object);
}
