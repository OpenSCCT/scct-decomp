// skeletal_arrays.cpp -- members of the arrays of the skeletal mesh that are functions of their own
#include "skeletal_mesh.h"

// Elements whose size alone is known. The names are invented.
struct FBytes20 { INT unk_0[5]; };
struct FBytes24 { INT unk_0[6]; };
struct FBytes32 { INT unk_0[8]; };
struct FBytes36 { INT unk_0[9]; };

template void TArray<FBytes20>::CountBytes(FArchive &);
template void TArray<FVector>::CountBytes(FArchive &);
template void TArray<FCoords>::CountBytes(FArchive &);
template void TArray<FBytes24>::CountBytes(FArchive &);
template void TArray<FBytes36>::CountBytes(FArchive &);
template TArray<FIKBone> &TArray<FIKBone>::operator=(const TArray<FIKBone> &);
template TArray<FLOAT> &TArray<FLOAT>::operator=(const TArray<FLOAT> &);
template TArray<FQuat> &TArray<FQuat>::operator=(const TArray<FQuat> &);
template TArray<FCoords> &TArray<FCoords>::operator=(const TArray<FCoords> &);
template TArray<FBytes32> &TArray<FBytes32>::operator=(const TArray<FBytes32> &);
template TArray<FIKBone>::TArray(const TArray<FIKBone> &);
template INT TArrayStorage<FQuat>::AddZeroed(INT, INT);
template void TArrayStorage<FQuat>::Insert(INT, INT, INT);
template void *operator new(unsigned int, TArray<FQuat> &);
template void *operator new(unsigned int, TArray<FCoords> &);
template void *operator new(unsigned int, TArray<FName> &);
template void TArray<FVector>::Remove(INT, INT);
template void TArray<FIKBone>::Remove(INT, INT);
template void TArray<INT>::Remove(INT, INT);
