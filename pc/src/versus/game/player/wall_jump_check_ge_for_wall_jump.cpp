// wall_jump_check_ge_for_wall_jump.cpp -- is there a ledge a jump to the wall ahead can reach
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// Engine.Material, as far as the wall jump needs it.
class UMaterial : public UObject {
public:
    BYTE  unk_28[0x8];
    UBOOL unk_30;
};

#define P_GET_FLOAT_REF(Var) \
    FLOAT Var##T = 0.0f; \
    GPropAddr = 0; \
    Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) { \
        GPropObject->NetDirty(GProperty); \
    } \
    FLOAT *Var = GPropAddr ? (FLOAT *)GPropAddr : &Var##T

// SBase.SPlayerController.CheckGEForWallJump
void ASPlayerController::execCheckGEForWallJump(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(X);
    P_GET_VECTOR(Y);
    P_GET_VECTOR(Z);
    P_GET_FLOAT_REF(GEZPosition);
    P_FINISH;

    FCheckResult Hit(1.0f);
    *(UBOOL *)Result = 0;

    // The wall ahead.
    FVector Start;
    Start = Pawn->Location;
    FVector Reach = X * fDistanceForContextualJump;
    GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                TRACE_Precise | TRACE_AllBlocking, *GMath_Zero.Vector);
    FVector WallNormal = Hit.Normal;
    if (!Hit.Actor || Hit.Actor->Physics != PHYS_None) {
        return;
    }
    FLOAT FacingAhead = Hit.Normal | Reach;
    if (FacingAhead > 0.0f) {
        WallNormal = -Hit.Normal;
    }
    if (Hit.Material && Hit.Material->unk_30) {
        return;
    }
    FLOAT AlongAhead = WallNormal | X;
    if (AlongAhead > -0.94f) {
        return;
    }
    DOUBLE Length = (Start - Hit.Location).Size2D();
    FLOAT Distance = Length;
    if (Distance < 105.0f || Distance > fDistanceForContextualJump) {
        return;
    }

    // The same wall higher up, then to both sides of it.
    Y = Z ^ X;
    Start.Z += 160.0f;
    GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                TRACE_Precise | TRACE_AllBlocking, *GMath_Zero.Vector);
    WallNormal = Hit.Normal;
    if (!Hit.Actor || Hit.Actor->Physics != PHYS_None) {
        return;
    }
    FLOAT FacingAbove = Hit.Normal | Reach;
    if (FacingAbove > 0.0f) {
        WallNormal = -Hit.Normal;
    }
    FLOAT AlongAbove = WallNormal | X;
    if (AlongAbove > -0.94f) {
        return;
    }
    if (appFabs((Start - Hit.Location).Size2D() - Distance) > 10.0f) {
        return;
    }
    Start.Z -= 87.5f;
    Start += Y * 35.0f;
    GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                TRACE_Precise | TRACE_AllBlocking, *GMath_Zero.Vector);
    WallNormal = Hit.Normal;
    if (!Hit.Actor || Hit.Actor->Physics != PHYS_None) {
        return;
    }
    FLOAT FacingSide = Hit.Normal | Reach;
    if (FacingSide > 0.0f) {
        WallNormal = -Hit.Normal;
    }
    FLOAT AlongSide = WallNormal | X;
    if (AlongSide > -0.94f) {
        return;
    }
    if (appFabs((Start - Hit.Location).Size2D() - Distance) > 12.75f) {
        return;
    }
    Start -= Y * 70.0f;
    GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start,
                                TRACE_Precise | TRACE_AllBlocking, *GMath_Zero.Vector);
    FVector End = Hit.Location;
    WallNormal = Hit.Normal;
    if (!Hit.Actor || Hit.Actor->Physics != PHYS_None) {
        return;
    }
    FLOAT FacingOtherSide = Hit.Normal | Reach;
    if (FacingOtherSide > 0.0f) {
        WallNormal = -Hit.Normal;
    }
    FLOAT AlongOtherSide = WallNormal | X;
    if (AlongOtherSide > -0.94f) {
        return;
    }
    if (appFabs((Start - Hit.Location).Size2D() - Distance) > 12.75f) {
        return;
    }

    // Room for the player up to the wall, and ground to land on before it.
    FVector From = Pawn->Location;
    FVector To = From + X * (Distance - 50.0f);
    GetLevel()->SingleLineCheck(Hit, Pawn, To, From,
                                TRACE_StopAtFirstHit | TRACE_AllBlocking,
                                FVector(35.0f, 35.0f, 87.5f));
    if (Hit.Time != 1.0f) {
        return;
    }
    From = Pawn->Location + X * (Distance - 55.0f);
    To = From;
    To.Z -= 50.0f;
    FVector Extent(35.0f, 35.0f, 60.0f);
    GetLevel()->SingleLineCheck(Hit, Pawn, To, From,
                                TRACE_StopAtFirstHit | TRACE_AllBlocking, Extent);
    if (Hit.Time == 1.0f) {
        return;
    }
    if (Distance > 130.0f) {
        From = Pawn->Location + X * (Distance - 130.0f);
        To = From;
        To.Z -= 50.0f;
        GetLevel()->SingleLineCheck(Hit, Pawn, To, From,
                                    TRACE_StopAtFirstHit | TRACE_AllBlocking, Extent);
        if (Hit.Time == 1.0f) {
            return;
        }
        if (Distance > 210.0f) {
            From = Pawn->Location + X * (Distance - 210.0f);
            To = From;
            To.Z -= 50.0f;
            GetLevel()->SingleLineCheck(Hit, Pawn, To, From,
                                        TRACE_StopAtFirstHit | TRACE_AllBlocking, Extent);
            if (Hit.Time == 1.0f) {
                return;
            }
        }
    }

    // The lowest ledge of the wall that is above the player's head.
    Start = End + Y * 35.0f;
    TArray<FGeometricElement *> &Elements = GetLevel()->GetElements(
        Start - FVector(30.0f, 30.0f, 0.0f), Start + FVector(30.0f, 30.0f, 300.0f), 500.0f);
    FVector Nearest = Start;
    if (Elements.Num() > 0) {
        FLOAT NearestHeight = 300.0f;
        for (INT i = 0; i < Elements.Num(); i++) {
            if (Elements(i)->GetKind() == GE_Ledge) {
                FVector First = ((FLedgeElement *)Elements(i))->Start;
                FVector Edge = ((FLedgeElement *)Elements(i))->Start
                    - ((FLedgeElement *)Elements(i))->End;
                if (appFabs((Pawn->Rotation.Vector() | Edge) / Edge.Size()) < 0.342f) {
                    FLOAT Height = First.Z - Start.Z;
                    if (Height <= NearestHeight && Height > 87.5f) {
                        FVector Closest;
                        ClosestPointOnSegment(Closest, Pawn->Location,
                            ((FLedgeElement *)Elements(i))->Start,
                                              ((FLedgeElement *)Elements(i))->End);
                        FVector Gap = Pawn->Location - Closest;
                        if (appFabs((FLOAT)appSqrt(Gap.Y * Gap.Y + Gap.X * Gap.X) - Distance)
                            <= 12.75f) {
                            NearestHeight = Height;
                            Nearest = First;
                        }
                    }
                }
            }
        }
    }

    From = Pawn->Location + X * (Distance - 40.0f);
    To = From;
    if (Nearest.Z - From.Z < 100.0f) {
        To.Z = From.Z + 200.0f;
    } else {
        To.Z = Nearest.Z;
    }
    Extent.Z = 87.5f;
    GetLevel()->SingleLineCheck(Hit, Pawn, To, From,
                                TRACE_StopAtFirstHit | TRACE_AllBlocking, Extent);
    if (Hit.Time < 1.0f) {
        return;
    }
    *GEZPosition = Nearest.Z;
    *(UBOOL *)Result = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_wall_jump()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckGEForWallJump);
}
