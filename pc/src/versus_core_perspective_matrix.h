// versus_core_perspective_matrix.h -- the perspective projection matrix (Versus)
#ifndef VERSUS_CORE_PERSPECTIVE_MATRIX_H
#define VERSUS_CORE_PERSPECTIVE_MATRIX_H

#include "versus_core_math.h"

struct FPerspectiveMatrix : public FMatrix {
    FPerspectiveMatrix(FLOAT HalfFOV, FLOAT Width, FLOAT Height, FLOAT MinZ, FLOAT MaxZ); // 0x140d40
    FPerspectiveMatrix(FLOAT FOVX, FLOAT FOVY, FLOAT MultFOVX, FLOAT MultFOVY, FLOAT MinZ,
                       FLOAT MaxZ);                                                       // 0x117cf0
};

#endif
