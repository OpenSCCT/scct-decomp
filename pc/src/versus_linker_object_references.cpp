// versus_linker_object_references.cpp -- how the package linkers read and write a reference to an
// object
#include "versus_linker_tables.h"

// FAKEMATCH: the original is ULinkerLoad::IndexToObject (0x59550 and its neighbours call it), which
// the link expanded here. versus_linker_tables.h declares that member as called.
inline UObject *LinkedObject(ULinkerLoad *Linker, INT Index)
{
    if (Index > 0)
        return Linker->CreateExport(Index - 1);
    else if (Index < 0)
        return Linker->CreateImport(-Index - 1);
    else
        return 0;
}

// ULinkerLoad::operator<<: an object is stored as its index in the export or the import table.
FArchive &ULinkerLoad::operator<<(UObject *&Object)
{
    INT Index;
    *Loader << CompactIndex(Index);
    UObject *Temporary = LinkedObject(this, Index);
    appMemcpy(&Object, &Temporary, sizeof(UObject *));
    return *this;
}

// ULinkerSave::operator<<
FArchive &ULinkerSave::operator<<(UObject *&Object)
{
    INT Save = Object ? ObjectIndices(Object->GetIndex()) : 0;
    return *this << CompactIndex(Save);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ObjectReferences(ULinkerLoad *Load, ULinkerSave *Save)
{
    Escape(new((void *)Load) ULinkerLoad(0, 0, 0));
    Escape(new((void *)Save) ULinkerSave(0, 0, 0));
}
