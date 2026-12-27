#ifndef VERSUS_MATH_MATRIX_TYPES_H
#define VERSUS_MATH_MATRIX_TYPES_H

#include "plane.h"
#include "core_math.h"

extern FMatrix GIdentityMatrix;

// Retail 0x10981910 and 0x109819b0 (out of line in this build).
struct FScaleMatrix : public FMatrix
{
    FScaleMatrix(const FVector& Scale);
};

#endif
