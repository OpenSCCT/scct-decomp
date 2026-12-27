// lod_mesh_arrays.cpp -- members of the arrays of the meshes with levels of detail that are functions of their own
#include "../core/containers.h"

// Elements whose size alone is known. The name is invented.
struct FBytes40 { INT unk_0[10]; };

template void TArray<INT>::CountBytes(FArchive &);
template void TArray<FBytes40>::CountBytes(FArchive &);
template void TArray<FVector>::CountBytes(FArchive &);
