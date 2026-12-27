// mesh_animation_archive.cpp -- how an animation set, its sequences and its movements are read and written
#include "mesh_animation_data.h"
#include "../core/app_memzero.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"
#include "../math/core_math_functions.h"
#include "../core/lazy_archive.h"
#include "../core/compact_index.inl"
#include "../core/element_array_archive.inl"
#include "../core/block_array_archive.inl"

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

inline FArchive &operator<<(FArchive &Ar, FNamedBone &Bone)
{
    return Ar << Bone.Name << Bone.Flags << Bone.ParentIndex;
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

FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array);
FArchive &operator<<(FArchive &Ar, TArray<short> &Array);

FArchive &operator<<(FArchive &Ar, TArray<FCompressedQuatKey> &Array)
{
    return SerializeBlock(Ar, Array);
}

FArchive &operator<<(FArchive &Ar, TArray<FCompressedVectorKey> &Array)
{
    return SerializeBlock(Ar, Array);
}

template FArchive &operator<<(FArchive &Ar, TArray<FName> &Array);

template FArchive &operator<<(FArchive &Ar, TArray<FNamedBone> &Array);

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

// FAKEMATCH: the original is FArray::Add(Count, sizeof(T)) (0x44e0), which the link expanded here.
// The body is written out so that the other users of FArray::Add keep calling it.
template <class T> inline INT AddInPlace(TArray<T> &Array, INT Count)
{
    INT Index = Array.ArrayNum;
    if ((Array.ArrayNum += Count) > Array.ArrayMax) {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 32;
        if (!Array.Data)
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(T), L"FArray::Add");
        else
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * sizeof(T), L"FArray");
    }
    return Index;
}

// AnalogTrack's serializer. Packages before version 152 hold uncompressed keys.
FArchive &operator<<(FArchive &Ar, AnalogTrack &Track)
{
    if (Ar.IsLoading()) {
        if (Ar.Ver() < 152) {
            TArray<FQuat> KeyQuat;
            TArray<FVector> KeyPos;
            TArray<FLOAT> KeyTime;
            Ar << Track.Flags << KeyQuat << KeyPos << KeyTime;
            INT i;
            Track.KeyQuat.AddZeroed(KeyQuat.Num());
            for (i = 0; i < KeyQuat.Num(); i++)
                Track.KeyQuat(i).Set(KeyQuat(i));
            Track.KeyPos.AddZeroed(KeyPos.Num());
            for (i = 0; i < KeyPos.Num(); i++)
                Track.KeyPos(i).Set(KeyPos(i));
            INT NumTimes = KeyTime.Num();
            INT First = AddInPlace(Track.KeyTime, NumTimes);
            appMemzero(&Track.KeyTime(First), NumTimes * sizeof(short));
            for (i = 0; i < KeyTime.Num(); i++)
                Track.KeyTime(i) = (short)KeyTime(i);
            return Ar;
        }
        return Ar << Track.Flags << Track.KeyQuat << Track.KeyPos << Track.KeyTime;
    }
    return Ar << Track.Flags << Track.KeyQuat << Track.KeyPos << Track.KeyTime;
}

// Scaffolding for the link, not part of the units.
inline AnalogTrack::AnalogTrack() {}
void Escape(void *);

FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array)
{
    return SerializeBlock(Ar, Array);
}

FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array)
{
    return SerializeBlock(Ar, Array);
}

FArchive &operator<<(FArchive &Ar, TArray<short> &Array)
{
    return SerializeBlock(Ar, Array);
}

extern "C" __declspec(dllimport) double floor(double);

inline INT FloorToInt(FLOAT Value) { return (INT)floor(Value); }

__declspec(noinline) void FCompressedVectorKey::Set(const FVector &Position)
{
    X = Clamp(FloorToInt(Position.X * 32.f), -32767, 32767);
    Y = Clamp(FloorToInt(Position.Y * 32.f), -32767, 32767);
    Z = Clamp(FloorToInt(Position.Z * 32.f), -32767, 32767);
}

void Driver_MeshAnimationArchive(FArchive &Ar, UMeshAnimation &Animation)
{
    Escape(&GMalloc);
    for (INT i = 0; i < 2; i++) {
        Ar << Animation.RefBones << Animation.Moves << Animation.AnimSeqs;
        Ar << Animation.Moves(i) << Animation.AnimSeqs(i);
        Ar << Animation.AnimSeqs(i).Groups;
        Ar << Animation.Moves(i).RootTrack.KeyQuat << Animation.Moves(i).RootTrack.KeyPos;
    }
}
