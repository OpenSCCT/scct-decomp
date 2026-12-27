// soft_body_counted_arrays.cpp -- how the arrays of the soft bodies tell their size
#include "../core/containers.h"

// Elements whose size alone is known. The name is invented.
struct FBytes40 { INT unk_0[10]; };

template void TArray<FBytes40>::CountBytes(FArchive &);
template void TArray<FVector>::CountBytes(FArchive &);
