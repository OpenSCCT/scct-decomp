// versus_core_property_tag.h -- the header stored before each property of a saved object (Versus)
#ifndef VERSUS_CORE_PROPERTY_TAG_H
#define VERSUS_CORE_PROPERTY_TAG_H

// The layout and the inline member follow the units versus-vd-3b9b0 and property-tag-serialize. The
// includer brings FArchive, FName, UProperty and UBoolProperty.

struct FPropertyTag {
    BYTE Type;
    BYTE Info;
    FName Name;
    FName ItemName;
    INT Size;
    INT ArrayIndex;

    FPropertyTag() {}
    FPropertyTag(FArchive &InSaveAr, UProperty *Property, INT InIndex, BYTE *Value);

    // Stores or loads the value itself. The tag holds the value of a boolean.
    void SerializeTaggedProperty(FArchive &Ar, UProperty *Property, BYTE *Value,
        INT MaxReadBytes, BYTE *Defaults)
    {
        if (Property->GetClass() == UBoolProperty::StaticClass()) {
            UBoolProperty *BoolProperty = (UBoolProperty *)Property;
            if (Ar.IsLoading()) {
                if (Info & 0x80)
                    *(DWORD *)Value |= BoolProperty->BitMask;
                else
                    *(DWORD *)Value &= ~BoolProperty->BitMask;
            }
        } else
            Property->SerializeItem(Ar, Value, MaxReadBytes);
    }

    __declspec(noinline) void SerializeTaggedPropertyCall(FArchive &Ar, UProperty *Property,
        BYTE *Value, INT MaxReadBytes);

    friend FArchive &operator<<(FArchive &Ar, FPropertyTag &Tag);
};

// The name of the last property read. It was a static of the function that saves a tag.
extern TCHAR FPropertyTag_PrevTag[64];                      // 0x10ccadb0

#endif
