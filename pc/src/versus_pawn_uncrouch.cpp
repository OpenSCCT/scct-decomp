// versus_pawn_uncrouch.cpp -- standing up from the crouched collision size
#include "versus_pawn_physics_layout.h"

struct ASBasePawn_eventEndCrouch_Parms {
    FLOAT HeightAdjust;
};

inline void ASBasePawn::eventEndCrouch(FLOAT HeightAdjust)
{
    ASBasePawn_eventEndCrouch_Parms Parms;
    Parms.HeightAdjust = HeightAdjust;
    ProcessEvent(FindFunctionChecked(NAME_EndCrouch, 0), &Parms, 0);
}

// ASBasePawn::UnCrouch. Restores the default collision size when there is headroom. With bTest
// it only reports whether there is. The name is descriptive, the counterpart of Crouch.
BYTE ASBasePawn::UnCrouch(UBOOL bTest)
{
    initSlowReplication = 1;
    if (Role == ROLE_SimulatedProxy && !bTest) {
        bIsCrouched = 0;
        return 0;
    }
    FCheckResult Hit(1.f);
    FLOAT HeightAdjust = ((AActor *)GetClass()->Defaults.Data)->CollisionHeight - CollisionHeight;
    FVector End = Location;
    End.Z += 2.f * HeightAdjust;
    GetLevel()->SingleLineCheck(Hit, this, End, Location, 0x2df,
                                FVector(CollisionRadius, CollisionRadius, CollisionHeight));
    BYTE bCanStand = Hit.Time == 1.f;
    if (bTest)
        return bCanStand;
    if (bCanStand) {
        PrePivot = ((AActor *)GetClass()->Defaults.Data)->PrePivot;
        SetCollisionSize(((AActor *)GetClass()->Defaults.Data)->CollisionRadius,
                         ((AActor *)GetClass()->Defaults.Data)->CollisionHeight);
        GetLevel()->MoveActor(this, FVector(0.f, 0.f, HeightAdjust), Rotation, Hit);
        bIsCrouched = 0;
        ZoneConfig = 0;
        ZoneConfigForClient = 0;
        eventEndCrouch(HeightAdjust);
    }
    return bIsCrouched;
}

// ASBasePawn::execCanUnCrouch
void ASBasePawn::execCanUnCrouch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(BYTE *)Result = UnCrouch(1);
}

// Scaffolding for the link, not part of the unit. Natives are called through a table.
void RegisterNative(Native Function);
void Driver_UnCrouch(ASBasePawn *Pawn)
{
    Pawn->UnCrouch(0);
    RegisterNative((Native)&ASBasePawn::execCanUnCrouch);
}
