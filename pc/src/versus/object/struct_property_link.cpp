// struct_property_link.cpp -- UStructProperty::DestroyValue (0x565f0) and UStructProperty::Link
// (0x56630)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "field.h"

#define CPF_Native        0x00001000
#define CPF_NeedCtorLink  0x00400000

class UProperty;

class UStruct : public UField
{
public:
    virtual UStruct *GetInheritanceSuper();
    virtual void Link(FArchive &Ar, UBOOL LinkProperties);
    virtual void SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes);
    virtual void SerializeTaggedProperties(FArchive &Ar, BYTE *Data, UClass *DefaultsClass);
    virtual void DestroyStructData(BYTE *Data);

    BYTE unk_30[0x34 - 0x30];
    short PropertiesSize;                     // 0x34
    BYTE unk_36[0x64 - 0x36];
    UProperty *ConstructorLink;               // 0x64
};

class UProperty : public UField
{
public:
    short ArrayDim;                           // 0x30
    short ElementSize;                        // 0x32
    DWORD PropertyFlags;                      // 0x34
    BYTE unk_38[0x3C - 0x38];
    INT Offset;                               // 0x3c
};

class UStructProperty : public UProperty
{
public:
    BYTE unk_40[0x58 - 0x40];
    UStruct *Struct;                          // 0x58

    void DestroyValue(void *Dest);
    INT Link(FArchive &Ar, UProperty *Prev);
};

// UStructProperty::DestroyValue
void UStructProperty::DestroyValue(void *Dest)
{
    for (INT i = 0; i < ArrayDim; i++)
        Struct->DestroyStructData((BYTE *)Dest + i * ElementSize);
}

// UStructProperty::Link
INT UStructProperty::Link(FArchive &Ar, UProperty *Prev)
{
    Ar.Preload(Struct);
    ElementSize = Struct->PropertiesSize;
    INT Alignment = ElementSize == 2 ? 2 : (ElementSize >= 4 ? 4 : 1);
    Offset = (GetOuterUField()->GetPropertiesSize() + Alignment - 1) & ~(Alignment - 1);
    if (Struct->ConstructorLink && !(PropertyFlags & CPF_Native))
        PropertyFlags |= CPF_NeedCtorLink;
    return Offset - GetOuterUField()->GetPropertiesSize();
}
