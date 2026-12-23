#ifndef VERSUS_GAME_PAWN_PAWN_COLLISION_MATH_H
#define VERSUS_GAME_PAWN_PAWN_COLLISION_MATH_H

#include "../../collision/level_trace_vector.h"

FVector operator*(FLOAT Scale, const FVector &V);

struct FRotator {
    INT Pitch, Yaw, Roll;
    FVector Vector();
};

#endif
