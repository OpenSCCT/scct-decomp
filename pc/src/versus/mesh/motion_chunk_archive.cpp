// motion_chunk_archive.cpp -- motion chunks and their tracks in a package

#include "../build.h"
#include "mesh_animation.h"
#include "../core/lazy_archive.h"

// The key arrays initialize themselves. Flags is filled by the archive.
AnalogTrack::AnalogTrack() {}

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

FArchive &operator<<(FArchive &Ar, AnalogTrack &Track);
FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array);
FArchive &operator<<(FArchive &Ar, MotionChunk &Move);

#include "../core/compact_index.inl"

#include "../core/element_array_archive.inl"

FArchive &operator<<(FArchive &Ar, MotionChunk &Move)
{
    return Ar << Move.RootSpeed3D << Move.TrackTime << Move.StartBone << Move.Flags
              << Move.BoneIndices << Move.AnimTracks << Move.RootTrack;
}

// Allocation label used by the bulk bone-index serializer.

FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(DWORD), Array.ArrayMax * sizeof(DWORD));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayNum)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayNum * sizeof(DWORD), L"operator<<(TArray)");
        } else if (Array.ArrayNum) {
            Array.FArray::Realloc(sizeof(DWORD));
        } else {
            Array.ArrayNum = Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(DWORD));
    return Ar;
}

template FArchive &operator<<(FArchive &, TArray<MotionChunk> &);
