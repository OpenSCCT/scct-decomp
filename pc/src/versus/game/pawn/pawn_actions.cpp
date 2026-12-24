// pawn_actions.cpp -- helpers of ASBasePawn::ExecuteAction and of the gadgets

#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "sbase_pawn_moves.h"
#include "../../mesh/mesh_instance_types.h"
#include "sbase_pawn_actions.h"

// ASBasePawn::StartActionRootMotion: gives an action control of the pawn through root motion, with
// the move and the turn to apply when it ends. A client that can no longer climb the ledge it is on
// is told to stop instead; the return value says whether the root motion started.
BYTE ASBasePawn::StartActionRootMotion(INT Action, FVector MoveAfter, FLOAT Yaw)
{
    AActor *Top = GetTopOwner(this);
    if (Top && !((APlayerController *)Top)->IsLocalPlayerController() && Action == SA_TOPLEDGE
        && CheckLedgeGrab(0) != 1) {
        ((ASPlayerController *)Controller)->eventClientStopRM(SA_TOPLEDGE);
        return 0;
    }
    vMoveAfterRM = MoveAfter;
    rRotAfterRM = (INT)Yaw;
    setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
    return 1;
}

// ASBasePawn::UpdateLeftPart: records whether the animation of channel 4 is in its left half.
void ASBasePawn::UpdateLeftPart()
{
    FLOAT Frame = MeshInstance->GetActiveAnimFrame(4);
    if (!(Frame < 0.1f || Frame > 0.6f))
        bIsLeftPart = 1;
    else
        bIsLeftPart = 0;
}

// ASBasePawn::FindGadgetOfClass: the pawn's gadget of exactly the given class, or 0.
ASGadget *ASBasePawn::FindGadgetOfClass(UClass *GadgetClass)
{
    for (ASGadget *Gadget = MyGadget; Gadget; Gadget = Gadget->MyGadget)
        if (Gadget->Class == GadgetClass)
            return Gadget;
    return 0;
}

// Link context, not a unit: the bodies give the callees the register conventions retail uses. They
// are recorded elsewhere.

// The link reads the functions below as context. Other sources record them.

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
