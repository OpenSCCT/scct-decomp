// struct_property_link.cpp -- UStructProperty::DestroyValue (0x565f0) and UStructProperty::Link
// (0x56630)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "field.h"
#include "struct.h"
#include "property_types.h"

#define CPF_Native        0x00001000
#define CPF_NeedCtorLink  0x00400000

// UStructProperty::DestroyValue
void UStructProperty::DestroyValue(void *Dest)
{
    for (INT i = 0; i < ArrayDim; i++)
        Struct->CleanupDestroyed((BYTE *)Dest + i * ElementSize);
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
