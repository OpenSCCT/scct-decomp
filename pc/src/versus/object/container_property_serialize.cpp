// container_property_serialize.cpp -- storing what a fixed array or a map property holds
#include "linker_tables.h"
#include "property_types.h"

inline FArchive &operator<<(FArchive &Ar, UProperty *&Property)
{
    return Ar << (UObject *&)Property;
}

// UFixedArrayProperty::Serialize
void UFixedArrayProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << Inner << Count;
}

// UMapProperty::Serialize
void UMapProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << Key << Value;
}
