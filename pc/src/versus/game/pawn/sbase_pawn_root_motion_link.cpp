// sbase_pawn_root_motion_link.cpp -- what ASBasePawn::StartActionRootMotion calls
//
// Link context, not a unit: the bodies give the callees the register conventions retail uses. They
// are recorded elsewhere.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "sbase_pawn_moves.h"

// The outermost owner of an actor when that is a player controller, 0 otherwise.
AActor *GetTopOwner(AActor *Actor)
{
    while (Actor->Owner)
        Actor = Actor->Owner;
    if (Actor->bIsAPlayerController && Actor->IsA(&APlayerController::PrivateStaticClass))
        return Actor;
    return 0;
}

struct ASPlayerController_eventClientStopRM_Parms {
    INT TheAction;
};

// ASPlayerController::eventClientStopRM
void ASPlayerController::eventClientStopRM(INT TheAction)
{
    ASPlayerController_eventClientStopRM_Parms Parms;
    Parms.TheAction = TheAction;
    ProcessEvent(FindFunctionChecked(NAME_ClientStopRM, 0), &Parms, 0);
}
