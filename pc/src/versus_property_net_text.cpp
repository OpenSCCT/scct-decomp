// versus_property_net_text.cpp -- network and text members of the script property classes
#include "versus_property_text.h"

// UBoolProperty::NetSerializeItem: one bit on the wire.
UBOOL UBoolProperty::NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const
{
    BYTE Value = (*(DWORD *)Data & BitMask) != 0;
    Ar.SerializeBits(&Value, 1);
    if (Value)
        *(DWORD *)Data |= BitMask;
    else
        *(DWORD *)Data &= ~BitMask;
    return 1;
}

// UObjectProperty::NetSerializeItem
UBOOL UObjectProperty::NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const
{
    return Map->SerializeObject(Ar, PropertyClass, *(UObject **)Data);
}

// UFixedArrayProperty::ImportText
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

