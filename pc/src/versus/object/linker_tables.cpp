// linker_tables.cpp -- reading and writing the tables of a package file: its summary and its dependencies
//
// The low word of the second value is the version of the file. Below 0x44 the old layout is read.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_realloc.h"
#include "../core/array_remove.h"
#include "../core/array_clear.h"

// An array whose elements hold an object reference and two values.
// guess: the dependencies of an export.

class UObject;

FArchive &SerializeIndex(FArchive &Ar, INT &Value);

// FObjectPair_3e260
struct FObjectPair_3e260
{
    UObject *Object;
    INT A;
    INT B;
    friend FArchive &operator<<(FArchive &Ar, FObjectPair_3e260 &P)
    {
        return Ar << P.Object << P.A << P.B;
    }
};

// operator<<
__declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<FObjectPair_3e260> &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(FObjectPair_3e260), A.ArrayMax * sizeof(FObjectPair_3e260));
    if (Ar.ArIsLoading) {
        INT NewNum;
        SerializeIndex(Ar, NewNum);
        A.FArray::Empty(sizeof(FObjectPair_3e260), NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << A(A.FArray::Add(1, sizeof(FObjectPair_3e260)));
    } else {
        SerializeIndex(Ar, A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
// SerializeIndex: stand-in for the compact index serializer.
__declspec(noinline) FArchive &SerializeIndex(FArchive &Ar, INT &Value)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving) {
        Ar.Serialize(&Value, sizeof(INT));
        return Ar;
    }
    unsigned char B0 = (unsigned char)Value;
    Ar.Serialize(&B0, 1);
    Value = B0;
    return Ar;
}
void Driver_3e260(FArchive &Ar, TArray<FObjectPair_3e260> &A)
{
    Ar << A;
}

void *appMemcpy(void *Dest, const void *Src, INT Count);
#include "../core/array_assign_plain.h"

// Drops the items and keeps memory for Slack new ones, where retail has no test of Slack.
template <class T> inline void ResetTo(TArray<T> &Array, INT Slack)
{
    Array.ArrayNum = 0;
    if (Array.ArrayMax != Slack)
    {
        Array.ArrayMax = Slack;
        Array.Realloc(sizeof(T));
    }
}

// The pair array keeps it out of line.
template <class T> __declspec(noinline) TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

struct FUnnamedQuad_57a80
{
    INT X, Y, Z, W;
};

inline FArchive &operator<<(FArchive &Ar, FUnnamedQuad_57a80 &Q)
{
    return Ar << Q.X << Q.Y << Q.Z << Q.W;
}

struct FUnnamedPair_57a80
{
    INT A, B;
    FUnnamedPair_57a80(INT InA, INT InB) : A(InA), B(InB) {}
};

inline FArchive &operator<<(FArchive &Ar, FUnnamedPair_57a80 &P)
{
    return Ar << P.A << P.B;
}

struct UnnamedRecord_57a80
{
    INT Field00;
    INT Version;   // 0x04, low word compared with 0x44
    INT Field08;
    INT Field0C;
    INT Field10;
    INT Field14;
    INT Field18;
    INT Field1C;
    INT Field20;
    FUnnamedQuad_57a80 Block; // 0x24
    TArray<FUnnamedPair_57a80> Pairs; // 0x34
};

FArchive &operator<<(FArchive &Ar, UnnamedRecord_57a80 &R)
{
    Ar << R.Field00 << R.Version << R.Field08 << R.Field0C << R.Field10
       << R.Field14 << R.Field18 << R.Field1C << R.Field20;
    if ((R.Version & 0xffff) >= 0x44)
    {
        INT Num = R.Pairs.Num();
        Ar << R.Block;
        Ar << Num;
        if (Ar.ArIsLoading)
            R.Pairs = TArray<FUnnamedPair_57a80>(Num);
        for (INT i = 0; i < Num; i++)
            Ar << R.Pairs(i);
    }
    else
    {
        INT Count, Offset;
        Ar << Count << Offset;
        INT SavedPos = Ar.Tell();
        if (Count)
        {
            Ar.Seek(Offset);
            for (INT i = 0; i < Count; i++)
                Ar << R.Block;
        }
        Ar.Seek(SavedPos);
        if (Ar.ArIsLoading)
        {
            ResetTo(R.Pairs, 1);
            new (R.Pairs) FUnnamedPair_57a80(R.Field14, R.Field0C);
        }
    }
    return Ar;
}

void Driver_57a80(FArchive &Ar, UnnamedRecord_57a80 &R)
{
    Escape(&GMalloc);
    Ar << R;
}
