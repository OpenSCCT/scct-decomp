// pawn_rotated_fall_physics.cpp -- falling of a pawn whose animation moves its root
#include "pawn_fall_layout.h"
#include "../../object/uclass_defaults.h"

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (Class != SomeBase)
        return Class->PrimeProduct % SomeBase->Prime == 0;
    return 1;
}

inline void AController::eventFellOutOfWorld()
{
    ProcessEvent(FindFunctionChecked(NAME_FellOutOfWorld, 0), 0, 0);
}

struct AController_eventCanBeDropAttacked_Parms {
    UBOOL ReturnValue;
};

inline UBOOL AController::eventCanBeDropAttacked()
{
    AController_eventCanBeDropAttacked_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CanBeDropAttacked, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASBasePawn::physFallingRotated -- moves a falling pawn by the root motion of its animation and
// turns it by DeltaRotation. A pawn of the other side right below is attacked instead.
void ASBasePawn::physFallingRotated(FLOAT DeltaTime, INT Iterations, FRotator DeltaRotation)
{
    if (Level->fDeathPawnHeight != 0.f && Location.Z < Level->fDeathPawnHeight
        && Controller->RemoteRole != ROLE_AutonomousProxy)
        Controller->eventFellOutOfWorld();

    // Land on a pawn of the other side that is right below.
    if (Role == ROLE_Authority) {
        for (INT i = GetLevel()->Actors.Num() - 1; i >= 0; i--) {
            AActor *Actor = GetLevel()->Actors(i);
            ASBasePawn *Other = (ASBasePawn *)Actor;
            if (Actor && Actor->IsA(ASBasePawn::StaticClass()) && Other->Controller
                && Other->Controller->eventCanBeDropAttacked() && Other->SPawnType != SPawnType) {
                FLOAT Fallen = ((ASPlayerController *)Controller)->fZMaxFalling - Location.Z;
                if ((Fallen < Fell_MinHeightForDmg
                     || Health > (Fallen - Fell_MinHeightForDmg)
                                     / (Fell_MaxHeightForDmg - Fell_MinHeightForDmg)
                                     * ((ASBasePawn *)GetClass()->GetDefaultObject())->Health)
                    && (Location - Other->Location).Size() < CollisionHeight * 2.1
                    && ((Other->Location - Location) | Rotation.Vector()) > 0.7) {
                    FLOAT Above = Location.Z - Other->Location.Z;
                    if (Above < CollisionHeight * 0.5 && Above >= -100.f
                        && Location.Z - CollisionHeight - Other->Location.Z
                               + Other->CollisionHeight > 50.f
                        && Velocity.Z < -800.0) {
                        FCheckResult Hit(1.f);
                        GetLevel()->SingleLineCheck(Hit, this, Location, Other->Location, 0x29f,
                                                    GMath_Zero);
                        if (Hit.Time == 1.f || Hit.Actor == Other) {
                            if (Other->bStickySkinned)
                                Controller->eventStickyBlast(Base);
                            else
                                Controller->eventDropAttack(Other);
                            return;
                        }
                    }
                }
            }
        }
    }

    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, FVector(0.f, 0.f, vDeltaMove.Z), Rotation, Hit);
    GetLevel()->MoveActor(this, FVector(vDeltaMove.X, vDeltaMove.Y, 0.f), Rotation + DeltaRotation,
                          Hit);
    if (Hit.Time < 1.f) {
        if (Hit.Normal.Z > 0.707f) {
            if (Controller)
                Controller->eventMyNotifyLanded(Hit.Normal, (1.f - Hit.Time) * DeltaTime,
                                                Hit.Actor);
        } else if (Controller) {
            Controller->eventNotifyHitWall(Hit.Normal, Hit.Actor);
        }
    }
    ASPlayerController *Player = (ASPlayerController *)Controller;
    if (Player && Player->fZMaxFalling < Location.Z)
        Player->fZMaxFalling = Location.Z;
}

void Escape(void *);

// Scaffolding for the link, not part of the unit.
void Driver_PhysFallingRotated(ASBasePawn *Pawn, FLOAT DeltaTime, FRotator *Turn)
{
    Escape((void *)&GMath_Zero);
    Pawn->physFallingRotated(DeltaTime, 0, *Turn);
}
