// mesh_anim_seq_archive.cpp -- archive operator of a mesh's animation sequence array
// The element is the FMeshAnimSeq of mesh/animation_sequence.h; the group and notify arrays keep
// only their size here.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/array_count.h"
#include "mesh_animation_data.h"

#pragma pack(push, 4)
typedef unsigned int size_t;

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

template <class T> void TArray<T>::Empty(INT Slack) {
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
template <class T> inline void *operator new(size_t Size, TArray<T> &Array) {
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}
template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &A) {
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(A) T;
    }
    else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

typedef INT NAME_INDEX;

FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &S);
FArchive &operator<<(FArchive &Ar, TArray<FMeshAnimNotify> &A);     // 0xdf6e0

// The array serializer instantiated here is TArray<FMeshAnimSeq>.

// Scaffolding for the link, not part of the unit. These bodies are units of other files; they are
// repeated so that the link gives them the conventions they have in retail.
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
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
FArchive &operator<<(FArchive &Ar, TArray<_WORD> &S)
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
// FMeshAnimSeq::FMeshAnimSeq
FMeshAnimSeq::FMeshAnimSeq() : Name(0), StartFrame(0), NumFrames(0), Rate(30.f) {}
FMeshAnimSeq::~FMeshAnimSeq() {}
FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &S)
{
    if (Ar.ArVer >= 115)
        Ar << S.Bookmark;
    else
        S.Bookmark = 0;
    Ar << S.Name;
    Ar << S.Groups;
    Ar << S.StartFrame;
    Ar << S.NumFrames;
    Ar << S.Notifys;
    Ar << S.Rate;
    return Ar;
}
struct FMeshOwner {
    INT Version;
    TArray<FMeshAnimSeq> AnimSeqs;
    INT Count;
    TArray<FMeshAnimSeq> Others;
};
void Driver_AnimSeqs(FArchive &Ar, FMeshOwner *Mesh)
{
    Ar << Mesh->Version;
    Ar << Mesh->AnimSeqs;
    Ar << Mesh->Count;
    Ar << Mesh->Others;
    Mesh->AnimSeqs.Empty(0);
    Mesh->Others.Empty(Mesh->Count);
}
#pragma pack(pop)
