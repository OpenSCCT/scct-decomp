// matrix.cpp -- the constructors of FScaleMatrix and FTranslationMatrix
#include "../build.h"
#include "../canvas/canvas_matrix.h"

// The three factors stand on the diagonal.
FScaleMatrix::FScaleMatrix(const FVector& Scale)
    : FMatrix(FPlane(Scale.X, 0, 0, 0),
              FPlane(0, Scale.Y, 0, 0),
              FPlane(0, 0, Scale.Z, 0),
              FPlane(0, 0, 0, 1))
{
}

// The distance stands in the last row.
FTranslationMatrix::FTranslationMatrix(const FVector& Delta)
    : FMatrix(FPlane(1, 0, 0, 0),
              FPlane(0, 1, 0, 0),
              FPlane(0, 0, 1, 0),
              FPlane(Delta.X, Delta.Y, Delta.Z, 1))
{
}
