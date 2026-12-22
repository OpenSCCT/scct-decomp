// versus_geometric_index_serialize.cpp -- loading and saving the parts of a level's geometric index
//
// The leaves of the tree point into the shared list, and the list points at the elements. Both
// are saved as places, relative to the index that is being serialized.

#include "versus_geometric_index.h"

// FGeometricIndex::SaveElement
void FGeometricIndex::SaveElement(FArchive &Ar, FGeometricElement *Element)
{
    INT Index;
    for (Index = 0; Index < Elements.Num(); Index++)
        if (Elements(Index) == Element)
            goto Found;
    Index = -1;
Found:
    Ar << Index;
}

// Reads or writes one entry of the shared list.
FArchive &operator<<(FArchive &Ar, FGeometricListEntry &Entry)
{
    if (Ar.ArIsLoading)
        Entry.Element = GSerializedGeometry->LoadElement(Ar);
    else
        GSerializedGeometry->SaveElement(Ar, Entry.Element);
    return Ar;
}

// Reads or writes a pointer into the shared list.
FArchive &operator<<(FArchive &Ar, FGeometricElement **&Place)
{
    if (Ar.ArIsLoading)
        Place = GSerializedGeometry->LoadPlace(Ar);
    else
        GSerializedGeometry->SavePlace(Ar, Place);
    return Ar;
}

// FGeometricLeaf::Serialize
void FGeometricLeaf::Serialize(FArchive &Ar)
{
    Ar << First;
    Ar << Last;
}

// Scaffolding for the link, not part of the unit.
void Driver_GeometricIndex(FArchive &Ar, FGeometricIndex *Indices, FGeometricNode **Nodes)
{
    for (INT i = 0; i < 2; i++) {
        Ar << Indices[i].Elements;
        Ar << Indices[i].List;
    }
    Ar << Indices[2].Elements;
    Ar << Indices[2].List;
    Nodes[0] = new FGeometricLeaf;
}
