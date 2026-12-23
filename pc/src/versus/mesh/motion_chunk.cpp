// motion_chunk.cpp -- copies of a motion chunk and its tracks

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "mesh_animation_data.h"

void *appMemcpy(void *Dest, const void *Src, INT Count); // 0x40a0
#include "../core/array_assign_plain.h"

template <class T> __declspec(noinline) TArray<T>::TArray(const TArray &Other)
    : FArray(Other.ArrayNum, sizeof(T))
{
    appMemcpy(Data, Other.Data, ArrayNum * sizeof(T));
}

AnalogTrack::~AnalogTrack() {}

__declspec(noinline) AnalogTrack::AnalogTrack(const AnalogTrack &Other)
    : Flags(Other.Flags), KeyQuat(Other.KeyQuat), KeyPos(Other.KeyPos), KeyTime(Other.KeyTime)
{
}

__declspec(noinline) AnalogTrack &AnalogTrack::operator=(const AnalogTrack &Other)
{
    Flags = Other.Flags;
    KeyQuat = Other.KeyQuat;
    KeyPos = Other.KeyPos;
    KeyTime = Other.KeyTime;
    return *this;
}

inline void *operator new(unsigned int Size, TArray<AnalogTrack> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(AnalogTrack));
    return &Array(Index);
}

template <> __declspec(noinline) void TArray<AnalogTrack>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~AnalogTrack();
    FArray::Empty(sizeof(AnalogTrack), Slack);
}

template <> __declspec(noinline) TArray<AnalogTrack> &TArray<AnalogTrack>::operator=(
    const TArray<AnalogTrack> &Other)
{
    if (this != &Other)
    {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) AnalogTrack(Other(i));
    }
    return *this;
}

__declspec(noinline) MotionChunk &MotionChunk::operator=(const MotionChunk &Other)
{
    RootSpeed3D = Other.RootSpeed3D;
    TrackTime = Other.TrackTime;
    StartBone = Other.StartBone;
    Flags = Other.Flags;
    RootTrack = Other.RootTrack;
    BoneIndices = Other.BoneIndices;
    AnimTracks = Other.AnimTracks;
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_c3b00(MotionChunk &A, const MotionChunk &B)
{
    Escape(&GMalloc);
    A = B;
}
