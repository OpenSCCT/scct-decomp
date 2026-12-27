// Work item 0232: Versus RVA 0x57560, UStructProperty vtable slot 35.
// UE2 UStructProperty::CopySingleValue: copies each member property of the struct.
// Layouts as in published item 0098/0118 (UStructProperty::Struct at +0x58,
// UProperty::Offset at +0x3c, UProperty::CopyCompleteValue at vtable +0x90).

#include "../build.h"
#include "../../unreal_types.h"
#include "field_iterator.h"
#include "field.h"
#include "uclass.h"
#include "property_types.h"


// RVA 0x1f850, bound separately (published with item 0098).
template <class T, DWORD ClassFlag>
void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->Class->ClassFlags & ClassFlag)
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

void UStructProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj)
{
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Struct); It; ++It)
        It->CopyCompleteValue((BYTE *)Dest + It->Offset, (BYTE *)Src + It->Offset, Obj);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_57560(void *D, void *S, UObject *O)
{
    UStructProperty *P = ::new UStructProperty;
    Escape(P);
    P->CopyCompleteValue(D, S, O);
}
