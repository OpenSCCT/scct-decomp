// static_mesh_streamer_arrays.cpp -- members of the arrays of the static mesh streamer that are functions of their own
#include "../core/containers.h"

// Elements whose size alone is known. The names are invented.
struct FBytes4 { INT unk_0; };
struct FBytes12 { INT unk_0[3]; };

template void *operator new(unsigned int, TArray<FBytes4> &);
template void *operator new(unsigned int, TArray<FBytes12> &);
template INT TArrayStorage<FBytes12>::AddZeroed(INT, INT);
template TArray<FBytes12> &TArray<FBytes12>::operator=(const TArray<FBytes12> &);
template TArray<FBytes4> &TArray<FBytes4>::operator=(const TArray<FBytes4> &);
template TArray<FBytes4>::TArray(const TArray<FBytes4> &);
template TArray<FBytes4> &TArray<FBytes4>::operator+(const TArray<FBytes4> &);
template TArray<FBytes4> &TArray<FBytes4>::operator+=(const TArray<FBytes4> &);
