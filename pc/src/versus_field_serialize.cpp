// versus_field_serialize.cpp -- the references a script field holds
#include "versus_linker_tables.h"

// UField::Serialize: only the walk that looks for references needs these.
void UField::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsLoading() && !Ar.IsSaving())
        Ar << (UObject *&)SuperField << (UObject *&)Next;
}

// Scaffolding for the link, not part of the unit.
void Driver_FieldSerialize(UField *Field, FArchive &Ar)
{
    Field->UField::Serialize(Ar);
}
