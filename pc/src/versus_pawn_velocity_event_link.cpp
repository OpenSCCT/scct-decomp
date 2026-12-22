// versus_pawn_velocity_event_link.cpp -- context of the velocity step: its script event (Versus)
#include "versus_pawn_velocity.h"

// AActor::eventModifyVelocity, the script event at 0x12f5c0; its caller needs its register use.
__declspec(noinline) void AActor::eventModifyVelocity(FLOAT DeltaTime, FVector OldVelocity)
{
    struct FParms {
        FLOAT   DeltaTime;
        FVector OldVelocity;
    } Parms;
    if (IsProbing(NAME_ModifyVelocity)) {
        Parms.OldVelocity = OldVelocity;
        Parms.DeltaTime = DeltaTime;
        ProcessEvent(FindFunctionChecked(NAME_ModifyVelocity), &Parms);
    }
}
