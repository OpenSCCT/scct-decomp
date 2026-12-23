// Work item 0150: Versus RVA 0x402b0-0x40540 (Core: FArray, FString, UObject,
// UStruct helpers). Unreal Engine 2 builds with 4-byte structure packing (/Zp4).
//   0x402b0 FArray::InsertZeroed   LTCG: this on the stack, ret 0x10
//   0x40310 FString::Right         plain thiscall (vc70 /O2 /Gy /GX)
//   0x40370 FString::Caps          LTCG: this in ESI
//   0x40430 UObject event 0x13d    LTCG: this in ESI (neutral name)
//   0x40450 UObject::IsProbing     plain thiscall (vc70 /O2 /Gy)
//   0x404a0 UStruct::StructCompare LTCG: this in EAX, B in EBX
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "field_iterator.h"
#include "field.h"

#pragma pack(push, 4)
typedef unsigned __int64 QWORD;

extern "C" __declspec(dllimport) void* __cdecl memmove(void* Dest, const void* Src, unsigned int Count);

inline void appMemzero(void* Dest, INT Count)
{
    BYTE* D = (BYTE*)Dest;
    for (INT i = 0; i < Count; i++) D[i] = 0;
}

inline TCHAR appToUpper(TCHAR c)
{
    return (c < 'a' || c > 'z') ? c : c - ('a' - 'A');
}

template<class T> inline T Clamp(T X, T Min, T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

class FArray
{
public:
    void* Data;
    INT ArrayNum;
    INT ArrayMax;
    __declspec(noinline) void Insert(INT Index, INT Count, INT ElementSize);
    __declspec(noinline) void InsertZeroed(INT Index, INT Count, INT ElementSize);
};

// RVA 0x4450, reproduced here only so the link gives it its EAX/EBX convention
// (matched separately in item_0003_ltcg).
void FArray::Insert(INT Index, INT Count, INT ElementSize)
{
    INT OldNum = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax)
    {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, (const TCHAR*)L"FArray::Insert");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, (const TCHAR*)L"FArray");
    }
    memmove((BYTE*)Data + (Index + Count) * ElementSize,
            (BYTE*)Data + Index * ElementSize,
            (OldNum - Index) * ElementSize);
}

// RVA 0x402b0
void FArray::InsertZeroed(INT Index, INT Count, INT ElementSize)
{
    Insert(Index, Count, ElementSize);
    appMemzero((BYTE*)Data + Index * ElementSize, Count * ElementSize);
}

class FString : protected FArray
{
public:
    FString(const TCHAR* In);
    FString(const FString& Other);
    ~FString();
    const TCHAR* operator*() const
    {
        return ArrayNum ? (const TCHAR*)Data : L"";
    }
    TCHAR& operator[](INT i) { return ((TCHAR*)Data)[i]; }
    INT Len() const
    {
        return ArrayNum ? ArrayNum - 1 : 0;
    }
    FString Right(INT Count) const;
    __declspec(noinline) FString Caps() const;
};

// RVA 0x40310
FString FString::Right(INT Count) const
{
    return FString(**this + Len() - Clamp(Count, 0, Len()));
}

// RVA 0x40370
FString FString::Caps() const
{
    FString New(**this);
    for (INT i = 0; i < ArrayNum; i++)
        New[i] = appToUpper(New[i]);
    return New;
}

struct FStateFrame
{
    BYTE unk_0[0x1c];
    QWORD ProbeMask;        // +0x1c
};

class UFunction;

// RVA 0x40430
__declspec(noinline) void UObject::eventEndState()
{
    ProcessEvent(FindFunctionChecked(NAME_EndState), 0);
}

// RVA 0x40450
UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.GetIndex() < NAME_ProbeFirst
        || ProbeName.GetIndex() >= NAME_ProbeEnd
        || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}

class UStruct;
class UClass;

class UProperty : public UField
{
public:
    virtual void CleanupDestroyed(BYTE *Data);
    virtual void Link(FArchive &Ar, UProperty *Previous);
    virtual UBOOL Identical(const void *A, const void *B);

    short ArrayDim;         // +0x30
    short ElementSize;      // +0x32
    DWORD PropertyFlags;    // +0x34
    FName Category;         // +0x38
    INT Offset;             // +0x3c
};

class UStruct : public UField
{
public:
    virtual UStruct* GetInheritanceSuper();
    virtual void Slot28();
    virtual UBOOL Identical(const void* A, const void* B);
    UField* Children;       // +0x30
    __declspec(noinline) UBOOL StructCompare(const void* A, const void* B);
};

class UClass : public UStruct
{
public:
    virtual UStruct* GetInheritanceSuper();
    virtual void Slot28();
    virtual UBOOL Identical(const void* A, const void* B);
BYTE unk_34[0x88 - 0x34];
    DWORD ClassFlags;       // +0x88
};

// RVA 0x1f850, reproduced here only so the link passes the iterator in ESI
// (it belongs to another item).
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

// RVA 0x404a0
UBOOL UStruct::StructCompare(const void* A, const void* B)
{
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(this); It; ++It)
        for (INT i = 0; i < It->ArrayDim; i++)
        {
            INT Ofs = It->Offset + i * It->ElementSize;
            if (!It->Identical((BYTE*)A + Ofs, B ? (BYTE*)B + Ofs : 0))
                return 0;
        }
    return 1;
}
#pragma pack(pop)

// Scaffolding for the link, not part of the unit.
void Escape(void*);
void Driver_402b0(FArray* A, INT I, INT C, INT E) { Escape(&GMalloc); A->InsertZeroed(I, C, E); A->InsertZeroed(C, I, E); }
void Driver_40370(FString* S) { FString T = S->Caps(); Escape(&T); }
void Driver_40430(UObject* O) { O->eventEndState(); }
void Driver_404a0(UStruct* S, void* A, void* B) { Escape((void*)S->StructCompare(A, B)); }
