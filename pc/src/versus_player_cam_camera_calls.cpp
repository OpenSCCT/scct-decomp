// versus_player_cam_camera_calls.cpp -- ordinary callers of what ASPlayerCam::UpdateCamera calls,
// linked in as context
//
// Never a unit of its own. Compiled without /GL, so the link keeps these functions on the calling
// conventions their declarations give, as in retail.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_camera_level.h"

void UseRotatorVector(FRotator *Rotations, FVector *Directions)
{
    Directions[0] = Rotations[0].Vector();
    Directions[1] = Rotations[1].Vector();
}

void UseInterpConstantTo(FLOAT *Values)
{
    Values[0] = FInterpConstantTo(Values[1], Values[2], Values[3], Values[4]);
}

void UseMoves(ULevel *Level, AActor *Actor, FVector *Vectors, FRotator *Rotations,
              FCheckResult *Hits, UBOOL *Flags)
{
    Flags[0] = Level->MoveActor(Actor, Vectors[0], Rotations[0], Hits[0], Flags[1], Flags[2],
                                Flags[3], Flags[4], Flags[5]);
    Flags[6] = Level->FarMoveActor(Actor, Vectors[1], Flags[7], Flags[8], Flags[9]);
    Flags[10] = Level->MoveActor(Actor, Vectors[2], Rotations[1], Hits[1], Flags[1], Flags[2],
                                 Flags[3], Flags[4], Flags[5]);
    Flags[11] = Level->FarMoveActor(Actor, Vectors[3], Flags[7], Flags[8], Flags[9]);
}
