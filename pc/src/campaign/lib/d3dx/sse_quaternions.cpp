// sse_quaternions.cpp -- D3DX 9: quaternion routines in the object for processors with SSE

#include <math.h>
#include "simd_vectors.h"

#define SIMD(name) sse_##name

#include "simd_quaternion_functions.h"
