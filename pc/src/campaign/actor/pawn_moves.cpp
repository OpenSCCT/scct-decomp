// pawn_moves.cpp -- how a character moves: the time a move may take, the paths it can use, and the ground it stands on
#include "../level/check_result.h"
#include "../level/level.h"
#include "controllers.h"
#include "pawns.h"

// APawn::SetMoveTimer: how long the controller tries a move over a distance before it gives up. The name is invented.
void APawn::SetMoveTimer(FLOAT Distance)
{
    FLOAT Speed = 200.0f;
    if (Controller) {
        if (Physics == PHYS_Walking) {
            Speed = GroundSpeed;
        } else if (Physics == PHYS_Falling) {
            Speed = GroundSpeed;
        } else if (Physics == PHYS_Flying) {
            Speed = AirSpeed;
        }
        Speed *= DesiredSpeed;
        if (Speed == 0.0f) {
            Controller->MoveTimer = 0.5f;
        } else {
            FLOAT Slack = Distance * 1.5f;
            Controller->MoveTimer = 1.0f + Slack / Speed;
        }
    }
}

// APawn::GetMoveFlags: what the paths of the level may ask of the character. The name is invented.
INT APawn::GetMoveFlags()
{
    return bCanWalk
        + 16 * bCanOpenDoors
        + 32 * Controller->bCanDoSpecial
        + 256
        + 64 * bCanClimbLadders
        + 512 * Controller->bIsPlayer
        + 1024 * bCanUseRetinalScanner
        + 2048 * bCanUseKeyPad;
}
