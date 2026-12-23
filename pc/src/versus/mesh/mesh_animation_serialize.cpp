// mesh_animation_serialize.cpp -- UMeshAnimation::Serialize and the destructor of a motion chunk

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"
#include "../core/array_count.h"
#include "mesh_animation_data.h"

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
inline void *operator new(unsigned int, void *Mem) { return Mem; }

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving) {
        Ar << I.Value;
    } else {
        INT Original = I.Value;
        DWORD V = Original >= 0 ? Original : -Original;
        BYTE B0 = (BYTE)((Original >= 0 ? 0 : 0x80) + (V < 0x40 ? V : (V & 0x3f) + 0x40));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40) {
            V >>= 6;
            BYTE B1 = (BYTE)(V < 0x80 ? V : (V & 0x7f) + 0x80);
            Ar << B1;
            if (B1 & 0x80) {
                V >>= 7;
                BYTE B2 = (BYTE)(V < 0x80 ? V : (V & 0x7f) + 0x80);
                Ar << B2;
                if (B2 & 0x80) {
                    V >>= 7;
                    BYTE B3 = (BYTE)(V < 0x80 ? V : (V & 0x7f) + 0x80);
                    Ar << B3;
                    if (B3 & 0x80) {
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
        if (Ar.ArIsSaving && I.Value != Original)
            I.Value = Original;
    }
    return Ar;
}

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template<class T> inline __declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    A.CountBytes(Ar);
    if (Ar.ArIsLoading) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new (A) T;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

template <class T> inline void *operator new(unsigned int, TArray<T> &A);

template <class T> inline void *operator new(unsigned int, TArray<T> &A)
{
    INT Index = A.FArray::Add(1, sizeof(T));
    return &A(Index);
}

inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }
inline FArchive &operator<<(FArchive &Ar, FCompressedQuatKey &Key)
{
    return Ar << Key.X << Key.Y << Key.Z << Key.W;
}
inline FArchive &operator<<(FArchive &Ar, FCompressedVectorKey &Key)
{
    return Ar << Key.X << Key.Y << Key.Z;
}

AnalogTrack::AnalogTrack() {}
__declspec(noinline) AnalogTrack::~AnalogTrack() {}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, AnalogTrack &Track)
{
    return Ar << Track.Flags << Track.KeyQuat << Track.KeyPos << Track.KeyTime;
}

// TArray<T>::~TArray is { Remove(0, ArrayNum); } (out of line, e.g. the shared
// pointer-array copy at 0x1091ef20); the AnalogTrack copy lives in this unit.
template <> __declspec(noinline) TArray<AnalogTrack>::~TArray() { Remove(0, ArrayNum); }

__declspec(noinline) FArchive &operator<<(FArchive &Ar, MotionChunk &Move)
{
    return Ar << Move.RootSpeed3D << Move.TrackTime << Move.StartBone << Move.Flags
              << Move.BoneIndices << Move.AnimTracks << Move.RootTrack;
}

inline FArchive &operator<<(FArchive &Ar, FNamedBone &Bone)
{
    return Ar << Bone.Name << Bone.Flags << Bone.ParentIndex;
}

inline FArchive &operator<<(FArchive &Ar, FMeshAnimNotify &Notify)
{
    return Ar << Notify.Time << Notify.Function << *(UObject **)&Notify.NotifyObject;
}

__declspec(noinline) FMeshAnimSeq::FMeshAnimSeq() {}
FMeshAnimSeq::~FMeshAnimSeq() {}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &Sequence)
{
    if (Ar.ArVer >= 0x73)
        Ar << Sequence.Bookmark;
    else
        Sequence.Bookmark = 0;
    Ar << Sequence.Name << Sequence.Groups << Sequence.StartFrame << Sequence.NumFrames
       << Sequence.Notifys << Sequence.Rate;
    return Ar;
}

void UMeshAnimation::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << InternalVersion;
    Ar << RefBones;
    Ar << Moves;
    Ar << AnimSeqs;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_b47c0(MotionChunk *M)
{
    Escape(&GMalloc);
    M->MotionChunk::~MotionChunk();
}
void Driver_b4830(void *A)
{
    // Construct one so the vtable (and its Serialize slot) is emitted.
    Escape(new (A) UMeshAnimation);
}
