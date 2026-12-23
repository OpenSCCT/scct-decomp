// pawn_zip_line_link.cpp -- script events the pawn physics sends, linked in as context
//
// Each body follows the recorded unit of that event (actor/actor_events_check_owner_updated.cpp and
// game/pawn/pawn_events.cpp), which declare their own classes. Never a unit.
#include "pawn_physics_layout.h"

struct AController_eventNotifyHitWall_Parms {
    FVector HitNormal;
    AActor *Wall;
    UBOOL   ReturnValue;
};

__declspec(noinline) UBOOL AController::eventNotifyHitWall(FVector HitNormal, AActor *Wall)
{
    AController_eventNotifyHitWall_Parms Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_NotifyHitWall)) {
        Parms.HitNormal = HitNormal;
        Parms.Wall = Wall;
        ProcessEvent(FindFunctionChecked(NAME_NotifyHitWall, 0), &Parms, 0);
    }
    return Parms.ReturnValue;
}

struct AController_eventDropAttack_Parms {
    ASBasePawn *PawnToAttack;
};

__declspec(noinline) void AController::eventDropAttack(ASBasePawn *PawnToAttack)
{
    AController_eventDropAttack_Parms Parms;
    Parms.PawnToAttack = PawnToAttack;
    ProcessEvent(FindFunctionChecked(NAME_DropAttack, 0), &Parms, 0);
}
