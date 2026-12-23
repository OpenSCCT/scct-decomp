// versus_perspective_matrix.cpp -- the perspective projection matrix (Versus)
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_perspective_matrix.h"

// FPerspectiveMatrix::FPerspectiveMatrix
FPerspectiveMatrix::FPerspectiveMatrix(FLOAT HalfFOV, FLOAT Width, FLOAT Height, FLOAT MinZ,
                                       FLOAT MaxZ)
    : FMatrix(FPlane(1.f / appTan(HalfFOV), 0.f, 0.f, 0.f),
              FPlane(0.f, Width / appTan(HalfFOV) / Height, 0.f, 0.f),
              FPlane(0.f, 0.f, MaxZ / (MaxZ - MinZ), 1.f),
              FPlane(0.f, 0.f, -MinZ * (MaxZ / (MaxZ - MinZ)), 0.f))
{
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PerspectiveMatrix(FLOAT HalfFOV, FLOAT Width, FLOAT Height, FLOAT MinZ, FLOAT MaxZ)
{
    FPerspectiveMatrix Near(HalfFOV, Width, Height, MinZ, MaxZ);
    FPerspectiveMatrix Far(HalfFOV, Width, Height, MaxZ, MinZ);
    Escape(&Near);
    Escape(&Far);
}
