// versus_color_array_link.cpp -- the destructor of a color array, for the link of its callers
//
// The function is the one at RVA 0x17bf30, which all arrays of four-byte elements whose
// destructor takes `this` on the stack share.
#include "versus_static_mesh_arrays.h"
#include "versus_core_math.h"

template class TArray<FColor>;
