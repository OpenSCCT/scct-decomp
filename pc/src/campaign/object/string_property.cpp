// string_property.cpp -- UStrProperty: a string
#include "property.h"
#include "class.h"
#include "property_text.h"
#include "../core/align.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/output_device.h"

// UStrProperty::SerializeItem, 0x3e9720. Reads or writes one value.
void UStrProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << *(FString *)Value;
}

// UStrProperty::ExportCppItem, 0x3e9740. Writes the name of the C++ type.
void UStrProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Log(L"FString");
}

// UStrProperty::Link, 0x3ea730. Sets the size of an element and the place of the value behind what
// its owner holds so far.
void UStrProperty::Link(FArchive &Ar, UProperty *Previous)
{
    ElementSize = sizeof(FString);
    Offset = Align(GetOuterUField()->GetPropertiesSize(), 4);
    if (!(PropertyFlags & CPF_Native))
        PropertyFlags |= CPF_NeedCtorLink;
}

// UStrProperty::Identical, 0x3ea770. Whether two strings are equal but for upper and lower case.
UBOOL UStrProperty::Identical(const void *A, const void *B) const
{
    return appStricmp(**(FString *)A, B ? **(FString *)B : L"") == 0;
}

// UStrProperty::Serialize, 0x3ea7c0. Reads or writes the property itself.
void UStrProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
}

// UStrProperty::ExportTextItem, 0x3ea7d0. Writes one value as text.
void UStrProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    if (!(PortFlags & PPF_Delimited))
        appStrcpy(Text, **(FString *)Value);
    else
        appSprintf(Text, L"\"%s\"", **(FString *)Value);
}

// UStrProperty::ImportText, 0x3ea830. Takes the whole text, or one token of it inside an array or a
// structure.
const TCHAR *UStrProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    if (!(PortFlags & PPF_Delimited)) {
        *(FString *)Data = Buffer;
    } else {
        TCHAR Temp[4096];
        Buffer = ReadToken(Buffer, Temp, 4096, 0);
        if (!Buffer)
            return 0;
        *(FString *)Data = Temp;
    }
    return Buffer;
}

// UStrProperty::CopySingleValue, 0x3ebc30. Copies one element.
void UStrProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    *(FString *)Dest = *(FString *)Src;
}

// UStrProperty::DestroyValue, 0x3ed740. Releases what a value owns.
void UStrProperty::DestroyValue(void *Dest) const
{
    for (INT i = 0; i < ArrayDim; i++)
        ((FString *)((BYTE *)Dest + i * ElementSize))->~FString();
}
