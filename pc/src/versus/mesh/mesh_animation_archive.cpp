// mesh_animation_archive.cpp -- how an animation set, its sequences and its movements are read and written
#include "mesh_animation_data.h"
#include "../core/app_memzero.h"
#include "../core/lazy_archive.h"
#include "../core/compact_index.inl"
#include "../core/element_array_archive.inl"
#include "../core/block_array_archive.inl"

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

// Packages before version 112 have no notification objects.
inline FArchive &operator<<(FArchive &Ar, FMeshAnimNotify &Notify)
{
    if (Ar.Ver() < 112) {
        Notify.NotifyObject = 0;
        Ar << Notify.Time;
        Ar << Notify.Function;
    } else {
        Ar << Notify.Time;
        Ar << Notify.Function;
        Ar << (UObject *&)Notify.NotifyObject;
    }
    return Ar;
}

FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &Sequence);
FArchive &operator<<(FArchive &Ar, AnalogTrack &Track);
FArchive &operator<<(FArchive &Ar, MotionChunk &Move);
FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array);

template FArchive &operator<<(FArchive &Ar, TArray<FName> &Array);

template FArchive &operator<<(FArchive &Ar, TArray<FMeshAnimSeq> &Array);

// FMeshAnimSeq::FMeshAnimSeq
FMeshAnimSeq::FMeshAnimSeq() : Name(NAME_None), StartFrame(0), NumFrames(0), Rate(30.f) {}

template FArchive &operator<<(FArchive &Ar, TArray<MotionChunk> &Array);

FArchive &operator<<(FArchive &Ar, MotionChunk &Move)
{
    return Ar << Move.RootSpeed3D << Move.TrackTime << Move.StartBone << Move.Flags
              << Move.BoneIndices << Move.AnimTracks << Move.RootTrack;
}

template FArchive &operator<<(FArchive &Ar, TArray<AnalogTrack> &Array);

FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &Sequence)
{
    if (Ar.Ver() >= 115)
        Ar << Sequence.Bookmark;
    else
        Sequence.Bookmark = 0;
    Ar << Sequence.Name;
    Ar << Sequence.Groups;
    Ar << Sequence.StartFrame;
    Ar << Sequence.NumFrames;
    Ar << Sequence.Notifys;
    Ar << Sequence.Rate;
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TArray<FMeshAnimNotify> &Array);

// Scaffolding for the link, not part of the units.
inline AnalogTrack::AnalogTrack() {}
void Escape(void *);

FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array)
{
    return SerializeBlock(Ar, Array);
}

void Driver_MeshAnimationArchive(FArchive &Ar, UMeshAnimation &Animation)
{
    Escape(&GMalloc);
    for (INT i = 0; i < 2; i++) {
        Ar << Animation.Moves << Animation.AnimSeqs;
        Ar << Animation.Moves(i) << Animation.AnimSeqs(i);
        Ar << Animation.AnimSeqs(i).Groups;
    }
}
