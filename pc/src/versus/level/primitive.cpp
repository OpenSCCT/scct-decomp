// Work item w3 0165: Versus RVA 0xcc270-0xcc4be.
//  0xcc270 UPrimitive::GetEncroachExtent  (vc71 /O2 /Gy)
//  0xcc2d0 UPrimitive::GetEncroachCenter  (vc71 /O2 /Gy)
//  0xcc330 UStaticMeshInstance::Serialize (LTCG object, VC7.0 /GL)
//  0xcc430 TArray<FUnnamedElem_cd430>::Empty(Slack), this in ESI (LTCG)
//  0xcc470 TSArray<FUnnamedElem_cc470>::Add(Count), Count in EAX, this in ESI (LTCG)
// Element types are not named anywhere in the binary; names are neutral, after an RVA.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_count.h"
#include "../core/array_clear.h"

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

inline void *operator new(unsigned int, void *Mem) { return Mem; }

template <class T> inline void *operator new(unsigned int Size, TArray<T> &A)
{
    INT Index = A.FArray::Add(1, sizeof(T));
    return &A(Index);
}

inline FArchive &operator<<(FArchive &Ar, FColor &Color)
{
    return Ar << Color.R << Color.G << Color.B << Color.A;
}

#include "../static_mesh/elements.h"
#include "../object/object.h"
#include "primitive.h"

class FUnnamedArray_a128d0 : public TArray<FUnnamedElem_a128d0>
{
public:
    FUnnamedArray_a128d0() {}
    __declspec(noinline) ~FUnnamedArray_a128d0();           // RVA 0xcc5b0
    __declspec(noinline) void Empty(INT Slack);             // RVA 0xcce40
    __declspec(noinline) void Remove(INT Index, INT Count); // RVA 0xcc6c0
};

class FUnnamedArray_a4770 : public TArray<FUnnamedElem_a4770>
{
public:
    __declspec(noinline) void Empty(INT Slack);             // RVA 0xcc570
};

// Unnamed global at 0x10c946cc (field 0x68 is the target platform, see 0x10770).
struct UnnamedPlatformInfo_c946cc
{
    char unk_0[0x80];
    INT Unknown80;
};
extern UnnamedPlatformInfo_c946cc *GPlatformInfo;

class UStaticMeshInstance : public UObject
{
public:
    FUnnamedArray_a4770 Arr28;  // +0x28
    INT Unknown34;              // +0x34
    TArray<FColor> ColorStream; // +0x38
    INT Unknown44, Unknown48;   // +0x44
    DWORD Unknown4c;            // +0x4c
    virtual void Serialize(FArchive &Ar);
};

FArchive &operator<<(FArchive &Ar, TArray<FColor> &A);              // RVA 0xf48e0
FArchive &operator<<(FArchive &Ar, FUnnamedArray_a128d0 &A);        // RVA 0xccd50
FArchive &operator<<(FArchive &Ar, FUnnamedArray_a4770 &A);         // RVA 0xcc820

// RVA 0xcc330
void UStaticMeshInstance::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (Ar.Ver() < 0x70) {
        FUnnamedArray_a128d0 OldData;
        Ar << OldData;
    } else {
        Ar << ColorStream << Unknown4c;
    }
    if (Ar.Ver() >= 0x6e) {
        if (Ar.Ver() < 0xa0) {
            Ar << Arr28;
            if (GPlatformInfo->Unknown80 == 1 || GPlatformInfo->Unknown80 == 2 || GPlatformInfo->Unknown80 == 3)
                Arr28.Empty(0);
        } else if (GPlatformInfo->Unknown80 != 1 && GPlatformInfo->Unknown80 != 2 && GPlatformInfo->Unknown80 != 3) {
            Ar << Arr28;
        }
    }
}

// ---- UPrimitive encroachment helpers (Engine, UnPrim.cpp). ----
class AActor;

// RVA 0xcc270
FVector UPrimitive::GetEncroachExtent(AActor *Owner)
{
    return GetCollisionBoundingBox(Owner).GetExtent();
}

// RVA 0xcc2d0
FVector UPrimitive::GetEncroachCenter(AActor *Owner)
{
    return GetCollisionBoundingBox(Owner).GetCenter();
}

// A simple array with only Data and Num (neutral name, as in 0x11a70).
class FSArray
{
public:
    void *Data;
    INT ArrayNum;
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        ArrayNum += Count;
        if (Data == 0)
            Data = ArrayNum * ElementSize > 0 ? GMalloc->Malloc(ArrayNum * ElementSize,
                L"FSArray::Add") : 0;
        else
            Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, L"FSArray");
        return Index;
    }
};
template <class T> class TSArray : public FSArray
{
public:
    INT Add(INT Count) { return FSArray::Add(Count, sizeof(T)); }
};

// 0x1c-byte element of the array destroyed by 0xa7f6a0 (this on the stack).
struct FUnnamedElem_a7f6a0
{
    INT V[7];
    __declspec(noinline) ~FUnnamedElem_a7f6a0();
};
class FUnnamedArray_a7f6a0 : public TArray<FUnnamedElem_a7f6a0>
{
public:
    __declspec(noinline) ~FUnnamedArray_a7f6a0();           // RVA 0xa7f6a0
};

// 32-byte element; its destructor (0xcd430, this in EAX) destroys the array at +4.
struct FUnnamedElem_cd430
{
    INT Header;
    FUnnamedArray_a7f6a0 List;
    INT Rest[4];
    __declspec(noinline) ~FUnnamedElem_cd430();
};

struct FUnnamedElem_cc470 { DWORD Fields[2]; };

// RVA 0xcc430
template <> __declspec(noinline) void TArray<FUnnamedElem_cd430>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FUnnamedElem_cd430();
    FArray::Empty(sizeof(FUnnamedElem_cd430), Slack);
}

// RVA 0xcc470
template <> __declspec(noinline) INT TSArray<FUnnamedElem_cc470>::Add(INT Count)
{
    return FSArray::Add(Count, sizeof(FUnnamedElem_cc470));
}

// ---- Stand-ins for out-of-unit callees, defined so the LTCG link gives them
// their retail register conventions. Not part of the unit. ----
void External_Scaffold(void *);
void External_Scaffold2(void *, void *);
__declspec(noinline) FUnnamedElem_a128d0::FUnnamedElem_a128d0() {}
__declspec(noinline) FUnnamedElem_a128d0::~FUnnamedElem_a128d0() { Colors.Empty(0); }
__declspec(noinline) FUnnamedElem_a4770::FUnnamedElem_a4770() { External_Scaffold(this); }
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FUnnamedElem_a4770 &E) { External_Scaffold2(&Ar, &E); return Ar; }
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&I.Value, 4);
        return Ar;
    }
    BYTE B0 = (BYTE)I.Value;
    Ar << B0;
    I.Value = B0;
    return Ar;
}
void FUnnamedArray_a128d0::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FUnnamedElem_a128d0();
    FArray::Remove(Index, Count, sizeof(FUnnamedElem_a128d0));
}
FUnnamedArray_a128d0::~FUnnamedArray_a128d0() { Remove(0, ArrayNum); }
void FUnnamedArray_a128d0::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FUnnamedElem_a128d0();
    FArray::Empty(sizeof(FUnnamedElem_a128d0), Slack);
}
void FUnnamedArray_a4770::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FUnnamedElem_a4770();
    FArray::Empty(sizeof(FUnnamedElem_a4770), Slack);
}
__declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<FColor> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(&((FColor *)A.Data)[A.FArray::Add(1, sizeof(FColor))]) FColor;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FUnnamedArray_a128d0 &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++) {
            FUnnamedElem_a128d0 &E = *new(&A(A.FArray::Add(1, sizeof(FUnnamedElem_a128d0)))) FUnnamedElem_a128d0;
            Ar << E.Colors << E.Value;
        }
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i).Colors << A(i).Value;
    }
    return Ar;
}
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FUnnamedArray_a4770 &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(A) FUnnamedElem_a4770;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

FUnnamedElem_cd430::~FUnnamedElem_cd430() {}
FUnnamedElem_a7f6a0::~FUnnamedElem_a7f6a0() { External_Scaffold(this); }
FUnnamedArray_a7f6a0::~FUnnamedArray_a7f6a0()
{
    INT Count = ArrayNum;
    for (INT i = 0; i < Count; i++)
        (&(*this)(i))->~FUnnamedElem_a7f6a0();
    FArray::Remove(0, Count, sizeof(FUnnamedElem_a7f6a0));
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
extern "C" void Driver_cc330(UStaticMeshInstance *M, FArchive *Ar)
{
    Escape(&GMalloc);
    Escape(&GPlatformInfo);
    M->UStaticMeshInstance::Serialize(*Ar);
    Escape(M);
}
void Use(INT);
extern "C" void Driver_cc430(TArray<FUnnamedElem_cd430> *A, INT N, TArray<FUnnamedElem_cd430> *B) { Escape(&GMalloc); A->Empty(N); B->Empty(0); }
extern "C" void Driver_cc470(TSArray<FUnnamedElem_cc470> *A, INT N, TSArray<FUnnamedElem_cc470> *B) { Escape(&GMalloc); Use(A->Add(N)); Use(B->Add(1)); }
