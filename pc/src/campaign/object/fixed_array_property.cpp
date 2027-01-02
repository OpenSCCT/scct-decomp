// fixed_array_property.cpp -- UFixedArrayProperty: an array whose length its declaration gives
#include "property.h"
#include "class.h"
#include "property_text.h"
#include "../core/align.h"
#include "../core/app_memory.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"

// UFixedArrayProperty::Identical, 0x3e9760. Whether two values are equal. No second value counts as
// the empty one.
UBOOL UFixedArrayProperty::Identical(const void *A, const void *B) const
{
    for (INT i = 0; i < Count; i++)
        if (!Inner->Identical((BYTE *)A + i * Inner->ElementSize,
                              B ? (BYTE *)B + i * Inner->ElementSize : 0))
            return 0;
    return 1;
}

// UFixedArrayProperty::SerializeItem, 0x3e97c0. Reads or writes one value.
void UFixedArrayProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    for (INT i = 0; i < Count; i++)
        Inner->SerializeItem(Ar, (BYTE *)Value + i * Inner->ElementSize,
                             MaxReadBytes > 0 ? MaxReadBytes / Count : 0);
}

// UFixedArrayProperty::ExportCppItem, 0x3e9810. Writes the name of the C++ type.
void UFixedArrayProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Inner->ExportCppItem(Out, 0);
    Out.Logf(L"[%i]", Count);
}

// UFixedArrayProperty::ExportTextItem, 0x3e9840. Writes one value as text.
void UFixedArrayProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default,
                                         INT PortFlags) const
{
    *Text++ = '(';
    for (INT i = 0; i < Count; i++) {
        if (i > 0)
            *Text++ = ',';
        Inner->ExportTextItem(Text, Value + i * Inner->ElementSize,
                              Default ? Default + i * Inner->ElementSize : 0, PortFlags | PPF_Delimited);
        Text += appStrlen(Text);
    }
    *Text++ = ')';
    *Text++ = 0;
}

// UFixedArrayProperty::ImportText, 0x3e98e0. Reads one value from text. The result is the text
// behind it, or 0 if it does not fit.
const TCHAR *UFixedArrayProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    if (*Buffer++ != '(')
        return 0;
    appMemzero(Data, ElementSize);
    for (INT i = 0; i < Count; i++) {
        Buffer = Inner->ImportText(Buffer, Data + i * Inner->ElementSize,
                                   PortFlags | PPF_Delimited);
        if (!Buffer)
            return 0;
        if (*Buffer != ',' && i != Count - 1)
            return 0;
        Buffer++;
    }
    if (*Buffer++ != ')')
        return 0;
    return Buffer;
}

// UFixedArrayProperty::CopySingleValue, 0x3e99a0. Copies one element.
void UFixedArrayProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    for (INT i = 0; i < Count; i++)
        Inner->CopyCompleteValue((BYTE *)Dest + i * Inner->ElementSize,
                                 Src ? (BYTE *)Src + i * Inner->ElementSize : 0);
}

// UFixedArrayProperty::DestroyValue, 0x3e9a00. Releases what a value owns.
void UFixedArrayProperty::DestroyValue(void *Dest) const
{
    for (INT i = 0; i < Count; i++)
        Inner->DestroyValue((BYTE *)Dest + i * Inner->ElementSize);
}

// UFixedArrayProperty::CleanupDestroyed, 0x3ea8c0. Gives up the references to destroyed objects in
// a value.
void UFixedArrayProperty::CleanupDestroyed(BYTE *Data) const
{
    for (INT i = 0; i < Count; i++)
        Inner->CleanupDestroyed(Data + i * ArrayDim * ElementSize);
}

// UFixedArrayProperty::Link, 0x3ea900. Sets the size of an element and the place of the value
// behind what its owner holds so far.
void UFixedArrayProperty::Link(FArchive &Ar, UProperty *Previous)
{
    Ar.Preload(Inner);
    Inner->Link(Ar, 0);
    ElementSize = Inner->ElementSize * Count;
    Offset = Align(GetOuterUField()->GetPropertiesSize(), 4);
    if (!(PropertyFlags & CPF_Native))
        PropertyFlags |= Inner->PropertyFlags & CPF_NeedCtorLink;
}

// UFixedArrayProperty::Serialize, 0x3ea960. Reads or writes the property itself.
void UFixedArrayProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << (UObject *&)Inner << Count;
}
