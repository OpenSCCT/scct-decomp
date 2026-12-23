// mesh_lazy_arrays.cpp -- lazy arrays of the bone influences and of words

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../core/mesh_records.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"
#include "../core/lazy_array.h"
#include "../core/lazy_array_load.h"
#include "../core/lazy_array_destroy.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

FArchive &SerializeIndex(FArchive &Ar, INT &Value);   // 0x1ea40, Ar in ESI, value in EDI

// The destructor of the word array belongs to another module, so it is only declared here.

template<> TArray<FSkeletalVertexInfluence>::~TArray()
{
    Remove(0, ArrayNum);
}
inline FArchive &operator<<(FArchive &Ar, FSkeletalVertexInfluence &S)
{
    return Ar << S.Weight << S.VertexIndex << S.BoneIndex;
}

FArchive &operator<<(FArchive &Ar, TArray<FSkeletalVertexInfluence> &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(FSkeletalVertexInfluence), A.ArrayMax * sizeof(FSkeletalVertexInfluence));
    if (Ar.ArIsLoading)
    {
        INT NewNum;
        SerializeIndex(Ar, NewNum);
        A.FArray::Empty(sizeof(FSkeletalVertexInfluence), NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(&A(A.FArray::Add(1, sizeof(FSkeletalVertexInfluence)))) FSkeletalVertexInfluence;
    }
    else
    {
        SerializeIndex(Ar, A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// An array of words, saved as one block.
FArchive &operator<<(FArchive &Ar, TArray<_WORD> &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(_WORD), A.ArrayMax * sizeof(_WORD));
    SerializeIndex(Ar, A.ArrayNum);
    if (Ar.ArIsLoading) {
        A.ArrayMax = A.ArrayNum;
        if (!A.Data) {
            if (!A.ArrayNum)
                return Ar;
            A.Data = GMalloc->Malloc(A.ArrayNum * sizeof(_WORD), L"operator<<(TArray)");
        } else if (A.ArrayNum) {
            A.FArray::Realloc(sizeof(_WORD));
        } else {
            A.ArrayNum = 0;
            A.ArrayMax = 0;
            GMalloc->Free(A.Data);
            A.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(A.Data, A.ArrayNum * sizeof(_WORD));
    return Ar;
}

template class TLazyArray<FSkeletalVertexInfluence>;
template class TLazyArray<_WORD>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
// SerializeIndex supplies the archive/index register convention.
__declspec(noinline) FArchive &SerializeIndex(FArchive &Ar, INT &Value)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving) {
        Ar.Serialize(&Value, sizeof(INT));
        return Ar;
    }
    DWORD V = Value >= 0 ? Value : -Value;
    unsigned char B0 = (unsigned char)((Value >= 0 ? 0 : 0x80) + (V < 0x40 ? V : (V & 0x3f) + 0x40));
    Value = 0;
    Ar.Serialize(&B0, 1);
    if (B0 & 0x40) {
        V >>= 6;
        unsigned char B1 = (unsigned char)(V < 0x80 ? V : (V & 0x7f) + 0x80);
        Ar.Serialize(&B1, 1);
        if (B1 & 0x80) {
            V >>= 7;
            unsigned char B2 = (unsigned char)(V < 0x80 ? V : (V & 0x7f) + 0x80);
            Ar.Serialize(&B2, 1);
            if (B2 & 0x80) {
                V >>= 7;
                unsigned char B3 = (unsigned char)(V < 0x80 ? V : (V & 0x7f) + 0x80);
                Ar.Serialize(&B3, 1);
                if (B3 & 0x80) {
                    V >>= 7;
                    unsigned char B4 = (unsigned char)V;
                    Ar.Serialize(&B4, 1);
                    Value = B4;
                }
                Value = (Value << 7) + (B3 & 0x7f);
            }
            Value = (Value << 7) + (B2 & 0x7f);
        }
        Value = (Value << 7) + (B1 & 0x7f);
    }
    Value = (Value << 6) + (B0 & 0x3f);
    if (B0 & 0x80)
        Value = -Value;
    return Ar;
}
void Driver_a5da0(TLazyArray<FSkeletalVertexInfluence> *A, TLazyArray<_WORD> *W)
{
    Escape(&GMalloc);
    A->Load();
    W->Load();
    A->~TLazyArray();
    W->~TLazyArray();
}
