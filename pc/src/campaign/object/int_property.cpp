// int_property.cpp -- UIntProperty: a whole number
#include "property.h"
#include "class.h"
#include "../core/align.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"

// UIntProperty::CopySingleValue, 0x3e91b0. Copies one element.
void UIntProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    *(INT *)Dest = *(INT *)Src;
}

// UIntProperty::CopyCompleteValue, 0x3e91c0. Copies all elements.
void UIntProperty::CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const
{
    if (ArrayDim == 1)
        *(INT *)Dest = *(INT *)Src;
    else
        for (INT i = 0; i < ArrayDim; i++)
            ((INT *)Dest)[i] = ((INT *)Src)[i];
}

// UIntProperty::Identical, 0x3e9210. Whether two numbers are equal. No second value counts as 0.
UBOOL UIntProperty::Identical(const void *A, const void *B) const
{
    return *(INT *)A == (B ? *(INT *)B : 0);
}

// UIntProperty::ExportCppItem, 0x3e9250. Writes the name of the C++ type.
void UIntProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Log(L"INT");
}

// UIntProperty::ExportTextItem, 0x3e9270. Writes one value as text.
void UIntProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    appSprintf(Text, L"%i", *(INT *)Value);
}

// UIntProperty::ImportText, 0x3e9290. Reads one value from text. The result is the text behind it,
// or 0 if it does not fit.
const TCHAR *UIntProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    if (*Buffer == '-' || (*Buffer >= '0' && *Buffer <= '9'))
        *(INT *)Data = appAtoi(Buffer);
    while (*Buffer == '-' || (*Buffer >= '0' && *Buffer <= '9'))
        Buffer++;
    return Buffer;
}

// UIntProperty::Link, 0x3ea320. Sets the size of an element and the place of the value behind what
// its owner holds so far.
void UIntProperty::Link(FArchive &Ar, UProperty *Previous)
{
    ElementSize = sizeof(INT);
    Offset = Align(GetOuterUField()->GetPropertiesSize(), sizeof(INT));
}

// UIntProperty::SerializeItem, 0x3ea350. Reads or writes one value.
void UIntProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << *(INT *)Value;
}
