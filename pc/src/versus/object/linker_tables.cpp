// Work item w3 0024: Versus RVA 0x57a80 (724 bytes).
// Serialiser operator<<(FArchive&, T&) for an unidentified record, built with
// /GL + /LTCG: Ar arrives in ESI, the record in ECX, Ar is returned in EAX.
// Record and field names are neutral (UnnamedRecord_57a80): nine DWORDs, a
// 16-byte block at 0x24 and a TArray of 8-byte pairs at 0x34. The low word of
// the DWORD at +4 is a version; below 0x44 the old layout is read.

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

void *appMemcpy(void *Dest, const void *Src, INT Count); // 0x40a0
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

// 0xa7f6a0 for the pair array (retail keeps it out of line).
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_57a80(FArchive &Ar, UnnamedRecord_57a80 &R)
{
    Escape(&GMalloc);
    Ar << R;
}
