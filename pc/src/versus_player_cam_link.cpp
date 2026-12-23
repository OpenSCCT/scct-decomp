// versus_player_cam_link.cpp -- FInterpConstantTo, linked in as context for the player camera
//
// Retail calls this function out of line; its callers know that it writes no memory.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_level.h"

__declspec(noinline) FLOAT FInterpConstantTo(FLOAT Current, FLOAT Target, FLOAT DeltaTime,
                                             FLOAT Speed)
{
    FLOAT MaxStep = DeltaTime * Speed;
    FLOAT Delta = Clamp(Target - Current, -MaxStep, MaxStep);
    return Delta + Current;
}
