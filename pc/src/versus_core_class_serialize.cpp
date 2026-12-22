// versus_core_class_serialize.cpp -- UClass::Serialize
#include "versus_core_class_serialize.h"

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

enum { NAME_598 = 598 };    // the name "System" by its use; not read from the name table

// UClass::Serialize
void UClass::Serialize(FArchive &Ar)
{
    UStruct::Serialize(Ar);

    // The members of a state.
    Ar << ProbeMask << IgnoreMask;
    Ar << LabelTableOffset;
    Ar << StateFlags;

    if (Ar.Ver() <= 61) {
        INT OldClassRecordSize = 0;
        Ar << OldClassRecordSize;
        ObjectFlags |= ObjectFlags_80004;
    }
    Ar << ClassFlags << ClassGuid;
    Ar << Dependencies << PackageImports;
    if (Ar.Ver() >= 62)
        Ar << ClassWithin << ClassConfigName;
    else
        ClassConfigName.Index = NAME_598;
    if (Ar.Ver() >= 99)
        Ar << HideCategories;

    if (Ar.IsLoading()) {
        Defaults.Empty(GetPropertiesSize());
        Defaults.Add(GetPropertiesSize());

        UObject *Default = GetDefaultObject();
        memset(Default, 0, sizeof(UObject));
        *(void **)Default = *(void **)this;
        Default->Class = this;
        Default->Index = INDEX_NONE;
        InitProperties((BYTE *)Default, GetPropertiesSize(), GetSuperClass(), 0, 0);

        SerializeTaggedProperties(Ar, &Defaults(0), GetSuperClass());
        GetDefaultObject()->LoadConfig(0, 0, 0);
        GetDefaultObject()->LoadLocalized();
        if (Ar.Ver() <= 61)
            ClassWithin = &UObject::PrivateStaticClass;
        AssignPrime();
    } else if (Ar.IsSaving()) {
        SerializeTaggedProperties(Ar, &Defaults(0), GetSuperClass());
    } else {
        Defaults.CountBytes(Ar);
        SerializeBin(Ar, &Defaults(0), 0);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Serialize(UClass *Class, FArchive &Ar) { Class->UClass::Serialize(Ar); }
