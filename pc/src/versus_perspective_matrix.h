// versus_perspective_matrix.h -- the perspective projection matrix (Versus)
#ifndef VERSUS_PERSPECTIVE_MATRIX_H
#define VERSUS_PERSPECTIVE_MATRIX_H

#include "versus_core_perspective_matrix.h"

extern "C" DOUBLE __cdecl tan(DOUBLE X);
#pragma intrinsic(tan)

inline FLOAT appTan(FLOAT X) { return (FLOAT)tan(X); }


#endif
