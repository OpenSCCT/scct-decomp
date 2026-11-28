#ifndef VERSUS_PAWN_COLLISION_MATH_H
#define VERSUS_PAWN_COLLISION_MATH_H

#include "versus_level_trace_vector.h"

FVector operator*(FLOAT Scale, const FVector &V);

struct FRotator {
    INT Pitch, Yaw, Roll;
    FVector Vector();
};

#endif
