// dword_array_link.cpp -- the destructor of an array of DWORDs, for the link of its callers
//
// The function is the one at RVA 0x17bf30, which all arrays of four-byte elements whose
// destructor takes `this` on the stack share.
#include "../static_mesh/static_mesh_arrays.h"

template class TArray<DWORD>;
