// Work item 0129: Versus RVA 0x3b9b0-0x3bd38 (Core UnClass.h FPropertyTag).
// Both functions come from the LTCG link and take arguments in registers:
//   0x3b9b0 FPropertyTag::FPropertyTag (tag in ESI, Property in ECX)
//   0x3bb30 operator<<(FArchive&, FPropertyTag&) (Ar in ESI, Tag in EDI)
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/name.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

enum { NAME_SIZE = 64 };

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    T &operator()(INT i) { return Data[i]; }
};

#include "../core/name_table.h"
#include "field.h"

// Counts the bytes serialized into it; constructor at 0x3b8d0 (LTCG: this in
// EAX, source archive in EDX). That constructor belongs to work item 0128 and is
// defined here only so the link gives it its retail register convention.
class FArchiveCountMem : public FArchive
{
public:
    FArchiveCountMem(FArchive *InSrc);
    INT GetNum() { return Num; }
protected:
    INT Num;
    FArchive *Src;
};

FArchiveCountMem::FArchiveCountMem(FArchive *InSrc)
    : Num(0), Src(InSrc)
{
    ArIsSaving = Src ? Src->ArIsSaving : 0;
    ArIsPersistent = Src ? Src->ArIsPersistent : 0;
}

class UClass;

class UStruct : public UField
{
public:
    BYTE unk_30[0x58 - 0x30];
};

class UClass : public UStruct
{
public:
};

class UProperty : public UField
{
public:
    // Vtable slots used here; the rest are placeholders.
      virtual void V6C(); virtual void V70();
    virtual void V74();
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const; // +0x78
    virtual void V7C(); virtual void V80(); virtual void V84(); virtual void V88();
    virtual void V8C(); virtual void V90(); virtual void V94(); virtual void V98();
    virtual BYTE GetID() const;                                                   // +0x9c
    BYTE unk_30[0x58 - 0x30];
};

class UBoolProperty : public UProperty
{
public:
    BITFIELD BitMask;       // 0x58
    static UClass PrivateStaticClass; // 0x10cc8a70
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStructProperty : public UProperty
{
public:
    UStruct *Struct;        // 0x58
    static UClass PrivateStaticClass; // 0x10cc9448
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// UObject::IsA
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

template <class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

#include "property_tag.h"

// RVA 0x3b9b0
FPropertyTag::FPropertyTag(FArchive &InSaveAr, UProperty *Property, INT InIndex, BYTE *Value)
    : Type(Property->GetID())
    , Info(Property->GetID())
    , Name(Property->GetFName())
    , ItemName(NAME_None)
    , Size(0)
    , ArrayIndex(InIndex)
{
    // Handle structs.
    UStructProperty *StructProperty = Cast<UStructProperty>(Property);
    if (StructProperty)
        ItemName = StructProperty->Struct->GetFName();

    // Set size.
    FArchiveCountMem ArCount(&InSaveAr);
    SerializeTaggedProperty(ArCount, Property, Value, 0, 0);
    Size = ArCount.GetNum();

    // Update info bits.
    Info |=
        (  Size == 1     ? 0x00
         : Size == 2     ? 0x10
         : Size == 4     ? 0x20
         : Size == 12    ? 0x30
         : Size == 16    ? 0x40
         : Size <= 255   ? 0x50
         : Size <= 65536 ? 0x60
         :                 0x70);
    UBoolProperty *Bool = Cast<UBoolProperty>(Property);
    if (ArrayIndex || (Bool && (*(BITFIELD *)Value & Bool->BitMask)))
        Info |= 0x80;
}

// RVA 0x3bb30
FArchive &operator<<(FArchive &Ar, FPropertyTag &Tag)
{
    BYTE SizeByte;
    _WORD SizeWord;
    INT SizeInt;

    // Name.
    Ar << Tag.Name;
    if (Tag.Name == NAME_None)
        return Ar;
    appStrcpy(FPropertyTag_PrevTag, *Tag.Name);

    // Packed info byte.
    Ar << Tag.Info;
    Tag.Type = Tag.Info & 0x0f;
    if (Tag.Type == NAME_StructProperty)
        Ar << Tag.ItemName;

    // Size.
    switch (Tag.Info & 0x70) {
    case 0x00: Tag.Size = 1; break;
    case 0x10: Tag.Size = 2; break;
    case 0x20: Tag.Size = 4; break;
    case 0x30: Tag.Size = 12; break;
    case 0x40: Tag.Size = 16; break;
    case 0x50: SizeByte = Tag.Size; Ar << SizeByte; Tag.Size = SizeByte; break;
    case 0x60: SizeWord = Tag.Size; Ar << SizeWord; Tag.Size = SizeWord; break;
    case 0x70: SizeInt = Tag.Size; Ar << SizeInt; Tag.Size = SizeInt; break;
    }

    // Array index, packed in one to four bytes.
    if ((Tag.Info & 0x80) && Tag.Type != NAME_BoolProperty) {
        BYTE B = (Tag.ArrayIndex <= 127) ? (Tag.ArrayIndex)
               : (Tag.ArrayIndex <= 16383) ? (Tag.ArrayIndex >> 8) + 0x80
               : (Tag.ArrayIndex >> 24) + 0xC0;
        Ar << B;
        if ((B & 0x80) == 0) {
            Tag.ArrayIndex = B;
        } else if ((B & 0xC0) == 0x80) {
            BYTE C = Tag.ArrayIndex & 255;
            Ar << C;
            Tag.ArrayIndex = ((INT)(B & 0x7F) << 8) + ((INT)C);
        } else {
            BYTE C = Tag.ArrayIndex >> 16;
            BYTE D = Tag.ArrayIndex >> 8;
            BYTE E = Tag.ArrayIndex;
            Ar << C << D << E;
            Tag.ArrayIndex = ((INT)(B & 0x3F) << 24) + ((INT)C << 16) + ((INT)D << 8) + ((INT)E);
        }
    } else {
        Tag.ArrayIndex = 0;
    }
    return Ar;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
FArchive &Driver_3bb30(FArchive &Ar, FPropertyTag &Tag) { Escape(&FName::Names); Escape(FPropertyTag_PrevTag); return Ar << Tag; }
void Use(FPropertyTag *);
void Driver_3b9b0(FArchive &Ar, UProperty *P, INT Index, BYTE *Value)
{
    Escape(&UStructProperty::PrivateStaticClass);
    Escape(&UBoolProperty::PrivateStaticClass);
    FPropertyTag Tag(Ar, P, Index, Value);
    Use(&Tag);
}
