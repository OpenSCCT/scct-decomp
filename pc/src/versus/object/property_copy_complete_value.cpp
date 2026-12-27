// Item 0216: RVA 0x54350, reflected vtable slot 36 of UBoolProperty/UStrProperty/
// UStructProperty. Copies every array element by calling the per-element copy
// virtual (slot 35, CopySingleValue). In this build ArrayDim and ElementSize
// are 16-bit fields at 0x30/0x32.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "property_base.h"

class UObject;

void UProperty::CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject)
{
    for (INT i = 0; i < ArrayDim; i++)
        CopySingleValue((BYTE *)Dest + i * ElementSize, (BYTE *)Src + i * ElementSize, SuperObject);
}
