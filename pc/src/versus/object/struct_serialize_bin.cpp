// Work item 0132: Versus RVA 0x3c4d0, UStruct::SerializeBin (UE2 UnClass.cpp, LTCG code).
// Vtable slot 29 (+0x74) of UStruct/UState/UClass/UFunction. Calls
// TFieldIterator<UProperty, CLASS_IsAUProperty>::IterateToNext (RVA 0x1f850, this in ESI).
// Old packages (ArVer < 0x73) of the TerrainInfo-like "DecorationLayer" struct skip the
// LitDirectional and DisregardTerrainLighting members that were added later.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "field_iterator.h"

enum
{
    CPF_Native     = 0x00001000,
    CPF_Transient  = 0x00002000,
    CPF_NoSaveTrans = 0x20000000,   // neutral name; skipped when saving or transacting
};

extern "C" __declspec(dllimport) INT __cdecl wcscmp(const TCHAR *, const TCHAR *);
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }

template <class T> class TArray
{
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    T &operator()(INT i) { return Data[i]; }
};

#include "../core/name_table.h"
#include "field.h"

class UClass;
class UStruct;
class UProperty : public UField
{
public:
    SWORD ArrayDim;         // +0x30
    SWORD ElementSize;      // +0x32
    DWORD PropertyFlags;    // +0x34
    BYTE unk_38[4];
    INT Offset;             // +0x3c
      virtual void V27(); virtual void V28();
    virtual void V29();
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes);
};
class UStruct : public UField
{
public:
    UField *Children;       // +0x30
    UStruct *GetInheritanceSuper();
    void SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes);
};

class UClass : public UStruct
{
public:
    BYTE unk_34[0x88 - 0x34];
    DWORD ClassFlags;       // +0x88
};

// RVA 0x1f850, bound separately (published with item 0098); defined so the link
// gives it its retail register convention (this in ESI).
template <class T, DWORD ClassFlag>
void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->Class->ClassFlags & ClassFlag)
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

void UStruct::SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes)
{
    INT StartPos = Ar.Tell() + MaxReadBytes;
    UBOOL OldDecorationLayer = Ar.Ver() < 0x73 && appStrcmp(GetName(), L"DecorationLayer") == 0;
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(this); It; ++It)
    {
        UProperty *Property = *It;
        FName PropertyName = Property->Name;
        if (OldDecorationLayer
            && (appStrcmp(*PropertyName, L"LitDirectional") == 0
                || appStrcmp(*PropertyName, L"DisregardTerrainLighting") == 0))
            continue;
        if (Property->PropertyFlags & CPF_Native)
            continue;
        if ((Property->PropertyFlags & CPF_Transient) && Ar.IsPersistent())
            continue;
        if ((Property->PropertyFlags & CPF_NoSaveTrans) && (Ar.IsSaving() || Ar.IsTrans()))
            continue;
        for (INT Index = 0; Index < Property->ArrayDim; Index++)
        {
            if (Ar.Ver() < 0x76 && MaxReadBytes && Ar.IsLoading() && Ar.Tell() >= StartPos)
                continue;
            Property->SerializeItem(Ar, Data + Property->Offset + Index * Property->ElementSize, 0);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_3c4d0(UStruct *S, FArchive &Ar, BYTE *Data, INT Max)
{
    void (UStruct::*Fn)(FArchive &, BYTE *, INT) = &UStruct::SerializeBin;
    Escape(&Fn);
    Escape(&FName::Names);
    S->SerializeBin(Ar, Data, Max);
}
