// versus_property_tag.h -- the header stored before each property of a saved object
//
// The layout and the inline helper follow the units versus-vd-3b9b0 and property-tag-serialize.
#ifndef VERSUS_PROPERTY_TAG_H
#define VERSUS_PROPERTY_TAG_H

#include "versus_struct_linking.h"

// The kinds of property, as the tags number them.
enum {
    NAME_ByteProperty = 1,
    NAME_FloatProperty = 4,
    NAME_ArrayProperty = 9,
    NAME_StructProperty = 10
};

class UBoolProperty : public UProperty {
public:
    DWORD BitMask;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UArrayProperty : public UProperty {
public:
    UProperty *Inner;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStructProperty : public UProperty {
public:
    UStruct *Struct;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

struct FPropertyTag {
    BYTE Type;
    BYTE Info;
    FName Name;
    FName ItemName;
    INT Size;
    INT ArrayIndex;

    FPropertyTag() {}
    FPropertyTag(FArchive &InSaveAr, UProperty *Property, INT InIndex, BYTE *Value);

    // Stores or loads the value itself. The tag holds the value of a boolean.
    void SerializeTaggedProperty(FArchive &Ar, UProperty *Property, BYTE *Value,
        INT MaxReadBytes, BYTE *Defaults)
    {
        if (Property->GetClass() == UBoolProperty::StaticClass()) {
            UBoolProperty *BoolProperty = (UBoolProperty *)Property;
            if (Ar.IsLoading()) {
                if (Info & 0x80)
                    *(DWORD *)Value |= BoolProperty->BitMask;
                else
                    *(DWORD *)Value &= ~BoolProperty->BitMask;
            }
        } else
            Property->SerializeItem(Ar, Value, MaxReadBytes);
    }

    __declspec(noinline) void SerializeTaggedPropertyCall(FArchive &Ar, UProperty *Property,
        BYTE *Value, INT MaxReadBytes);

    friend FArchive &operator<<(FArchive &Ar, FPropertyTag &Tag);
};

#endif
