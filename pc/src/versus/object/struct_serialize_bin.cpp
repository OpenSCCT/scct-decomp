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
#include "../core/containers.h"

enum
{
    CPF_Native     = 0x00001000,
    CPF_Transient  = 0x00002000,
    CPF_NoSaveTrans = 0x20000000,   // neutral name; skipped when saving or transacting
};

extern "C" __declspec(dllimport) INT __cdecl wcscmp(const TCHAR *, const TCHAR *);
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }

#include "../core/name_table.h"
#include "field.h"
#include "property_base.h"
#include "uclass.h"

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
// Scaffolding for the link: an object, so that its functions are reached through the vtable.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_3c4d0(UStruct *S, FArchive &Ar, BYTE *Data, INT Max)
{
    Escape(&FName::Names);
    Escape(::new(S) UStruct);
}
