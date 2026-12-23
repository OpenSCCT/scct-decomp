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

// Script bytecode buffer at UStruct+0x3c: SCCT's FSArray (data pointer and
// count, no capacity; allocation tags L"FSArray" and L"FSArray::Add").
struct FSArray
{
    BYTE* Data;
    INT Num;

    void Empty()
    {
        Num = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
    }
    INT Add(INT Count);
};

// RVA 0x3e040 (work item 0139; defined here so the LTCG link sees it).
__declspec(noinline) INT FSArray::Add(INT Count)
{
    INT Index = Num;
    Num += Count;
    if (Data == 0) {
        Data = Num > 0 ? (BYTE*)GMalloc->Malloc(Num, L"FSArray::Add") : 0;
    } else {
        Data = (BYTE*)GMalloc->Realloc(Data, Num, L"FSArray");
    }
    return Index;
}

class UProperty : public UField
{
public:
    virtual void DestroyValue(void* Dest);
    virtual void Link(FArchive& Ar, UBOOL Props);
    virtual void vf29();
    virtual void vf30();
    virtual void DestroyStructData(BYTE* Data);
    virtual void SerializeExpr(INT& iCode, FArchive& Ar);
    BYTE unk_30[0x3c - 0x30];
    INT Offset;
    BYTE PropPad2[0x4c - 0x40];
    UProperty* PropertyLinkNext;
};

class UStruct : public UField
{
public:
    virtual void DestroyValue(void* Dest);
    virtual void Link(FArchive& Ar, UBOOL Props);
    virtual void vf29();
    virtual void vf30();
    virtual void DestroyStructData(BYTE* Data);
    virtual void SerializeExpr(INT& iCode, FArchive& Ar);
    UStruct();
    void Destroy();
    void Serialize(FArchive& Ar);

    UObject* Field30;        // 0x30
    INT Field34;             // 0x34
    FName FriendlyName;      // 0x38
    FSArray Script;          // 0x3c
    UObject* Field44;        // 0x44
    UObject* Field48;        // 0x48
    INT Field4C;             // 0x4c
    INT Field50;             // 0x50
    BYTE unk_54[4];
    UProperty* PropertyLink; // 0x58
};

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
    Ar << Field44;
    Ar << Field30;
    Ar << FriendlyName;
    if (Ar.Ver() >= 120)
        Ar << Field48;
    Ar.ByteOrderSerialize(&Field50, sizeof(Field50));
    Ar.ByteOrderSerialize(&Field4C, sizeof(Field4C));
    INT ScriptSize = Script.Num;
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
void UStruct::DestroyStructData(BYTE* Data)
{
    for (UProperty* P = PropertyLink; P; P = P->PropertyLinkNext)
        P->DestroyValue(Data + P->Offset);
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void*);
void* operator new(unsigned int);
UStruct::UStruct() {}
void Driver_3ca80(FArchive& Ar) { Escape(&GMalloc); UStruct* S = new UStruct; S->Serialize(Ar); }
