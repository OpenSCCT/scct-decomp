// container_property_serialize.cpp -- storing what a fixed array or a map property holds
#include "linker_tables.h"

class UProperty : public UField {
public:
    virtual UStruct *GetInheritanceSuper();
virtual void Serialize(FArchive &Ar);

    BYTE unk_30[0x58 - 0x30];
};

inline FArchive &operator<<(FArchive &Ar, UProperty *&Property)
{
    return Ar << (UObject *&)Property;
}

class UFixedArrayProperty : public UProperty {
public:
    virtual void Serialize(FArchive &Ar);

    UProperty *Inner;
    INT Count;
};

class UMapProperty : public UProperty {
public:
    virtual void Serialize(FArchive &Ar);

    UProperty *Key;
    UProperty *Value;
};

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
