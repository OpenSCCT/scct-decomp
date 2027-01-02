// script_map_property.cpp -- UMapProperty: a map; nothing but its declaration works
#include "property.h"
#include "class.h"
#include "../core/align.h"
#include "../core/output_device.h"

// UMapProperty::Identical, 0x3e9aa0. Maps always count as equal.
UBOOL UMapProperty::Identical(const void *A, const void *B) const
{
    return 1;
}

// UMapProperty::SerializeItem, 0x3e9ab0. Reads and writes nothing.
void UMapProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
}

// UMapProperty::ExportCppItem, 0x3e9ac0. Writes the name of the C++ type.
void UMapProperty::ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const
{
    Out.Log(L"TMap<");
    Key->ExportCppItem(Out, 0);
    Out.Log(L",");
    Value->ExportCppItem(Out, 0);
    Out.Log(L">");
}

// UMapProperty::ExportTextItem, 0x3e9b10. Writes nothing.
void UMapProperty::ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const
{
}

// UMapProperty::ImportText, 0x3e9b20. Reads nothing.
const TCHAR *UMapProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    return Buffer;
}

// UMapProperty::CopySingleValue, 0x3e9b30. Copies nothing.
void UMapProperty::CopySingleValue(void *Dest, void *Src, UObject *Obj) const
{
}

// UMapProperty::DestroyValue, 0x3e9b40. Releases nothing.
void UMapProperty::DestroyValue(void *Dest) const
{
}

// UMapProperty::Link, 0x3eac50. Sets the size of an element and the place of the value behind what
// its owner holds so far.
void UMapProperty::Link(FArchive &Ar, UProperty *Previous)
{
    Ar.Preload(Key);
    Key->Link(Ar, 0);
    Ar.Preload(Value);
    Value->Link(Ar, 0);
    ElementSize = 0x14;
    Offset = Align(GetOuterUField()->GetPropertiesSize(), 4);
    if (!(PropertyFlags & CPF_Native))
        PropertyFlags |= CPF_NeedCtorLink;
}

// UMapProperty::Serialize, 0x3eacc0. Reads or writes the property itself.
void UMapProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << (UObject *&)Key << (UObject *&)Value;
}
