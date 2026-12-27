// lip_sync_arrays.cpp -- members of the arrays of the lip sync code that are functions of their own
#include "../core/containers.h"

// Elements whose size alone is known. The name is invented.
struct FBytes16 { INT unk_0[4]; };

template INT TArrayStorage<FBytes16>::AddZeroed(INT, INT);
template TArray<FBytes16> &TArray<FBytes16>::operator=(const TArray<FBytes16> &);
