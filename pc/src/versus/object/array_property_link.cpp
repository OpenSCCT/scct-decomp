// Work item 0228: UArrayProperty / UMapProperty virtuals (UE2 UnProp.cpp).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "field.h"
#include "../core/containers.h"
#include "uclass.h"
#include "property_types.h"

#define CPF_Native       0x00001000
#define CPF_NeedCtorLink 0x00400000

void *appMemcpy(void *Dest, const void *Src, INT Count);

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return SomeBase == 0;
}

inline INT Align(INT Ptr, INT Alignment) { return (Ptr + Alignment - 1) & ~(Alignment - 1); }

INT UMapProperty::Link(FArchive &Ar, UProperty *Prev)
{
    Ar.Preload(Key);
    Key->Link(Ar, 0);
    Ar.Preload(Value);
    Value->Link(Ar, 0);
    ElementSize = 0x14; // sizeof(TMap<BYTE,BYTE>)
    Offset = Align(((UField *)Outer)->GetPropertiesSize(), 4);
    if (!(PropertyFlags & CPF_Native))
        PropertyFlags |= CPF_NeedCtorLink;
    return Offset - ((UField *)Outer)->GetPropertiesSize();
}
