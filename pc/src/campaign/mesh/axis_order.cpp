// axis_order.cpp -- vectors whose axes change places. The names are invented.
#include "../math/core_math.h"

// RotateAxesLeft: Y comes first
void RotateAxesLeft(FVector &V)
{
    FLOAT Y = V.Y;
    V.Y = V.Z;
    V.Z = V.X;
    V.X = Y;
}

// RotateAxesRight: Z comes first
void RotateAxesRight(FVector &V)
{
    FLOAT Y = V.Y;
    V.Y = V.X;
    V.X = V.Z;
    V.Z = Y;
}
