// array_property.cpp -- UArrayProperty: an array that grows
#include "property.h"
#include "class.h"
#include "property_text.h"
#include "../core/align.h"
#include "../core/app_memory.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"

// UArrayProperty::ExportCppItem, 0x3e9a40. Writes the name of the C++ type.
void UArrayProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    if (IsStruct)
        Out.Log(L"TArray<");
    else
        Out.Log(L"TArrayNoInit<");
    Inner->ExportCppItem(Out, 0);
    Out.Log(L">");
}

// UArrayProperty::CleanupDestroyed, 0x3ea990. Gives up the references to destroyed objects in a
// value.
void UArrayProperty::CleanupDestroyed(BYTE *Data) const
{
    for (INT i = 0; i < ArrayDim; i++) {
        FArray *Array = (FArray *)(Data + i * ElementSize);
        for (INT j = 0; j < Array->Num(); j++)
            Inner->CleanupDestroyed((BYTE *)Array->Data + j * Inner->ArrayDim * Inner->ElementSize);
    }
}

// UArrayProperty::Link, 0x3eaa00. Sets the size of an element and the place of the value behind
// what its owner holds so far.
void UArrayProperty::Link(FArchive &Ar, UProperty *Previous)
{
    Ar.Preload(Inner);
    Inner->Link(Ar, 0);
    ElementSize = sizeof(FArray);
    Offset = Align(GetOuterUField()->GetPropertiesSize(), 4);
    if (!(PropertyFlags & CPF_Native))
        PropertyFlags |= CPF_NeedCtorLink;
}

// UArrayProperty::Identical, 0x3eaa50. Whether two values are equal. No second value counts as the
// empty one.
UBOOL UArrayProperty::Identical(const void *A, const void *B) const
{
    INT Num = ((FArray *)A)->Num();
    if (Num != (B ? ((FArray *)B)->Num() : 0))
        return 0;
    INT Size = Inner->ElementSize;
    BYTE *Left = (BYTE *)((FArray *)A)->Data;
    if (B) {
        BYTE *Right = (BYTE *)((FArray *)B)->Data;
        for (INT i = 0; i < Num; i++)
            if (!Inner->Identical(Left + i * Size, Right + i * Size))
                return 0;
    } else {
        for (INT i = 0; i < Num; i++)
            if (!Inner->Identical(Left + i * Size, 0))
                return 0;
    }
    return 1;
}

// UArrayProperty::Serialize, 0x3eab10. Reads or writes the property itself.
void UArrayProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << (UObject *&)Inner;
}

// UArrayProperty::ExportTextItem, 0x3eab30. Writes one value as text.
void UArrayProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    *Text++ = '(';
    FArray *Array = (FArray *)Value;
    FArray *DefaultArray = (FArray *)Default;
    INT Size = Inner->ElementSize;
    for (INT i = 0; i < Array->Num(); i++) {
        if (i > 0)
            *Text++ = ',';
        Inner->ExportTextItem(Text, (BYTE *)Array->Data + i * Size,
                              DefaultArray && DefaultArray->Num() >= i ? (BYTE *)DefaultArray->Data + i * Size
                                                                       : 0,
                              PortFlags | PPF_Delimited);
        Text += appStrlen(Text);
    }
    *Text++ = ')';
    *Text++ = 0;
}

// UArrayProperty::DestroyValue, 0x3ebe70. Releases the elements and the array. The first member of
// a class stays.
void UArrayProperty::DestroyValue(void *Dest) const
{
    if (Offset == 0 && GetOuter()->IsA(UClass::StaticClass()))
        return;
    FArray *Array = (FArray *)Dest;
    if (Inner->PropertyFlags & CPF_NeedCtorLink) {
        BYTE *Element = (BYTE *)Array->Data;
        INT Size = Inner->ElementSize;
        for (INT i = 0; i < Array->Num(); i++)
            Inner->DestroyValue(Element + i * Size);
    }
    Array->~FArray();
}

// UArrayProperty::SerializeItem, 0x3ec8d0. Reads or writes one value.
void UArrayProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    INT Size = Inner->ElementSize;
    INT Num = ((FArray *)Value)->Num();
    Ar << *(FCompactIndex *)&Num;
    if (Ar.IsLoading()) {
        DestroyValue(Value);
        ((FArray *)Value)->AddZeroed(Size, Num);
    }
    BYTE *Element = (BYTE *)((FArray *)Value)->Data;
    for (INT i = 0; i < Num; i++, Element += Size)
        Inner->SerializeItem(Ar, Element, MaxReadBytes > 0 ? MaxReadBytes / Num : 0);
}

// UArrayProperty::CopyCompleteValue, 0x3eca90. Copies the array, element by element where an
// element owns something.
void UArrayProperty::CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const
{
    FArray *SrcArray = (FArray *)Src;
    FArray *DestArray = (FArray *)Dest;
    INT Size = Inner->ElementSize;
    DestArray->Empty(Size, SrcArray->Num());
    if (Inner->PropertyFlags & CPF_NeedCtorLink) {
        DestArray->AddZeroed(Size, SrcArray->Num());
        BYTE *SrcData = (BYTE *)SrcArray->Data;
        BYTE *DestData = (BYTE *)DestArray->Data;
        for (INT i = 0; i < DestArray->Num(); i++)
            Inner->CopyCompleteValue(DestData + i * Size, SrcData + i * Size, Obj);
    } else {
        DestArray->Add(SrcArray->Num(), Size);
        appMemcpy(DestArray->Data, SrcArray->Data, SrcArray->Num() * Size);
    }
}
