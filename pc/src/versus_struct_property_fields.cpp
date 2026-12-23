#include "versus_native_properties.h"
#include "versus_archive.h"
#include "versus_core_field_iterator.h"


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
template void TFieldIterator<UProperty, CLASS_IsAUProperty>::IterateToNext();

UBOOL UStructProperty::Identical(const void *A, const void *B) const
{
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Struct); It; ++It)
        for (INT i = 0; i < It->ArrayDim; ++i)
            if (!It->Matches(A, B, i))
                return 0;
    return 1;
}

void UStructProperty::DestroyValue(void *Dest)
{
    if (Struct)
        for (UProperty *P = Struct->ConstructorLink; P; P = P->ConstructorLinkNext) {
            if (ArrayDim <= 0) {
                P->DestroyValue((BYTE *)Dest + P->Offset);
            } else {
                for (INT i = 0; i < ArrayDim; ++i)
                    P->DestroyValue((BYTE *)Dest + (i * ElementSize + P->Offset));
            }
        }
}

void UStructProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    if ((Ar.IsLoading() || Ar.IsSaving()) && Ar.Ver() >= 118
        && Struct->GetFName() != NAME_Vector && Struct->GetFName() != NAME_Rotator
        && Struct->GetFName() != NAME_Color) {
        Struct->SerializeTaggedProperties(Ar, (BYTE *)Value, 0);
    } else {
        Ar.Preload(Struct);
        Struct->SerializeBin(Ar, (BYTE *)Value, MaxReadBytes);
    }
}

UBOOL UFixedArrayProperty::Identical(const void *A, const void *B) const
{
    for (INT i = 0; i < Count; ++i)
        if (!Inner->Identical((const BYTE *)A + i * Inner->ElementSize,
                B ? (const BYTE *)B + i * Inner->ElementSize : 0))
            return 0;
    return 1;
}
