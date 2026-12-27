// feet_checks.cpp -- what the feet and the back of the player find: ledges, zones, walls to lean
// on
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"
#include "../../math/core_math.h"
#include "../../object/uclass_defaults.h"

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

// Notes the direction away from a ledge the back feet found. Name invented.
bool ASPlayerController::CheckBackFeetLedge(FGeometricElement *Element, const FVector &Center,
                                            FLOAT Radius)
{
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Center);
    FVector First, Second;
    Element->GetEnds(First, Second);

    FVector View = Pawn->Rotation.Vector();
    View = View.SafeNormal();
    FLOAT Along = Direction.X;
    Direction.X = Direction.Y;
    Direction.Y = -Along;
    if ((View | Direction) > 0.0f) {
        Direction = -Direction;
    }
    SBPawn->vBackFeetNormal = Direction;
    return true;
}

// SBase.SPlayerController.CheckBackFeetZone
void ASPlayerController::execCheckBackFeetZone(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    bool bFound = false;
    if (Pawn && SBPawn) {
        if (SBPawn->m_CurrentFeetRadius != 0.0f) {
            FRotator Facing = Pawn->Rotation;
            Facing.Roll = 0;
            Facing.Pitch = 0;
            FCoords Coords = GMath.UnitCoords * Pawn->Location * Facing;
            FVector Center = SBPawn->m_CurrentFeetZone;
            Center.X = -Center.X;
            Center = Center.TransformPointBy(Coords);
            if (SBPawn->ZoneConfig) {
                Center.Z -= SBPawn->ZCDecal[SBPawn->ZoneConfig * 4];
            }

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
                if (Nearest->GetKind() == GE_Ledge) {
                    SBPawn->ZipP1 = ((FLedgeElement *)Nearest)->Start;
                    SBPawn->ZipP2 = ((FLedgeElement *)Nearest)->End;
                }
                if (Nearest->GetKind() == GE_Ledge) {
                    bFound = CheckBackFeetLedge(Nearest, Center, Radius);
                }
            }
        }
        *(UBOOL *)Result = bFound;
    }
}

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
    if (Hit.Actor && Hit.Actor->Physics == PHYS_None) {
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
        Reach = GMath_UnitX.Vector->TransformVectorBy(Wall);
        Reach *= Pawn->CollisionRadius * 1.5f;
        Start = GMath_UnitY.Vector->TransformVectorBy(Wall);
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
        Reach = GMath_UnitX.Vector->TransformVectorBy(View);
    }
    Reach *= Pawn->CollisionRadius * 1.5f;
    GetLevel()->SingleLineCheck(Hit, Pawn, Reach + Center, Center,
                                bCollideActors ? 0xdf : 0x2df, GMath_Zero);
    FVector WallNormal = Hit.Normal;
    if (Hit.Actor && Hit.Actor->Physics == PHYS_None) {
        if ((Hit.Normal | Reach) > 0.0f) {
            WallNormal = -Hit.Normal;
        }
        FRotator Facing;
        Facing = (-WallNormal).Rotation();
        Facing.Pitch = 0;
        Facing.Roll = 0;
        FCoords Wall = GMath.UnitCoords * Facing;
        Reach = GMath_UnitX.Vector->TransformVectorBy(Wall);
        Reach *= Pawn->CollisionRadius * 1.5f;
        FVector Start;
        Start = GMath_UnitY.Vector->TransformVectorBy(Wall);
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

// How far under a player's middle the floor may be. Name invented.
inline FLOAT FloorDepth(const APawn *Pawn)
{
    return Pawn->CollisionHeight + 36.0f;
}

// SBase.SPlayerController.CheckBTWEyes
// The result is 1 when there is a wall and a floor beside the player, -1 when the way is blocked or
// the floor is missing, and 0 when nothing is there.
void ASPlayerController::execCheckBTWEyes(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(ToRight);
    P_FINISH;
    INT Eyes = 0;

    FCoords View = GMath.UnitCoords * Pawn->Rotation;
    FVector Side = FVector(-1.0f, 0.0f, 0.0f).TransformVectorBy(View);
    FVector Reach = Side * (Pawn->CollisionRadius * 2.0f);
    FVector Extent(5.0f, 5.0f, 5.0f);
    if (!ToRight) {
        Side = GMath_UnitY.Vector->TransformVectorBy(View);
    } else {
        Side = FVector(0.0f, -1.0f, 0.0f).TransformVectorBy(View);
    }

    // The wall, seen from beside the player at the height of the eyes.
    FVector Start;
    Start = Pawn->Location + Side * (Pawn->CollisionRadius - 1.0f + 5.0f);
    Start.Z += Pawn->CollisionHeight * 0.8f;
    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, Pawn, Start + Reach, Start, TRACE_AllBlocking, Extent);
    if (Hit.Time < 1.0f) {
        Eyes = 1;

        // The floor, first under the player and then to the side.
        Start = Pawn->Location + Side * 5.0f;
        FVector End = Start;
        End.Z = Start.Z - FloorDepth(Pawn) + 5.0f;
        GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_AllBlocking, Extent);
        if (Hit.Time == 1.0f) {
            Start = Pawn->Location + Side * (Pawn->CollisionRadius - 1.0f + 5.0f);
            End = Start;
            End.Z -= FloorDepth(Pawn) - 5.0f;
            GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_AllBlocking, Extent);
            if (Hit.Time == 1.0f) {
                Eyes = -1;
            }
        } else {
            Start = Pawn->Location + Side * (Pawn->CollisionRadius - 1.0f + 5.0f);
            End = Start;
            End.Z = Hit.Location.Z - 31.0f;
            GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_AllBlocking, Extent);
            if (Hit.Time == 1.0f) {
                Eyes = -1;
            }
        }
    } else {
        FCheckResult SideHit(1.0f);
        GetLevel()->SingleLineCheck(SideHit, Pawn, Pawn->Location + Side * 100.0f, Pawn->Location,
                                    TRACE_AllBlocking, FVector(0.0f, 0.0f, 0.0f));
        if (SideHit.Time != 1.0f) {
            Eyes = -1;
        }
    }
    *(INT *)Result = Eyes;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_feet()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckFeetZone);
}

void Driver_back_feet(ASPlayerController *Controller, FFrame *Stack, void *Result)
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBackFeetZone);
}

void Driver_btw_corner()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBTWCorner);
}

void Driver_btw()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBTW);
}

void Driver_btw_eyes()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBTWEyes);
}
