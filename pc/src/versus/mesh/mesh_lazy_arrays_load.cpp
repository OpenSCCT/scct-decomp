// mesh_lazy_arrays_load.cpp -- lazy arrays of a skeletal mesh's wedges and triangles

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_count.h"
#include "../core/array_clear.h"
#include "../core/lazy_array.h"
#include "../core/lazy_array_load.h"
#include "../core/lazy_array_destroy.h"
#include "lod_mesh_records.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

class UObject;

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

template<class T> inline FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(&((T *)A.Data)[A.FArray::Add(1, sizeof(T))]) T;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

struct VTriangle
{
    _WORD WedgeIndex[3];
    BYTE MatIndex;
    BYTE AuxMatIndex;
    DWORD SmoothingGroups;
    friend FArchive &operator<<(FArchive &Ar, VTriangle &V);
};

// The program keeps this one out of line; the link here would expand it.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, VTriangle &V)
{
    Ar << V.WedgeIndex[0] << V.WedgeIndex[1] << V.WedgeIndex[2];
    Ar << V.MatIndex << V.AuxMatIndex;
    Ar << V.SmoothingGroups;
    return Ar;
}


// Scaffolding for the link: the compact index and the destructor of a string array.
void External_Scaffold(void *);
struct FScaffoldPart { FScaffoldPart(); ~FScaffoldPart(); };
template <class T> __declspec(noinline) TArray<T>::~TArray() { FScaffoldPart P; External_Scaffold(this); }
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_a5a80(TLazyArray<FMeshWedge> *W, TLazyArray<VTriangle> *T, FArchive *Ar)
{
    Escape(W); Escape(T);
    W->Load();
    T->Load();
    *Ar << (TArray<FMeshWedge> &)*W;
    W->~TLazyArray<FMeshWedge>();
    T->~TLazyArray<VTriangle>();
}
