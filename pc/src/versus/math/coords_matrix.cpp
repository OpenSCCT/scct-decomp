// coords_matrix.cpp -- FCoords::Matrix
//
// Core math (UnMath.cpp): FCoords::Inverse, FCoords::OrthoRotation, FCoords::Matrix and an
// axis-angle rotation of FCoords.

#include "core_math.h"

// FCoords::Matrix
__declspec(noinline) FMatrix FCoords::Matrix() const
{
    FMatrix M;
    M.M[0][0] = XAxis.X; M.M[0][1] = YAxis.X; M.M[0][2] = ZAxis.X; M.M[0][3] = 0.f;
    M.M[1][0] = XAxis.Y; M.M[1][1] = YAxis.Y; M.M[1][2] = ZAxis.Y; M.M[1][3] = 0.f;
    M.M[2][0] = XAxis.Z; M.M[2][1] = YAxis.Z; M.M[2][2] = ZAxis.Z; M.M[2][3] = 0.f;
    M.M[3][0] = -Origin | XAxis; M.M[3][1] = -Origin | YAxis; M.M[3][2] = -Origin | ZAxis; M.M[3][3] = 1.f;
    return M;
}

void Driver_50830(FMatrix *Out, const FCoords *C) { *Out = C->Matrix(); }
