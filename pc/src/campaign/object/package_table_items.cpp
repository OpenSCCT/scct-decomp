// package_table_items.cpp -- how the imports and exports of a package are stored
#include "linker.h"

// VIEW: part of FObjectImport, to be joined with linker.h
struct FStoredObjectImport : public FObjectImport {
    FArchive &Serialize(FArchive &Ar);
};

// VIEW: part of FObjectExport, to be joined with linker.h
struct FStoredObjectExport : public FObjectExport {
    FArchive &Serialize(FArchive &Ar);
};

// FObjectImport::Serialize (0x3d7670): an import that has been read is not bound to its source yet. The name is invented.
FArchive &FStoredObjectImport::Serialize(FArchive &Ar)
{
    Ar << ClassPackage << ClassName;
    Ar << PackageIndex;
    Ar << ObjectName;
    if (Ar.IsLoading()) {
        SourceIndex = -1;
        XObject = 0;
    }
    return Ar;
}

// FObjectExport::Serialize (0x3d8d20): an export without data has no offset. The name is invented.
FArchive &FStoredObjectExport::Serialize(FArchive &Ar)
{
    Ar << *(FCompactIndex *)&ClassIndex;
    Ar << *(FCompactIndex *)&SuperIndex;
    Ar << PackageIndex;
    Ar << ObjectName;
    Ar << ObjectFlags;
    Ar << *(FCompactIndex *)&SerialSize;
    if (SerialSize)
        Ar << *(FCompactIndex *)&SerialOffset;
    return Ar;
}
