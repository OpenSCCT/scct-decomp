// Work item 0215: UProperty (Core, UnProp.cpp), RVA 0x54140-0x54340.
// In this build ArrayDim and ElementSize are 16-bit fields at 0x30/0x32.
// Vtable slot numbers follow the reflected vtables listed in the item; slots
// not used here are placeholders.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "field.h"
#include "property_base.h"
#include "property_types.h"

enum EPropertyFlags
{
    CPF_Net       = 0x00000020,
    CPF_Native    = 0x00001000,
    CPF_Transient = 0x00002000,
};


void appMemcpy(void *Dest, const void *Src, INT Count);

inline void UField::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << (UObject *&)SuperField;
    Ar << (UObject *&)Next;
}

// RVA 0x54140 (LTCG: this on the stack, InFlags in ECX). Retail keeps it
// out of line; it has many callers (every property subclass constructor).
#pragma auto_inline(off)
UProperty::UProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags)
    : UField(0)
    , ArrayDim(1)
    , PropertyFlags(InFlags)
    , Category(InCategory)
    , Offset(InOffset)
    , NextRef(0)
{
    GetOuterUField()->AddCppProperty(this);
}
#pragma auto_inline(on)

// RVA 0x541a0
void UProperty::Serialize(FArchive &Ar)
{
    UField::Serialize(Ar);
    INT Dim = ArrayDim;
    Ar << Dim;
    ArrayDim = Dim;
    Ar << PropertyFlags << Category;
    if (PropertyFlags & CPF_Net)
        Ar.Serialize(&RepOffset, sizeof(RepOffset));
    if (Ar.IsLoading())
    {
        Offset = 0;
        ConstructorLinkNext = 0;
    }
}

// RVA 0x54230
UBOOL UProperty::ExportText(INT Index, TCHAR *ValueStr, BYTE *Data, BYTE *Delta, INT PortFlags) const
{
    ValueStr[0] = 0;
    if (Data == Delta || !Matches(Data, Delta, Index))
    {
        ExportTextItem(ValueStr, Data + Offset + Index * ElementSize,
                       Delta ? Delta + Offset + Index * ElementSize : 0, PortFlags);
        return 1;
    }
    return 0;
}

// RVA 0x542d0
void UProperty::CopySingleValue(void *Dest, void *Src, UObject *SuperObject)
{
    appMemcpy(Dest, Src, ElementSize);
}

// RVA 0x542f0: slot 31 of UNameProperty and UStrProperty
UBOOL UProperty::NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const
{
    SerializeItem(Ar, Data, 0);
    return 1;
}

// RVA 0x54310
UBOOL UProperty::Port() const
{
    return GetSize()
        && (Category.GetIndex() != NAME_None || !(PropertyFlags & (CPF_Transient | CPF_Native)))
        && GetFName().GetIndex() != NAME_Class;
}

// Scaffolding for the link, not part of the unit: the constructor of a derived
// property calls the UProperty constructor.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_54140(void *Mem, INT InOffset, FName InCategory, DWORD InFlags)
{
    ::new(Mem) UNameProperty(EC_CppProperty, InOffset, InCategory, InFlags);
}
