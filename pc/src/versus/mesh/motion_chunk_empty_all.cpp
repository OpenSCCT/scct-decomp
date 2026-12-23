// motion_chunk_empty_all.cpp -- emptying a motion chunk, and copies of a word array

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_empty_all.h"

void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count); // 0x40a0
#include "../core/array_copy_plain.h"
#include "../core/array_destroy_plain.h"
#include "mesh_animation_data.h"

template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// Defined for the link only; mesh/analog_track.cpp has the unit.
__declspec(noinline) AnalogTrack::~AnalogTrack() {}

void MotionChunk::EmptyAll()
{
    BoneIndices.Empty();
    for (INT i = 0; i < AnimTracks.Num(); i++)
    {
        AnalogTrack &Track = AnimTracks(i);
        Track.KeyQuat.Empty();
        Track.KeyPos.Empty();
        Track.KeyTime.Empty();
    }
    AnimTracks.Empty();
}

template class TArray<TCHAR>;
template class TArray<MotionChunk>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void MayThrow(void *);
TArray<TCHAR> Driver_c3e00(TArray<TCHAR> &Local)
{
    Escape(&GMalloc);
    return Local;
}
void Driver_c3e70(MotionChunk *A, MotionChunk *B)
{
    Escape(&GMalloc);
    A->EmptyAll();
    B->EmptyAll();
}
void Driver_c3f50()
{
    TArray<MotionChunk> L;
    MayThrow(&L);
}
void Driver_c3fc0(TArray<MotionChunk> &L, INT i, INT n)
{
    L.Remove(i, n);
    L.Remove(n, i);
    L.Remove(i);
}
