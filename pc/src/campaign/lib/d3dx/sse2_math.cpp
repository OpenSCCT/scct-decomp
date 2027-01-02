// sse2_math.cpp -- D3DX 9: the math routines for processors with SSE2
//
// The library holds the same routines in two objects, one for SSE and one for SSE2. Both come from one text.

#include "simd_vectors.h"

#define SIMD(name) sse2_##name

#include "simd_vector_functions.h"
#include "simd_plane_functions.h"
#include "simd_matrix_functions.h"
