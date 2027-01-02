// animation_array_removals.cpp -- how the arrays of animations lose elements
#include "skeletal_views.h"
#include "../core/array_archive.h"

// TArray::Remove for tracks, for animations and for their movements
template void TArray<FPackedAnalogTrack>::Remove(INT Index, INT Count);
template void TArray<FAnalogTrack>::Remove(INT Index, INT Count);
template void TArray<FAnimSequence>::Remove(INT Index, INT Count);
template void TArray<FMotionChunk>::Remove(INT Index, INT Count);

// TArray::Reset for packed tracks
template void TArray<FPackedAnalogTrack>::Reset();

// operator<< for a list of numbers
template<> struct TPlainElement<FLOAT> { enum { Value = 1 }; };
template FArchive &operator<<(FArchive &Ar, TSArray<FLOAT> &Array);
