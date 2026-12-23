// mesh_archives_empty_2.cpp -- the list of a mesh's sections, and an array of integers in a package

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_count.h"

#pragma pack(push, 4)

class UObject;

inline void *operator new(unsigned int, void *Mem) { return Mem; }

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, Size);
    return &Array(Index);
}

template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.FArray::Empty(sizeof(T), NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(A) T;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// The compact index of an archive. The link settles its calls from this body.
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

// The section's two parts that have destructors: its vertex stream and its index buffer.
struct UnnamedMember1c_85d90
{
    BYTE Body[0x28];
    ~UnnamedMember1c_85d90();
};

struct UnnamedMember44_85d90
{
    BYTE Body[0x18];
    ~UnnamedMember44_85d90();
};

struct UnnamedElement_85d90
{
    BYTE Header[0x1c];
    UnnamedMember1c_85d90 A;
    UnnamedMember44_85d90 B;
    __declspec(noinline) ~UnnamedElement_85d90();
};

// Defined here for the link; mesh/mesh_archives_get_abs_max.cpp has the unit.
UnnamedElement_85d90::~UnnamedElement_85d90()
{
}

#pragma pack(pop)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_85d90(TArray<UnnamedElement_85d90> *A, INT Slack) { A->Empty(Slack); A->Empty(0); A->Empty(Slack + 1); }
FArchive &Driver_85dd0(FArchive &Ar, TArray<INT> &A) { return Ar << A; }
