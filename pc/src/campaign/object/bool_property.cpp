// bool_property.cpp -- UBoolProperty: one bit of a 32-bit field
#include "property.h"
#include "class.h"
#include "property_text.h"
#include "../core/align.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"

// UBoolProperty::ExportCppItem, 0x3e92e0. Writes the name of the C++ type.
void UBoolProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Log(L"BITFIELD");
}

// UBoolProperty::ExportTextItem, 0x3e9300. Writes one value as text.
void UBoolProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
    const TCHAR *Temp;
    if (PortFlags & PPF_Localized)
        Temp = (*(BITFIELD *)Value & BitMask) ? GTrue : GFalse;
    else
        Temp = (*(BITFIELD *)Value & BitMask) ? L"True" : L"False";
    appSprintf(Text, L"%s", Temp);
}

// UBoolProperty::Identical, 0x3e9350. Whether the bit is the same in both fields. No second value
// counts as 0.
UBOOL UBoolProperty::Identical(const void *A, const void *B) const
{
    return ((*(BITFIELD *)A ^ (B ? *(BITFIELD *)B : 0)) & BitMask) == 0;
}

// UBoolProperty::SerializeItem, 0x3e9390. Reads or writes the bit as one byte.
void UBoolProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    BYTE B = (*(BITFIELD *)Value & BitMask) ? 1 : 0;
    Ar << B;
    if (B)
        *(BITFIELD *)Value |= BitMask;
    else
        *(BITFIELD *)Value &= ~BitMask;
}

// UBoolProperty::CopySingleValue, 0x3e93e0. Copies the bit and leaves the others of the field.
void UBoolProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
    *(BITFIELD *)Dest = (*(BITFIELD *)Dest & ~BitMask) | (*(BITFIELD *)Src & BitMask);
}

// UBoolProperty::Serialize, 0x3ea370. Reads or writes the property itself. The bit goes only to
// archives that neither load nor save.
void UBoolProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    if (!Ar.IsLoading() && !Ar.IsSaving())
        Ar << BitMask;
}

// UBoolProperty::ImportText, 0x3ea3a0. Reads one value from text. The result is the text behind it,
// or 0 if it does not fit.
const TCHAR *UBoolProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    TCHAR Temp[TOKEN_SIZE];
    Buffer = ReadToken(Buffer, Temp, TOKEN_SIZE, 0);
    if (!Buffer)
        return 0;
    if (appStricmp(Temp, L"1") == 0 || appStricmp(Temp, L"True") == 0
        || appStricmp(Temp, GTrue) == 0)
        *(BITFIELD *)Data |= BitMask;
    else if (appStricmp(Temp, L"0") == 0 || appStricmp(Temp, L"False") == 0
             || appStricmp(Temp, GFalse) == 0)
        *(BITFIELD *)Data &= ~BitMask;
    else
        return 0;
    return Buffer;
}

// UBoolProperty::Link, 0x3ed7c0. Takes the next bit of the field of the variable before it, if the
// owner allows that, or the first bit of a new field.
void UBoolProperty::Link(FArchive &Ar, UProperty *Previous)
{
    UBoolProperty *PreviousBool = Cast<UBoolProperty>(Previous);
    if (GetOuterUField()->MergeBools() && PreviousBool && PreviousBool->BitMask << 1) {
        Offset = Previous->Offset;
        BitMask = PreviousBool->BitMask << 1;
    } else {
        Offset = Align(GetOuterUField()->GetPropertiesSize(), sizeof(BITFIELD));
        BitMask = 1;
    }
    ElementSize = sizeof(BITFIELD);
}
