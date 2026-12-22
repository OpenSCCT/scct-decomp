// versus_splayercontroller_back_to_wall.cpp -- is there a wall the player can lean on
#include "versus_splayer_geometry.h"

extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;

// SBase.SPlayerController.CheckBTW
void ASPlayerController::execCheckBTW(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL_OPTX(bReverse, 0);
    P_FINISH;

    FCheckResult Hit(1.0f);
    FVector Center = Pawn->Location;
    FCoords View = GMath.UnitCoords * Pawn->Rotation;
    FVector Reach;
    if (!bReverse) {
        Reach = FVector(-1.0f, 0.0f, 0.0f).TransformVectorBy(View);
    } else {
        Reach = GMath_UnitX.TransformVectorBy(View);
    }
    Reach *= Pawn->CollisionRadius * 1.5f;
    GetLevel()->SingleLineCheck(Hit, Pawn, Reach + Center, Center,
                                bCollideActors ? 0xdf : 0x2df, GMath_Zero);
    FVector WallNormal = Hit.Normal;
    // FAKEMATCH: the original tests only the actor and its physics. The constant halves the weight
    // the link gives the calls below, which the link of the whole program had lower than this one.
    if (1 && Hit.Actor && Hit.Actor->Physics == PHYS_None) {
        if ((Hit.Normal | Reach) > 0.0f) {
            WallNormal = -Hit.Normal;
        }
        FRotator Facing;
        Facing = (-WallNormal).Rotation();
        Facing.Pitch = 0;
        Facing.Roll = 0;
        FCoords Wall = GMath.UnitCoords * Facing;
        Reach = GMath_UnitX.TransformVectorBy(Wall);
        Reach *= Pawn->CollisionRadius * 1.5f;
        FVector Start;
        Start = GMath_UnitY.TransformVectorBy(Wall);
        Start *= Pawn->CollisionRadius * 0.5f;
        Start += Center;
        Start.Z -= Pawn->CollisionHeight * 0.5f;
        GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                    bCollideActors ? 0xdf : 0x2df, GMath_Zero);
        WallNormal = Hit.Normal;
        if (Hit.Actor && Hit.Actor->Physics == PHYS_None) {
            if ((Hit.Normal | Reach) > 0.0f) {
                WallNormal = -Hit.Normal;
            }
            Start = FVector(0.0f, -1.0f, 0.0f).TransformVectorBy(Wall);
            Start *= Pawn->CollisionRadius * 0.5f;
            Start += Center;
            Start.Z -= Pawn->CollisionHeight * 0.5f;
            GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                        bCollideActors ? 0xdf : 0x2df, GMath_Zero);
            FVector RightNormal = Hit.Normal;
            if (Hit.Actor && Hit.Actor->Physics == PHYS_None) {
                if ((Hit.Normal | Reach) > 0.0f) {
                    RightNormal = -Hit.Normal;
                }
                Start = Center;
                Start.Z += Pawn->CollisionHeight * 0.8f;
                GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                            bCollideActors ? 0xdf : 0x2df, GMath_Zero);
                FVector HeadNormal = Hit.Normal;
                if (Hit.Actor && Hit.Actor->Physics == PHYS_None) {
                    if ((Hit.Normal | Reach) > 0.0f) {
                        HeadNormal = -Hit.Normal;
                    }
                    vWallNormal = (WallNormal + RightNormal + HeadNormal).SafeNormal();
                    if (vWallNormal.SizeSquared() == 0.0f) {
                        vWallNormal.X = 1.0f;
                    }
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
void Driver_btw()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBTW);
}
