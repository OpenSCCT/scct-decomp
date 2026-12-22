// versus_array_teardown_link.cpp -- the destructors of two arrays, as context
//
// Link context only, never a unit of its own. The exception clean-up of the classes that own
// these arrays calls them, and the link picks how they take the array from their bodies. Retail
// shares them with other arrays of the same element size: 0x17bf30 for four bytes and 0x1f20d0
// for twenty. Only the element sizes matter here.
#include "versus_build.h"
#include "versus_owning_arrays.h"

struct FStaticMeshBatchElement { BYTE unk_0[0x14]; };

template class TArray<DWORD>;
template class TArray<FStaticMeshBatchElement>;
