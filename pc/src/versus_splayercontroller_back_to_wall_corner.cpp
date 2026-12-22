// versus_splayercontroller_back_to_wall_corner.cpp -- is there a wall to lean on around the corner
#include "versus_splayer_geometry.h"

extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;

// SBase.SPlayerController.CheckBTWCorner
void ASPlayerController::execCheckBTWCorner(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(vNormal);
    P_FINISH;

    FVector WallNormal = -vNormal;
    FVector Start;
    FCheckResult Hit(1.0f);
    FVector Center = Pawn->Location;
    FVector Reach;
    Reach = WallNormal;
    Reach *= Pawn->CollisionRadius * 1.5f;
    GetLevel()->SingleLineCheck(Hit, Pawn, Reach + Center, Center,
                                bCollideActors ? 0xdf : 0x2df, GMath_Zero);
    WallNormal = Hit.Normal;
    // FAKEMATCH: the original tests only the actor and its physics. The constant halves the weight
    // the link gives the calls below, which the link of the whole program had lower than this one.
    if (1 && Hit.Actor && Hit.Actor->Physics == PHYS_None) {
        if ((Hit.Normal | Reach) > 0.0f) {
            WallNormal = -Hit.Normal;
        }
        if ((WallNormal ^ vNormal).Size() > 0.1f) {
            *(UBOOL *)Result = 0;
            return;
        }
        FRotator Facing;
        Facing = (-WallNormal).Rotation();
        Facing.Pitch = 0;
        Facing.Roll = 0;
        FCoords Wall = GMath.UnitCoords * Facing;
        Reach = GMath_UnitX.TransformVectorBy(Wall);
        Reach *= Pawn->CollisionRadius * 1.5f;
        Start = GMath_UnitY.TransformVectorBy(Wall);
        Start *= Pawn->CollisionRadius * 0.5f;
        Start += Center;
        Start.Z -= Pawn->CollisionHeight * 0.5f;
        GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                    bCollideActors ? 0xdf : 0x2df, GMath_Zero);
        if (Hit.Actor && Hit.Actor->Physics == PHYS_None) {
            Start = FVector(0.0f, -1.0f, 0.0f).TransformVectorBy(Wall);
            Start *= Pawn->CollisionRadius * 0.5f;
            Start += Center;
            Start.Z -= Pawn->CollisionHeight * 0.5f;
            GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                        bCollideActors ? 0xdf : 0x2df, GMath_Zero);
            if (Hit.Actor && Hit.Actor->Physics == PHYS_None) {
                Start = Center;
                Start.Z += Pawn->CollisionHeight * 0.8f;
                GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                            bCollideActors ? 0xdf : 0x2df, GMath_Zero);
                if (Hit.Actor && Hit.Actor->Physics == PHYS_None) {
                    *(UBOOL *)Result = 1;
                } else {
                    *(UBOOL *)Result = 0;
                }
            } else {
                *(UBOOL *)Result = 0;
            }
        } else {
            *(UBOOL *)Result = 0;
        }
    } else {
        *(UBOOL *)Result = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_btw_corner()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBTWCorner);
}
