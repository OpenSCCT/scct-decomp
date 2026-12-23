// texture_lazy_arrays_load.cpp -- mip data that is loaded when it is needed: loading and
// destruction
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_count.h"
#include "../core/array_remove.h"
#include "../core/lazy_array.h"

#pragma pack(push, 4)

class UObject;

inline void *operator new(unsigned int, void *Mem) { return Mem; }

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

// TArray<BYTE>::~TArray is out of line at 0xf250 (another object).

// operator<<
FArchive &operator<<(FArchive &Ar, TArray<BYTE> &A)
{
    A.CountBytes(Ar);
    Ar << AR_INDEX(A.ArrayNum);
    if (Ar.IsLoading()) {
        A.ArrayMax = A.ArrayNum;
        if (A.Data == 0) {
            if (A.ArrayNum)
                A.Data = GMalloc->Malloc(A.ArrayNum, L"operator<<(TArray)");
            else
                return Ar;
        } else {
            if (A.ArrayNum) {
                A.Realloc(1);
            } else {
                A.ArrayNum = 0;
                A.ArrayMax = 0;
                GMalloc->Free(A.Data);
                A.Data = 0;
                return Ar;
            }
        }
    }
    Ar.Serialize(A.Data, A.ArrayNum);
    return Ar;
}

// TLazyArray<BYTE>::~TLazyArray
template <> TLazyArray<BYTE>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}

// TLazyArray<BYTE>::Load
template <> void TLazyArray<BYTE>::Load()
{
    if (SavedPos > 0) {
        INT PushedPos = SavedAr->Tell();
        SavedAr->Seek(SavedPos);
        *SavedAr << (TArray<BYTE> &)*this;
        SavedPos *= -1;
        SavedAr->Seek(PushedPos);
    }
}

struct FElement12 { INT V[3]; };
// Part element contents are unknown (their arrays only matter here).
struct FElement4 { INT V; };

// 0xa4-byte element; only the two trailing arrays need destruction.
struct FUnnamedElement_a9000
{
    BYTE Header[0x8c];
    TArray<FElement12> A;     // +0x8c
    TArray<FElement4> B;    // +0x98
};

// TArray<FUnnamedElement_a9000>::~TArray
template <> TArray<FUnnamedElement_a9000>::~TArray()
{
    Remove(0, ArrayNum);
}

// Recorded from another file. This copy is here for the link.
template <> TArray<FElement12>::~TArray()
{
    Remove(0, ArrayNum);
}
template <> TArray<FElement4>::~TArray()
{
    Remove(0, ArrayNum);
}

// Recorded from another file. This copy is here for the link.
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&I.Value, 4);
    } else {
        INT Original = I.Value;
        DWORD V = Original >= 0 ? Original : -Original;
        BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40) {
            V >>= 6;
            BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B1;
            if (B1 & 0x80) {
                V >>= 7;
                BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B2;
                if (B2 & 0x80) {
                    V >>= 7;
                    BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                    Ar << B3;
                    if (B3 & 0x80) {
                        V >>= 7;
                        BYTE B4 = V;
                        Ar << B4;
                        I.Value = B4;
                    }
                    I.Value = (I.Value << 7) + (B3 & 0x7f);
                }
                I.Value = (I.Value << 7) + (B2 & 0x7f);
            }
            I.Value = (I.Value << 7) + (B1 & 0x7f);
        }
        I.Value = (I.Value << 6) + (B0 & 0x3f);
        if (B0 & 0x80)
            I.Value = -I.Value;
    }
    return Ar;
}

#pragma pack(pop)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
// A local array of lazy arrays is destroyed through the EH vector destructor
// iterator, which takes the destructor's address, so it keeps its thiscall form.
void Driver_a8df0(TLazyArray<BYTE> *L)
{
    TLazyArray<BYTE> Local[2];
    Escape(Local);
}
FArchive &Driver_a8ea0(FArchive &Ar, char *Owner)
{
    Escape(&GMalloc);
    return Ar << *(TArray<BYTE> *)(Owner + 0x10);
}
void Driver_TPairArray_dtor(TArray<FUnnamedElement_a9000> *A, TArray<FUnnamedElement_a9000> *B)
{
    A->~TArray();
    B->~TArray();
}
void Driver_a8fb0(TArray<FUnnamedElement_a9000> *A, INT i, INT n)
{
    A->Remove(i, n);
    A->Remove(i + 1, n);
}
