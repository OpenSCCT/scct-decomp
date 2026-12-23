// feet_checks.cpp -- what the player's feet can stand on or climb down
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// SBase.SPlayerController.CheckFeetZone
void ASPlayerController::execCheckFeetZone(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (!Pawn || !SBPawn || SBPawn->m_CurrentFeetRadius == 0.0f) {
        return;
    }
    FRotator Facing = Pawn->Rotation;
    Facing.Roll = 0;
    Facing.Pitch = 0;
    FCoords Coords = GMath.UnitCoords * Pawn->Location * Facing;
    FVector Center = SBPawn->m_CurrentFeetZone;
    Center += Pawn->PrePivot - Pawn->GetClass()->GetDefaultActor()->PrePivot;
    Center = Center.TransformPointBy(Coords);

    FLOAT Radius = SBPawn->m_CurrentFeetRadius;
    FLOAT NearestDistance = Radius;
    FLOAT SecondDistance = Radius;
    FGeometricElement *Nearest = 0;
    TArray<FGeometricElement *> &Elements = GetLevel()->GetElements(
        FVector(Center.X - Radius, Center.Y - Radius, Center.Z - Radius),
        FVector(Center.X + Radius, Center.Y + Radius, Center.Z + Radius), 500.0f);
    for (INT i = 0; i < Elements.Num(); i++) {
        FLOAT Distance = Elements(i)->Distance(Center);
        if (Distance < NearestDistance) {
            SecondDistance = NearestDistance;
            NearestDistance = Distance;
            Nearest = Elements(i);
        } else if (Distance < SecondDistance) {
            SecondDistance = Distance;
        }
    }
    if (Nearest) {
        switch (Nearest->GetKind()) {
        case GE_HandOverHand:
        case GE_Ledge:
        case GE_ZipLine:
            SBPawn->ZipP1 = ((FLedgeElement *)Nearest)->Start;
            SBPawn->ZipP2 = ((FLedgeElement *)Nearest)->End;
            break;
        case GE_Ladder:
        case GE_Pipe:
            SBPawn->ZipP1 = ((FLedgeElement *)Nearest)->Start;
            SBPawn->ZipP2 = ((FLedgeElement *)Nearest)->End;
            break;
        }
        switch (Nearest->GetKind()) {
        case GE_Ledge:
            CheckFeetLedge(Nearest, Center, Radius);
            break;
        case GE_Ladder:
            CheckTopLadder(Nearest, Center, Radius);
            break;
        case GE_Pipe:
            CheckTopPipe(Nearest, Center, Radius);
            break;
        }
    }
}

// The feet found a pipe that starts below the player. Name invented.
void ASPlayerController::CheckTopPipe(FGeometricElement *Element, const FVector &Center,
                                      FLOAT Radius)
{
    if (aForward * aForward + aStrafe * aStrafe < 16000000.0f) {
        FVector Closest, Direction;
        Element->FindClosest(Closest, Direction, Center);
        FVector First, Second;
        Element->GetEnds(First, Second);

        FVector View = Pawn->Rotation.Vector();
        View = View.SafeNormal();
        if ((Direction | View) > 0.7f && (Direction | Pawn->Acceleration.SafeNormal()) > 0.7
            && Center.Z > First.Z && Center.Z > Second.Z) {
            FVector Position = Second + (-Direction) * (Pawn->CollisionRadius + 15.0f);
            Position.Z = Pawn->Location.Z + 2.0f;
            FVector Side = Pawn->Location - Second;
            Side.Z = 0.0f;
            Side = Side.SafeNormal();
            bool bRight;
            if ((Side ^ Direction).Z > 0.0f) {
                Side.X = Direction.Y;
                Side.Y = -Direction.X;
                Position += Side * Pawn->CollisionRadius;
                bRight = false;
            } else {
                Side.X = -Direction.Y;
                Side.Y = Direction.X;
                Position += Side * Pawn->CollisionRadius;
                bRight = true;
            }

            FCheckResult Hit(1.0f);
            FVector Extent(35.0f, 35.0f, Pawn->CollisionHeight - 8.0f);
            FVector Start = Pawn->Location;
            FVector End = Position;
            Start.Z = Position.Z + 16.0f;
            End.Z = Start.Z;
            GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, 0x2df, Extent);
            if (Hit.Time == 1.0f) {
                FLOAT Forward, Sideways, Down;
                if (bRight) {
                    Forward = 96.3f;
                    Sideways = 38.67f;
                    Down = -181.7f;
                } else {
                    Forward = 97.3f;
                    Sideways = -39.17f;
                    Down = -186.15f;
                }
                End.Z -= 16.0f;
                Extent = FVector(26.0f, 26.0f, CollisionHeight);
                Start = End;
                Start += Forward * Direction;
                GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, 0x2df, Extent);
                if (Hit.Time == 1.0f) {
                    Extent = FVector(35.0f, 35.0f, CollisionHeight);
                    End = Start;
                    Side.X = Direction.Y;
                    Side.Y = -Direction.X;
                    End += Sideways * Side;
                    GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, 0x2df, Extent);
                    if (Hit.Time == 1.0f) {
                        Start = End;
                        Start.Z += Down;
                        Extent.Z = 87.5f;
                        GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, 0x2df, Extent);
                        if (Hit.Time == 1.0f) {
                            SBPawn->m_geoNormal = Direction;
                            SBPawn->vVandammePos = Position;
                            eventTopPipe(bRight);
                        }
                    }
                }
            }
        }
    }
}

// The feet found a ladder that starts below the player. Name invented.
void ASPlayerController::CheckTopLadder(FGeometricElement *Element, const FVector &Center,
                                        FLOAT Radius)
{
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Center);
    FVector First, Second;
    Element->GetEnds(First, Second);

    FVector View = Pawn->Rotation.Vector();
    View = View.SafeNormal();
    if ((Direction | View) > 0.9f && (Direction | Pawn->Acceleration.SafeNormal()) > 0.9
        && First.Z - 24.0f < Center.Z && Second.Z - 24.0f < Center.Z) {
        FVector Position = Second + (-Direction) * (72.0f - SBPawn->m_NarrowLadderArmsZone.X);
        Position.Z = Pawn->Location.Z + (Pawn->PrePivot.Z
                                         - Pawn->GetClass()->GetDefaultActor()->PrePivot.Z);

        FCheckResult Hit(1.0f);
        FVector Extent(35.0f, 35.0f, 71.5f);
        FVector Start = Pawn->Location;
        FVector End = Position;
        Start.Z = Position.Z + 16.0f;
        End.Z = Start.Z;
        GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, 0x243, Extent);
        if (Hit.Time == 1.0f) {
            Extent.Z = 87.5f;
            End.Z -= 16.0f;
            Start = End + Direction * 72.0f;
            GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, 0x243, Extent);
            if (Hit.Time == 1.0f) {
                End = Start;
                End.Z -= 192.0f;
                GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, 0x243, Extent);
                if (Hit.Time == 1.0f) {
                    SBPawn->m_geoNormal = Direction;
                    SBPawn->vVandammePos = Position;
                    eventTopLadder();
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_feet()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckFeetZone);
}
