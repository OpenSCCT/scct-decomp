// byte_property.cpp -- UByteProperty: a byte, or a value of a script enumeration
#include "property.h"
#include "class.h"
#include "property_text.h"
#include "../core/app_memory.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"

// UByteProperty::CopySingleValue, 0x3e9110. Copies one element.
void UByteProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    *(BYTE *)Dest = *(BYTE *)Src;
}

// UByteProperty::CopyCompleteValue, 0x3e9120. Copies all elements.
void UByteProperty::CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const
{
    if (ArrayDim == 1)
        *(BYTE *)Dest = *(BYTE *)Src;
    else
        appMemcpy(Dest, Src, ArrayDim);
}

// UByteProperty::Identical, 0x3e9160. Whether two bytes are equal. No second value counts as 0.
UBOOL UByteProperty::Identical(const void *A, const void *B) const
{
    return *(BYTE *)A == (B ? *(BYTE *)B : 0);
}

// UByteProperty::ExportCppItem, 0x3e9190. Writes the name of the C++ type.
void UByteProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Log(L"BYTE");
}

// UByteProperty::Link, 0x3ea2c0. One byte, right behind what the owner holds so far.
void UByteProperty::Link(FArchive &Ar, UProperty *Previous)
{
    ElementSize = sizeof(BYTE);
    Offset = GetOuterUField()->GetPropertiesSize();
}

// UByteProperty::SerializeItem, 0x3ea2e0. Reads or writes one value.
void UByteProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << *(BYTE *)Value;
}

// UByteProperty::Serialize, 0x3ea300. Reads or writes the property itself.
void UByteProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << (UObject *&)Enum;
}

// UByteProperty::ExportTextItem, 0x3eb0b0. Writes the name of the enumeration value, or the number
// without an enumeration.
void UByteProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    if (Enum)
        appSprintf(Text, L"%s", *Value < Enum->Names.Num() ? *Enum->Names(*Value) : L"(INVALID)");
    else
        appSprintf(Text, L"%i", *Value);
}

// UByteProperty::ImportText, 0x3eb120. Reads a name of the enumeration or a number. The result is
// the text behind it, or 0.
const TCHAR *UByteProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    if (Enum) {
        TCHAR Temp[TOKEN_SIZE];
        Buffer = ReadToken(Buffer, Temp, TOKEN_SIZE, 0);
        if (!Buffer)
            return 0;
        FName EnumName = FName(Temp, FNAME_Find);
        if (EnumName != NAME_None) {
            INT EnumIndex = 0;
            if (Enum->Names.FindItem(EnumName, EnumIndex)) {
                *Data = EnumIndex;
                return Buffer;
            }
        }
    }
    if (*Buffer >= '0' && *Buffer <= '9') {
        *Data = appAtoi(Buffer);
        while (*Buffer >= '0' && *Buffer <= '9')
            Buffer++;
    } else {
        return 0;
    }
    return Buffer;
}
