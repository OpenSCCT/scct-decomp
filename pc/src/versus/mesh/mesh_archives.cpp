// mesh_archives.cpp -- sums of boxes, and a mesh section and its lists in a package

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/array_count.h"

#pragma pack(push, 4)
typedef unsigned int size_t;

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

template <class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
template <> inline void TArray<INT>::Empty(INT Slack)
{
    FArray::Empty(sizeof(INT), Slack);
}
template <class T> inline void *operator new(size_t Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}
template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading())
    {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(A) T;
    }
    else
    {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// TArray<FVector>::~TArray (12-byte elements).
template TArray<FVector>::~TArray();

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

FBox &FBox::operator+=(const FBox &Other)
{
    if (Min.X - Max.X != 1.f)
    {
        Min.X = ::Min(Min.X, Other.Min.X);
        Min.Y = ::Min(Min.Y, Other.Min.Y);
        Min.Z = ::Min(Min.Z, Other.Min.Z);
        Max.X = ::Max(Max.X, Other.Max.X);
        Max.Y = ::Max(Max.Y, Other.Max.Y);
        Max.Z = ::Max(Max.Z, Other.Max.Z);
    }
    else
    {
        *this = Other;
    }
    return *this;
}

FBox FBox::operator+(const FBox &Other) const
{
    return FBox(*this) += Other;
}

// A vertex of the stream: 32 bytes.
struct UnnamedElement_86b40 { DWORD V[8]; };
FArchive &operator<<(FArchive &Ar, UnnamedElement_86b40 &E);

// The section's vertex stream and index buffer. Each carries an id drawn from one counter, with a
// tag for its kind.
extern unsigned __int64 GUnnamedIdCounter;
struct UnnamedPart_86620 {
    UnnamedPart_86620();
    virtual void Slot0();                   // vtable 0x10c0bd48
    INT Field04;
    TArray<UnnamedElement_86b40> Elements;  // +0x08
    unsigned __int64 Id;                    // +0x14
    DWORD Value;                            // +0x1c
    INT Field20;
    INT Field24;
    INT Field28;
};
struct UnnamedPart_1126e0 {
    UnnamedPart_1126e0();
    virtual void Slot0();                   // vtable 0x10c037f4
    FString Name;                           // +0x04
    unsigned __int64 Id;                    // +0x10
    DWORD Value;                            // +0x18
};

// One drawn section of a mesh.
struct UnnamedRecord_869e0 {
    UnnamedRecord_869e0();
    _WORD Words[9];             // +0x00
    _WORD unk_12;
    UnnamedPart_86620 Part1;    // +0x14
    UnnamedPart_1126e0 Part2;   // +0x40
};

FArchive &operator<<(FArchive &Ar, UnnamedRecord_869e0 &R)
{
    Ar << R.Words[0];
    Ar << R.Words[1];
    Ar << R.Words[2];
    Ar << R.Words[3];
    Ar << R.Words[4];
    Ar << R.Words[5];
    Ar << R.Words[6];
    Ar << R.Words[7];
    Ar << R.Words[8];
    if (!Ar.ArIsPersistent)
        Ar << R.Part1.Elements << R.Part1.Value << R.Part2.Name << R.Part2.Value;
    return Ar;
}

// operator<<(FArchive&, TArray<UnnamedRecord_869e0>&).
// operator<<(FArchive&, TArray<INT>&).

// Scaffolding for the link, not part of the unit. The callees below exist in
// retail (addresses given above) inside the same LTCG image; they are defined
// here only so the linker gives them register conventions like retail's.
void Escape(void *);
void appErrorf(const TCHAR *Fmt, ...);
inline __declspec(noinline) FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.ArIsSaving)
    {
        Ar << I.Value;
    }
    else
    {
        DWORD V = I.Value >= 0 ? I.Value : -I.Value;
        BYTE B0 = (BYTE)(((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40)));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40)
        {
            V >>= 6;
            BYTE B1 = (BYTE)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
            Ar << B1;
            if (B1 & 0x80)
            {
                V >>= 7;
                BYTE B2 = (BYTE)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
                Ar << B2;
                if (B2 & 0x80)
                {
                    V >>= 7;
                    BYTE B3 = (BYTE)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
                    Ar << B3;
                    if (B3 & 0x80)
                    {
                        V >>= 7;
                        BYTE B4 = (BYTE)V;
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
FArchive &operator<<(FArchive &Ar, FString &S)
{
    S.CountBytes(Ar);
    Ar << AR_INDEX(S.ArrayNum);
    if (Ar.IsLoading())
    {
        S.ArrayMax = S.ArrayNum;
        if (S.Data == 0 && S.ArrayNum)
            S.Data = GMalloc->Malloc(S.ArrayNum * sizeof(TCHAR), L"operator<<(TArray)");
    }
    Ar.Serialize(S.Data, S.ArrayNum * sizeof(TCHAR));
    return Ar;
}
FArchive &operator<<(FArchive &Ar, UnnamedElement_86b40 &E)
{
    for (INT i = 0; i < 8; i++) Ar << E.V[i];
    return Ar;
}
UnnamedRecord_869e0::UnnamedRecord_869e0() {}
UnnamedPart_86620::UnnamedPart_86620() : Field04(0)
{
    Id = GUnnamedIdCounter++ * 0x100 + 0xe1;
    Value = 0;
    Field20 = 0;
    Field24 = 0;
}
UnnamedPart_1126e0::UnnamedPart_1126e0()
{
    Id = GUnnamedIdCounter++ * 0x100 + 0xe2;
    Value = 0;
}
struct UnnamedGroup_82440 {
    DWORD A;
    INT unk_4;
    FString Name;               // +0x08
    INT unk_14[2];
    DWORD B;                    // +0x1c
    TArray<UnnamedRecord_869e0> Records;  // +0x20
};
void Driver_867c0(FBox *R, const FBox *A, const FBox *B)
{
    R[0] = A[0] + B[0];
    R[1] = A[1] + B[1];
    R[2] = A[2] + B[2];
    R[3] = A[3] + B[3];
}
FArchive &Driver_86910(FArchive &Ar, UnnamedGroup_82440 *G)
{
    for (INT i = 0; i < 4; i++)
        Ar << G[i].A << G[i].Name << G[i].B << G[i].Records;
    return Ar;
}
struct UnnamedHolder_823e4 {
    INT unk_0[0x3d];
    TArray<INT> First;          // +0xf4
    TArray<INT> Second;         // +0x100
    DWORD Value;
};
FArchive &Driver_86aa0(FArchive &Ar, UnnamedHolder_823e4 *H)
{
    Ar << H->Value;
    Ar << H->First;
    Ar << H->Value;
    Ar << H->Second;
    Ar << H->Value;
    return Ar;
}
#pragma pack(pop)
