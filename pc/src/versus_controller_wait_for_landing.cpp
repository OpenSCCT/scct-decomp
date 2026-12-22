// versus_controller_wait_for_landing.cpp -- the script native that waits for a pawn to land
#define CONTROLLER_MEMBERS \
    void eventLongFall() { ProcessEvent(FindFunctionChecked(NAME_LongFall, 0), 0, 0); } \
    void execPollWaitForLanding(FFrame &Stack, RESULT_DECL);
#include "versus_controller_layout.h"

enum { PHYS_Falling = 2 };

// AController::PollWaitForLanding: stops waiting once the pawn no longer falls, and tells the
// script when the time it allowed for the fall has passed.
void AController::execPollWaitForLanding(FFrame &Stack, RESULT_DECL)
{
    if (Pawn && Pawn->Physics != PHYS_Falling) {
        StateFrame->LatentAction = 0;
    } else {
        FLOAT DeltaSeconds = *(FLOAT *)Result;
        LatentFloat -= DeltaSeconds;
        if (LatentFloat < 0.f)
            eventLongFall();
    }
}
