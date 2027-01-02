// skeletal_list_archives.cpp -- how an archive stores the lists of a skeletal mesh instance
#include "skeletal_views.h"

// VIEW: part of operator<< for TSArray in core/array_archive.h. Here the elements are added one by one. The name is invented.
template<class T> __forceinline FArchive &StoreElements(FArchive &Ar, TSArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayNum * sizeof(T));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(0);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(Array) T;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

FArchive &operator<<(FArchive &Ar, FAnimChannel &Channel);                                  // 0xcdf20
FArchive &operator<<(FArchive &Ar, FAnimLink &Link);                                        // 0xe1140
FArchive &operator<<(FArchive &Ar, TArray<FIKBone> &Array);                                 // 0xe46c0

// Retail calls these in the code of this file.
template<> void TSArray<FAnimChannel>::Empty(INT);                                          // 0xd7d60
template<> void TSArray<FAnimLink>::Empty(INT);                                             // 0xe9330
template<> void TSArray<FIKBoneChain>::Empty(INT);                                          // 0xfd030
template<> void TSArray<FSkinStream>::Empty(INT);                                           // 0xf2a30

// operator<<: the channels of an instance
FArchive &operator<<(FArchive &Ar, TSArray<FAnimChannel> &Array)
{
    return StoreElements(Ar, Array);
}

// operator<<: how the sets of animations fit the bones of a mesh
FArchive &operator<<(FArchive &Ar, TSArray<FAnimLink> &Array)
{
    return StoreElements(Ar, Array);
}

// VIEW: the body of mesh/ik_bone_chain.cpp, to be joined with that source. Retail has it in this object: the calls below know
// which registers it leaves alone.
void FIKBoneChain::Init()
{
    WorldPosDelta = GDefaultVector;
    WorldPos = GDefaultVector;
    WorldNormal = GDefaultVector;
    BlendVal = 0.0f;
    BlendStart = 0.0f;
    BlendTarget = 0.0f;
    BlendTime = 0.0f;
    BlendElapsed = 0.0f;
    LowZVal = 0.0f;
    CompFlag = 0;
    AnimDiffBlendVal = 0.0f;
    AnimDiffBlendStart = 0.0f;
    AnimDiffBlendTarget = 0.0f;
    AnimDiffBlendTime = 0.0f;
    AnimDiffBlendElapsed = 0.0f;
    FloorDelta = 0.0f;
    unk_74 = 0;
    Flags = 0;
    ActivationTime = 0.0f;
    FullExtensionDelta = 0.0f;
}

// operator<<: a chain of bones that reaches for a place
FArchive &operator<<(FArchive &Ar, FIKBoneChain &Chain)
{
    return Ar << Chain.Bones << Chain.WorldPosDelta << Chain.WorldPos << Chain.WorldNormal << Chain.LowZVal
              << Chain.CompFlag << Chain.BlendVal << Chain.BlendStart << Chain.BlendTarget << Chain.BlendTime
              << Chain.BlendElapsed << Chain.AnimDiffBlendVal << Chain.AnimDiffBlendStart << Chain.AnimDiffBlendTarget
              << Chain.AnimDiffBlendTime << Chain.AnimDiffBlendElapsed << Chain.FloorDelta << Chain.unk_74
              << Chain.CollisionZDelta << Chain.ActivationTime << Chain.ChainID << Chain.FullExtensionDelta;
}

// operator<<: the chains of an instance
FArchive &operator<<(FArchive &Ar, TSArray<FIKBoneChain> &Array)
{
    return StoreElements(Ar, Array);
}

// The triangles that an instance draws in place of a section. The name is invented.
inline FArchive &StoreStream(FArchive &Ar, FSkinStream &Stream)
{
    return Ar << Stream.unk_0 << Stream.unk_2 << Stream.IndexBuffer;
}
FArchive &operator<<(FArchive &Ar, FSkinStream &Stream);                                    // 0xcde50

// operator<<: the triangles of all sections
// FAKEMATCH: one operator<< for both directions. Retail calls it when it loads and has it in line when it saves.
FArchive &operator<<(FArchive &Ar, TSArray<FSkinStream> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FSkinStream), Array.ArrayNum * sizeof(FSkinStream));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(0);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(Array) FSkinStream;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            StoreStream(Ar, Array(i));
    }
    return Ar;
}
