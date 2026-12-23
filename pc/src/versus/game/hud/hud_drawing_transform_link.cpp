// hud_drawing_transform_link.cpp -- FMatrix::TransformFPlane as link context
//
// Never a unit of its own. Compiled without /GL: the original (0x4fe60) is written in assembly, so
// its callers know nothing of the registers it leaves alone.
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_drawing_scene.h"

// FAKEMATCH: the original is an assembly function, 0x4fe60
FPlane FMatrix::TransformFPlane(const FPlane &P) const throw()
{
    FPlane Result;
    Result.X = P.X * M[0][0] + P.Y * M[1][0] + P.Z * M[2][0] + P.W * M[3][0];
    Result.Y = P.X * M[0][1] + P.Y * M[1][1] + P.Z * M[2][1] + P.W * M[3][1];
    Result.Z = P.X * M[0][2] + P.Y * M[1][2] + P.Z * M[2][2] + P.W * M[3][2];
    Result.W = P.X * M[0][3] + P.Y * M[1][3] + P.Z * M[2][3] + P.W * M[3][3];
    return Result;
}
