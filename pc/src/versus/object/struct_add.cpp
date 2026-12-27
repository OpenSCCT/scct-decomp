// Work item 0133: UStruct methods (Unreal Engine 2 Core, Versus build).
// 0x3ca50 is UStruct::Destroy (UStruct vtable slot 9), 0x3ca80 is
// UStruct::Serialize (slot 10), 0x3cb90 is UStruct vtable slot 31 (a pass
// over the property link chain at +0x58; name is a neutral guess).
// Versus FArchive puts operator<<(UObject*&) at slot 6 and
// operator<<(FName&) at slot 7.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "field.h"
#include "property_base.h"
#include "../core/simple_array_add.h"
#include "struct.h"

// RVA 0x3e040 (work item 0139; defined here so the LTCG link sees it).
template <> __declspec(noinline) INT TSArray<BYTE>::Add(INT Count)
{
    return FSArray::Add(Count, sizeof(BYTE));
}

// RVA 0x3ca50
void UStruct::Destroy()
{
    Script.Empty();
    UField::Destroy();
}

// RVA 0x3ca80
void UStruct::Serialize(FArchive& Ar)
{
    UField::Serialize(Ar);
    Ar << *(UObject **)&SuperField;
    Ar << *(UObject **)&Next;
    Ar << *(UObject **)&ScriptText;
    Ar << *(UObject **)&Children;
    Ar << FriendlyName;
    if (Ar.Ver() >= 120)
        Ar << *(UObject **)&CppText;
    Ar.ByteOrderSerialize(&unk_50, sizeof(unk_50));
    Ar.ByteOrderSerialize(&unk_4c, sizeof(unk_4c));
    INT ScriptSize = Script.ArrayNum;
    Ar.ByteOrderSerialize(&ScriptSize, sizeof(ScriptSize));
    if (Ar.IsLoading()) {
        Script.Empty();
        if (ScriptSize)
            Script.Add(ScriptSize);
    }
    INT iCode = 0;
    while (iCode < ScriptSize)
        SerializeExpr(iCode, Ar);
    if (Ar.IsLoading())
        Link(Ar, 1);
}

// RVA 0x3cb90
void UStruct::CleanupDestroyed(BYTE* Data)
{
    for (UProperty* P = RefLink; P; P = P->NextRef)
        P->CleanupDestroyed(Data + P->Offset);
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void*);
void* operator new(unsigned int);
void Driver_3ca80(FArchive& Ar) { Escape(&GMalloc); UStruct* S = ::new UStruct; S->Serialize(Ar); }
