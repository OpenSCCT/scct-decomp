// name_property.cpp -- UNameProperty: a name of the name table
#include "property.h"
#include "class.h"
#include "property_text.h"
#include "../core/align.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"

// UNameProperty::CopySingleValue, 0x3e9680. Copies one element.
void UNameProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    *(FName *)Dest = *(FName *)Src;
}

// UNameProperty::CopyCompleteValue, 0x3e9690. Copies all elements.
void UNameProperty::CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const
{
    if (ArrayDim == 1)
        *(FName *)Dest = *(FName *)Src;
    else
        for (INT i = 0; i < ArrayDim; i++)
            ((FName *)Dest)[i] = ((FName *)Src)[i];
}

// UNameProperty::SerializeItem, 0x3e96e0. Reads or writes one value.
void UNameProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << *(FName *)Value;
}

// UNameProperty::ExportCppItem, 0x3e9700. Writes the name of the C++ type.
void UNameProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Log(L"FName");
}

// UNameProperty::Link, 0x3ea660. Sets the size of an element and the place of the value behind what
// its owner holds so far.
void UNameProperty::Link(FArchive &Ar, UProperty *Previous)
{
    ElementSize = sizeof(FName);
    Offset = Align(GetOuterUField()->GetPropertiesSize(), sizeof(FName));
}

// UNameProperty::Identical, 0x3ea690. Whether two values are equal. No second value counts as the
// empty one.
UBOOL UNameProperty::Identical(const void *A, const void *B) const
{
    return *(FName *)A == (B ? *(FName *)B : FName(NAME_None));
}

// UNameProperty::ImportText, 0x3ea6b0. Reads one value from text. The result is the text behind it,
// or 0 if it does not fit.
const TCHAR *UNameProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    TCHAR Temp[TOKEN_SIZE];
    Buffer = ReadToken(Buffer, Temp, TOKEN_SIZE, 0);
    if (!Buffer)
        return 0;
    *(FName *)Data = FName(Temp);
    return Buffer;
}

// UNameProperty::ExportTextItem, 0x3eba70. Writes one value as text.
void UNameProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    FName Temp = *(FName *)Value;
    if (!(PortFlags & PPF_Delimited))
        appStrcpy(Text, *Temp);
    else
        appSprintf(Text, L"\"%s\"", *Temp);
}
