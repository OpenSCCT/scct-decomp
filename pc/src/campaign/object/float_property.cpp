// float_property.cpp -- UFloatProperty: a 32-bit floating-point number
#include "property.h"
#include "class.h"
#include "../core/align.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"

// UFloatProperty::CopySingleValue, 0x3e9400. Copies one element.
void UFloatProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    *(FLOAT *)Dest = *(FLOAT *)Src;
}

// UFloatProperty::CopyCompleteValue, 0x3e9410. Copies all elements.
void UFloatProperty::CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const
{
    if (ArrayDim == 1)
        *(FLOAT *)Dest = *(FLOAT *)Src;
    else
        for (INT i = 0; i < ArrayDim; i++)
            ((FLOAT *)Dest)[i] = ((FLOAT *)Src)[i];
}

// UFloatProperty::Identical, 0x3e9460. Whether two numbers are equal. No second value counts as 0.
UBOOL UFloatProperty::Identical(const void *A, const void *B) const
{
    return *(FLOAT *)A == (B ? *(FLOAT *)B : 0);
}

// UFloatProperty::SerializeItem, 0x3e9490. Reads or writes one value.
void UFloatProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << *(FLOAT *)Value;
}

// UFloatProperty::ExportCppItem, 0x3e94b0. Writes the name of the C++ type.
void UFloatProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Log(L"FLOAT");
}

// UFloatProperty::ExportTextItem, 0x3e94d0. Writes one value as text.
void UFloatProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    appSprintf(Text, L"%f", *(FLOAT *)Value);
}

// UFloatProperty::ImportText, 0x3e9500. Reads a number. The result is the text from the next comma,
// closing parenthesis or line end on.
const TCHAR *UFloatProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    *(FLOAT *)Data = appAtof(Buffer);
    while (*Buffer && *Buffer != ',' && *Buffer != ')' && *Buffer != 13 && *Buffer != 10)
        Buffer++;
    return Buffer;
}

// UFloatProperty::Link, 0x3ea4c0. Sets the size of an element and the place of the value behind
// what its owner holds so far.
void UFloatProperty::Link(FArchive &Ar, UProperty *Previous)
{
    ElementSize = sizeof(FLOAT);
    Offset = Align(GetOuterUField()->GetPropertiesSize(), sizeof(FLOAT));
}
