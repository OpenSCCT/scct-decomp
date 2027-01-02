// vector_axis_turn.h -- turns a vector around an axis by an angle in radians
#ifndef CAMPAIGN_MATH_VECTOR_AXIS_TURN_H
#define CAMPAIGN_MATH_VECTOR_AXIS_TURN_H

#include "app_math.h"
#include "core_math.h"

// VIEW: part of FVector, to be joined with core_math.h. The names are invented.
struct FVectorAxisTurn : public FVector {
    // 0x2dff0, this vector turned around Axis, which has length one. The AI uses it for directions.
    FVector TurnAroundAxis(FLOAT Radians, const FVector &Axis) const
    {
        FLOAT S = appSin(Radians);
        FLOAT C = appCos(Radians);
        FLOAT XY = Axis.X * Axis.Y;
        FLOAT YZ = Axis.Y * Axis.Z;
        FLOAT ZX = Axis.Z * Axis.X;
        FLOAT XS = Axis.X * S;
        FLOAT YS = Axis.Y * S;
        FLOAT ZS = Axis.Z * S;
        FLOAT OneMinusC = 1.0f - C;
        return FVector(
            (OneMinusC * (Axis.X * Axis.X) + C) * X + (OneMinusC * XY - ZS) * Y
                + (OneMinusC * ZX + YS) * Z,
            (OneMinusC * XY + ZS) * X + (OneMinusC * (Axis.Y * Axis.Y) + C) * Y
                + (OneMinusC * YZ - XS) * Z,
            (OneMinusC * ZX - YS) * X + (OneMinusC * YZ + XS) * Y
                + (OneMinusC * (Axis.Z * Axis.Z) + C) * Z);
    }
};

#endif
