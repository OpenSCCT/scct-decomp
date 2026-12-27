// Work item 0135: UClass::Destroy and UClass::PostLoad (RVA 0x3d010-0x3d142).
// Slots 9 and 8 of the UClass vtable at 0x30d838.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "object.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"
#include "property_base.h"
#include "uclass.h"

extern "C" unsigned int wcslen(const TCHAR *);
void appMemcpy(void *Dest, const void *Src, INT Count);

// Defined here so the link gives it retail's register convention (0x4750).
FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) { ArrayNum = 0; ArrayMax = 0; GMalloc->Free(Data); Data = 0; }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

// Called with no arguments when the class has flag 0x100 (unidentified).
void UnnamedFunction_16f70();

inline void *operator new(unsigned int, void *P) { return P; }

void UClass::Destroy()
{
    NetFields.Empty();
    Dependencies.Empty();
    PackageImports.Empty();
    if (Defaults.Num())
    {
        BYTE *Data = (BYTE *)Defaults.Data;
        for (UProperty *P = ConstructorLink; P; P = P->ConstructorLinkNext)
            P->DestroyValue(Data + P->Offset);
        Defaults.Empty();
    }
    DefaultPropText = L"";
    UState::Destroy();
}

void UClass::PostLoad()
{
    ObjectFlags |= 0x20000000;
    if (ObjectFlags & 0x100)
        UnnamedFunction_16f70();
    Bind();
    UObject *Super = SuperField;
    if (Super && (Super->ObjectFlags & 0x01000000))
    {
        Super->ObjectFlags &= ~0x21000000;
        Super->PostLoad();
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_3d010(UClass *C) { Escape(&GMalloc); ::new (C) UClass; C->UClass::Destroy(); }
void Driver_3d100(UClass *C) { C->UClass::PostLoad(); }
