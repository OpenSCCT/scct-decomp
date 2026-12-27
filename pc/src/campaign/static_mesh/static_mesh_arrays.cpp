// static_mesh_arrays.cpp -- members of the arrays of the static meshes that are functions of their own
#include "../mesh/static_mesh.h"

// Elements whose size alone is known. The name is invented.
struct FBytes40 { INT unk_0[10]; };

template void TSArray<FVector>::Remove(INT, INT);
template void TSArray<_WORD>::Remove(INT, INT);
template void TSArray<UObject *>::Remove(INT, INT);
template void TArray<FBytes40>::CountBytes(FArchive &);
template void *operator new(unsigned int, TArray<FQuat> &);
template void TArray<FStaticMeshSection>::Shrink();
template TArray<FStaticMeshSection> &TArray<FStaticMeshSection>::operator=(const TArray<FStaticMeshSection> &);
template INT TArray<FStaticMeshSection>::Add(INT);
template FStaticMeshSection &TArray<FStaticMeshSection>::Last(INT);
template void TArray<FLOAT>::Empty(INT);
template TArray<FLOAT> &TArray<FLOAT>::operator=(const TArray<FLOAT> &);
template TArray<FQuat>::TArray(const TArray<FQuat> &);
