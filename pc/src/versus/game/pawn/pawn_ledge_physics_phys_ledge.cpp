// pawn_ledge_physics_phys_ledge.cpp -- moves a pawn along the ledge it hangs from or stands on

#define VERSUS_SQRT_CALLED   // defined below
#include "pawn_ledge_layout.h"

// FAKEMATCH: the original is appSqrt of versus/math/core_math.h, which returns the root directly. The local
// is an extra step, which gives retail's order of two x87 stores in this function.
inline FLOAT appSqrt(FLOAT Value)
{
    FLOAT Result = (FLOAT)sqrt(Value);
    return Result;
}

FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point, const FVector &Origin,
                      const FVector &LinePoint);
INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current);
FLOAT FDist(const FVector &V1, const FVector &V2);
void OrderLedgeEnds(const FVector *&First, const FVector *&Second, const FVector &Corner,
                    const FVector &Direction);

enum { LEDGE_NORMAL, LEDGE_WAIST, LEDGE_BARRIER, LEDGE_FEET };

inline void AController::eventNoGE()
{
    ProcessEvent(FindFunctionChecked(NAME_NoGE, 0), 0, 0);
}

inline void AController::eventTopSynchro()
{
    ProcessEvent(FindFunctionChecked(NAME_TopSynchro, 0), 0, 0);
}

// ASBasePawn::physLedge: draws the pawn to its place on the ledge, moves it along the ledge and
// looks for the ledge round the corner or the pipe it comes to. The name is that of the symbol list
// for this address. The names of the locals are invented.
void ASBasePawn::physLedge(FLOAT DeltaTime, INT Iterations)
{
    FVector Accel = Acceleration;
    FVector OldLocation = Location;
    FVector Normal = ZipP1 - ZipP2;
    Normal.Z = 0.f;
    FVector Line = Normal;
    if (Normal.Size2D() > 0.f) {
        // The side of the ledge the pawn is on.
        FVector Facing = (GMath.UnitCoords / Rotation).XAxis;
        Facing = Facing.SafeNormal();
        FVector Back = Facing * 100.f;
        FVector Behind = Location - Back;
        if (((Behind - ZipP2) ^ Normal).Z > 0.f) {
            FLOAT OldX = Normal.X;
            Normal.X = Line.Y;
            Normal.Y = -OldX;
        } else {
            FLOAT OldX = Normal.X;
            Normal.X = -Line.Y;
            Normal.Y = OldX;
        }

        FVector Hands;
        if (TypeLedge != LEDGE_FEET) {
            FVector Back = Normal * m_LedgeGrabArmsZone.X;
            Hands = Location - Back;
            Hands.Z += m_LedgeGrabArmsZone.Z;
        } else {
            FVector Back = Normal * m_NormalFeetZone.X;
            Hands = Location - Back;
            Hands.Z += m_NormalFeetZone.Z;
        }
        FVector Nearest;
        PointDistToLine(Nearest, Hands, ZipP1, ZipP2);
        FLOAT OldDistance = (Nearest - ZipP1).Size();
        FLOAT Distance2 = (Nearest - ZipP2).Size();
        if (Distance2 < OldDistance)
            OldDistance = Distance2;

        {
            // Stay at the distance the kind of ledge asks for and face it.
            FVector Forward = -Normal;
            Normal.Normalize();
            Forward.Z = 0.f;
            Forward.Normalize();
            FRotator Facing;
            Facing.Yaw = Forward.Rotation().Yaw & 0xfffc;
            FVector Goal = Nearest + -Forward * 39.f;
            switch (TypeLedge) {
            case LEDGE_NORMAL:
                Goal.Z -= m_LedgeGrabArmsZone.Z;
                break;
            case LEDGE_WAIST:
                Goal.Z -= 20.f;
                Goal.X = Location.X;
                Goal.Y = Location.Y;
                break;
            case LEDGE_FEET:
                Goal.Z = (Nearest + FVector(0.f, 0.f, 50.5f)).Z;
                Goal.X = Location.X;
                Goal.Y = Location.Y;
                break;
            case LEDGE_BARRIER: {
                FLOAT Rise = Goal.Z - Location.Z;
                if (Rise >= 10.f)
                    Goal.Z -= 10.f;
                else
                    Goal.Z = Location.Z;
                Goal.X = Location.X;
                Goal.Y = Location.Y;
                break;
            }
            }
            FVector Delta = Goal - Location;
            FVector Whole = Delta;
            Delta = Normal * (Delta | Normal);
            Delta.Z = Whole.Z;
            FLOAT Distance = Delta.Size();
            FLOAT MaxStep = DeltaTime * 500.f;
            FVector Step = Delta.SafeNormal() * MaxStep;
            FVector Move;
            if (Step.Size() < Distance && Distance > 0.1f) {
                Move = Step;
            } else {
                Move = Delta;
                if (Rotation.Yaw == Facing.Yaw)
                    Controller->eventTopSynchro();
            }
            FCheckResult Hit(1.f);
            FRotator NewRotation = Rotation;
            NewRotation.Pitch = 0;
            NewRotation.Yaw = FixedTurnTo(Facing.Yaw, 3000.f, NewRotation.Yaw);
            NewRotation.Roll = 0;
            ULevel *Level = XLevel;
            Level->MoveActor(this, Move, NewRotation, Hit);
            Rotation.Pitch = Rotation.Roll = 0;
            if (Hit.Time < 1.f && Controller)
                Controller->eventNoGE();
        }

        if (TypeLedge != LEDGE_NORMAL) {
            Velocity = GMath_Zero;
            return;
        }

        // Always true here. The weights the compiler gave this block show one more test around it.
        // Which test the original made is not known.
        if (TypeLedge == LEDGE_NORMAL) {
            FLOAT NewDistance;
            {
                // Keep the hands off the ends of the ledge.
                FVector Moved = Acceleration * DeltaTime;
                FVector NewHands(Moved.X + Hands.X, Moved.Y + Hands.Y, Moved.Z + Hands.Z);
                PointDistToLine(Nearest, NewHands, ZipP1, ZipP2);
                bool bFirstEnd = 1;
                FVector ToFirst = Nearest - ZipP1;
                NewDistance = ToFirst.Size();
                FVector ToSecond = Nearest - ZipP2;
                FLOAT Other = ToSecond.Size();
                if (Other < NewDistance) {
                    NewDistance = Other;
                    bFirstEnd = 0;
                }
                if (NewDistance < OldDistance) {
                    if (NewDistance < 36.f && OldDistance > 36.f)
                        Acceleration *= (36.f - OldDistance) / (NewDistance - OldDistance);
                    else if (OldDistance <= 36.f && NewDistance < 36.f)
                        Acceleration.X = Acceleration.Y = Acceleration.Z = 0.f;
                } else if (NewDistance == OldDistance && OldDistance < 36.f) {
                    FVector Move;
                    if (bFirstEnd)
                        Move = (Nearest - ZipP1).SafeNormal() * (36.f - NewDistance);
                    else
                        Move = (Nearest - ZipP2).SafeNormal() * (36.f - NewDistance);
                    FCheckResult Hit(1.f);
                    ULevel *Level = XLevel;
                    Level->MoveActor(this, Move, Rotation, Hit);
                }
            }

            Velocity = GMath_Zero;
            FVector Move = Acceleration * DeltaTime;
            if (!Acceleration.IsZero()) {
                FCheckResult Hit(1.f);
                FVector Start = Location + Move;
                FVector End(Start.X, Start.Y, Start.Z + 50.f);
                FVector Extent(35.f, 35.f, 87.5f);
                ULevel *Level = XLevel;
                Level->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
                if (Hit.Time < 1.f)
                    Move = GMath_Zero;
            }
            if (!Move.IsZero()) {
                FCheckResult Hit(1.f);
                ULevel *Level = XLevel;
                Level->MoveActor(this, Move, Rotation, Hit);
                if (Hit.Time < 1.f) {
                    bSimulateGravity = 1;
                    if (Hit.Normal.Z > 0.707f) {
                        if (Controller)
                            Controller->eventMyNotifyLanded(
                                Hit.Normal, (1.f - Hit.Time) * DeltaTime, Hit.Actor);
                    } else if (Controller) {
                        Controller->eventNotifyHitWall(Hit.Normal, Hit.Actor);
                    }
                }
            }

            FGeometricElement *Current = 0;
            FGeometricElement *Next = 0;
            if (Controller && Controller->RemoteRole != ROLE_AutonomousProxy) {
                m_CurrentArmsZone = m_LedgeGrabArmsZone;
                m_CurrentArmsRadius = m_LedgeGrabArmsRadius;
                FindClimbables(Current, Next);
                if (Current && Current->GetKind() == GEO_Ledge) {
                    FVector Offset = Nearest - ((FLedgeElement *)Current)->Start;
                    FVector Line = ((FLedgeElement *)Current)->End
                        - ((FLedgeElement *)Current)->Start;
                    FLOAT Along = Offset | Line;
                    if (Along > 0.f && Along < Line.SizeSquared())
                        goto Found;
                }
                if (Next && Next->GetKind() == GEO_Ledge) {
                    FVector Offset = Nearest - ((FLedgeElement *)Next)->Start;
                    FVector Line = ((FLedgeElement *)Next)->End - ((FLedgeElement *)Next)->Start;
                    FLOAT Along = Offset | Line;
                    if (Along > 0.f && Along < Line.SizeSquared())
                        goto Found;
                }
                Controller->eventNoGE();
                return;
            }
Found:
            // Look for the ledge or the pipe on the side the pawn moves to.
            Current = 0;
            Next = 0;
            FVector OldArmsZone = m_CurrentArmsZone;
            FLOAT Side = 1.f;
            FCoords Coords = GMath.UnitCoords / Rotation;
            FVector &YAxis = Coords.YAxis;
            FLOAT Across = Accel.X * YAxis.X + Accel.Y * YAxis.Y;
            if (Across < 0.f)
                Side = -1.f;
            if (Accel.IsNearlyZero())
                Side = 0.f;
            m_CurrentArmsZone = FVector(37.f, Side * 35.f, 90.3f);
            FindClimbables(Current, Next);
            m_CurrentArmsZone = OldArmsZone;

            if (Next && !Accel.IsZero() && NewDistance < 37.f && OldDistance > NewDistance) {
                if (Current->GetKind() == GEO_Ledge && Next->GetKind() == GEO_Ledge) {
                    FVector First, Second, NextFirst, NextSecond;
                    Current->GetEnds(First, Second);
                    Next->GetEnds(NextFirst, NextSecond);
                    const FVector *Corner;
                    const FVector *End1;
                    const FVector *End2;
                    if (FDist(First, NextFirst) < 2.0) {
                        End1 = &Second;
                        End2 = &NextSecond;
                        Corner = &First;
                    } else if (FDist(First, NextSecond) < 2.0) {
                        End1 = &Second;
                        End2 = &NextFirst;
                        Corner = &First;
                    } else if (FDist(Second, NextFirst) < 2.0) {
                        End1 = &First;
                        End2 = &NextSecond;
                        Corner = &Second;
                    } else if (FDist(Second, NextSecond) < 2.0) {
                        End1 = &First;
                        End2 = &NextFirst;
                        Corner = &Second;
                    } else {
                        goto Done;
                    }
                    OrderLedgeEnds(End1, End2, Nearest, Normal);

                    FVector Point1, Point2, CornerPoint;
                    Point1 = *End1;
                    Point2 = *End2;
                    CornerPoint = *Corner;
                    FVector Side1 = Point1 - CornerPoint;
                    Side1.Z = 0.f;
                    FVector Direction1 = Side1.UnsafeNormal();
                    FVector Side2 = Point2 - CornerPoint;
                    Side2.Z = 0.f;
                    FVector Direction2 = Side2.UnsafeNormal();
                    if (appFabs((Direction1 ^ Direction2).Z) < 0.001f) {
                        // The two are in line: go on along the next one.
                        ZipP1 = *End1;
                        ZipP2 = *End2;
                    } else if (appFabs(Direction1 | Direction2) < 0.1f) {
                        bool bInner = 0;
                        if ((Direction1 ^ Direction2).Z < 0.0)
                            bInner = 1;
                        bool bLeft = 0;
                        FLOAT Cross = Accel.X * Normal.Y - Accel.Y * Normal.X;
                        if (Cross < 0.f)
                            bLeft = 1;
                        INT Turn;
                        if (bInner)
                            Turn = bLeft ? 1 : 0;
                        else
                            Turn = bLeft ? 3 : 2;

                        bool bFree = 1;
                        if (!bInner) {
                            FCheckResult Hit(1.f);
                            FVector Start = Location;
                            FVector Along = Normal ^ GMath_UnitZ;
                            if (Turn == 3)
                                Along = -Along;
                            FVector End = Along * 75.f + Start;
                            FVector Extent(35.f, 35.f, CollisionHeight);
                            ULevel *Level = XLevel;
                            Level->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
                            if (Hit.Time == 1.f) {
                                Start = End - Normal * 75.f;
                                ULevel *Level = XLevel;
                                Level->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
                                if (Hit.Time != 1.f)
                                    bFree = 0;
                            } else {
                                bFree = 0;
                            }
                        }
                        if (Controller && bFree) {
                            if (!(appFabs(ZipP1.X - ((FLedgeElement *)Next)->Start.X) > 1.f)
                                && !(appFabs(ZipP2.X - ((FLedgeElement *)Next)->End.X) > 1.f)
                                && !(appFabs(ZipP1.Y - ((FLedgeElement *)Next)->Start.Y) > 1.f)
                                && !(appFabs(ZipP2.Y - ((FLedgeElement *)Next)->End.Y) > 1.f))
                                Controller->eventChangeLedge(Turn,
                                    ((FLedgeElement *)Current)->Start,
                                    ((FLedgeElement *)Current)->End);
                            else
                                Controller->eventChangeLedge(Turn, ((FLedgeElement *)Next)->Start,
                                    ((FLedgeElement *)Next)->End);
                        }
                    }
                }
            } else if (Current && Next) {
                if (Current->GetKind() == GEO_Pipe && Next->GetKind() == GEO_Ledge) {
                    FGeometricElement *Swap = Current;
                    Current = Next;
                    Next = Swap;
                }
                if (Current->GetKind() == GEO_Ledge && Next->GetKind() == GEO_Pipe
                    && ((FLedgeElement *)Current)->Start == ZipP1
                        && ((FLedgeElement *)Current)->End == ZipP2) {
                    FCoords World = ToWorld();
                    FVector Arms = m_PipeArmsZone.TransformPointBy(World);
                    FVector OnPipe;
                    PointDistToLine(OnPipe, Arms, ((FLedgeElement *)Next)->Start,
                        ((FLedgeElement *)Next)->End);
                    FVector Right = Coords.YAxis;
                    FVector Ahead = Coords.XAxis;
                    FVector Offset = OnPipe - Arms;
                    FLOAT Across = Offset | Right;
                    FLOAT Depth = Offset | Ahead;
                    if (appFabs(Across) < 46.f && appFabs(Offset.Z) < 2.f
                        && appFabs(Depth) < 16.f) {
                        m_geoNormal = ((FLadderElement *)Next)->Side
                            - ((FLedgeElement *)Next)->Start;
                        m_geoNormal.Normalize();
                        ZipP1 = ((FLedgeElement *)Next)->Start;
                        ZipP2 = ((FLedgeElement *)Next)->End;
                        Controller->eventTopPipe(Side < 0.f);
                    }
                }
            }
        }
    }
Done:
    Rotation.Roll = 0;
    Velocity = (Location - OldLocation) / DeltaTime;
}

// Scaffolding for the link, not part of the unit. Another object holds the pointer's address.
void Escape(const void *);

void Driver_PhysLedge(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape(GMath_Zero.Vector);
    Pawn->physLedge(DeltaTime, 0);
}

// The events follow their recorded units (script/event_mixed_thunks.cpp and
// script/script_event_thunks.cpp). Never a unit.

// The link reads the functions below as context. Other sources record them.

struct AController_eventChangeLedge_Parms {
    INT     Corner;
    FVector First;
    FVector Second;
};

__declspec(noinline) void AController::eventChangeLedge(INT Corner, FVector First, FVector Second)
{
    AController_eventChangeLedge_Parms Parms;
    Parms.Corner = Corner;
    Parms.First = First;
    Parms.Second = Second;
    ProcessEvent(FindFunctionChecked(NAME_ChangeLedge, 0), &Parms, 0);
}

struct AController_eventTopPipe_Parms {
    UBOOL bLeft;
};

__declspec(noinline) void AController::eventTopPipe(UBOOL bLeft)
{
    AController_eventTopPipe_Parms Parms;
    Parms.bLeft = bLeft;
    ProcessEvent(FindFunctionChecked(NAME_TopPipe, 0), &Parms, 0);
}

// The vector members follow their recorded units (math/box.cpp,
// math/vector_unsafe_normal.cpp and actor/actor_events_bullet_went_tru.cpp). Never a unit.

__declspec(noinline) UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

__declspec(noinline) UBOOL FVector::IsNearlyZero() const
{
    return appFabs(X) < 1.e-4f && appFabs(Y) < 1.e-4f && appFabs(Z) < 1.e-4f;
}

__declspec(noinline) FVector FVector::UnsafeNormal() const
{
    FLOAT Scale = 1.f / appSqrt(X * X + Y * Y + Z * Z);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
