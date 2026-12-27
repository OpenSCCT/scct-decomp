// pawn_pipe_physics.cpp -- moves a pawn that climbs an upright pipe

#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_NEGATE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SCALE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "pawn_pipe_climb_layout.h"
#include "../../math/core_math.h"

FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point, const FVector &Origin,
                      const FVector &LinePoint);
FLOAT PointLineDist(const FVector &Point, const FVector &Start, const FVector &End);
INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current);

// ASBasePawn::physOnPipe. The name is that of the symbol list for this address.
void ASBasePawn::physOnPipe(FLOAT DeltaTime)
{
    bSimulateGravity = 0;

    // Hang the hands on the pipe and face it.
    FVector ArmsZone = m_PipeArmsZone;
    FCoords World = ToWorld();
    FVector Arms = ArmsZone.TransformPointBy(World);
    FVector Nearest;
    PointDistToLine(Nearest, Arms, ZipP1, ZipP2);
    bool bNewPipe = false;
    if (appFabs(ZipP1.X - NewZipP1.X) > 1.f || appFabs(ZipP2.X - NewZipP2.X) > 1.f
        || appFabs(ZipP1.Y - NewZipP1.Y) > 1.f || appFabs(ZipP2.Y - NewZipP2.Y) > 1.f) {
        bNewPipe = true;
        FLOAT FirstDistance = PointLineDist(NewZipP1, ZipP1, ZipP2);
        FLOAT SecondDistance = PointLineDist(NewZipP2, ZipP1, ZipP2);
        if (FirstDistance < SecondDistance)
            m_geoNormal = NewZipP2 - NewZipP1;
        else
            m_geoNormal = NewZipP1 - NewZipP2;
        FLOAT FirstHeight = (ZipP1.Z - Location.Z) - 20.f;
        FLOAT SecondHeight = (ZipP2.Z - Location.Z) - 20.f;
        if (ZipP2.Z > ZipP1.Z) {
            if (appFabs(FirstHeight) < appFabs(SecondHeight))
                m_geoNormal = -m_geoNormal;
        } else {
            if (appFabs(SecondHeight) < appFabs(FirstHeight))
                m_geoNormal = -m_geoNormal;
        }
        m_geoNormal *= (1.f / m_geoNormal.Size());
    }
    FVector Target;
    Target = Nearest + m_geoNormal * ArmsZone.X + (m_geoNormal ^ GMath_UnitZ) * ArmsZone.Y;
    FLOAT HandsHeight = Target.Z;
    Target.Z -= ArmsZone.Z;
    {
        FVector Delta = Target - Location;
        FLOAT Distance = (Delta.Size());
        FVector Step = Delta.SafeNormal() * (DeltaTime * 500.f);
        FVector Move;
        if (Step.Size() < Distance && Distance > 0.1f)
            Move = Step;
        else
            Move = Delta;
        FCheckResult Hit(1.f);
        FRotator OldRotation = Rotation;
        FRotator Facing = (-m_geoNormal.SafeNormal()).Rotation();
        INT Yaw = Facing.Yaw & 0xfffc;
        FRotator NewRotation;
        NewRotation.Pitch = Facing.Pitch & 0xfffc;
        NewRotation.Roll = 0;
        NewRotation.Yaw = FixedTurnTo(Yaw, DeltaTime * 16384.f, OldRotation.Yaw);
        if (bNewPipe) {
            INT Turn = (NewRotation.Yaw - OldRotation.Yaw) & 0xffff;
            if (Turn == 0) {
                ZipP1 = NewZipP1;
                ZipP2 = NewZipP2;
                if (Controller)
                    Controller->eventTopSynchro();
            }
        }
        BYTE bOldCollideWorld = bCollideWorld;
        bCollideWorld = 0;
        GetLevel()->MoveActor(this, Move, NewRotation, Hit);
        bCollideWorld = bOldCollideWorld;
    }

    // Climb, or slide down.
    FVector OldLocation = Location;
    FVector Accel = Acceleration;
    FLOAT Speed = Acceleration.X;
    Accel.X = 0.f;
    FVector Delta;
    FLOAT Slide = appFabs(Speed);
    if (Slide > 10.f) {
        Velocity.Z += Speed * DeltaTime;
        if (Velocity.Z < -450.f)
            Velocity.Z = -450.f;
        if (Velocity.Z > 0.f)
            Velocity.Z = 0.f;
        Delta = Velocity * DeltaTime;
    } else {
        Delta = Accel * DeltaTime;
    }
    if (!Delta.IsZero()) {
        if (Delta.Z > 0.f) {
            bool bCheckTop = true;
            if (Slide < 10.f) {
                FVector OldZone = m_CurrentArmsZone;
                m_CurrentArmsZone = FVector(40.f, 0.f, 90.3f);
                FGeometricElement *Current = 0;
                FGeometricElement *Next = 0;
                FindClimbables(Current, Next);
                if (Next) {
                    if (Next->GetKind() == GEO_Fence) {
                        FVector Zone = m_ZipLineArmsZone;
                        FCoords Coords = ToWorld();
                        FVector FenceArms = Zone.TransformPointBy(Coords);
                        FVector OnFence;
                        PointDistToLine(OnFence, FenceArms, ((FLedgeElement *)Next)->Start,
                            ((FLedgeElement *)Next)->End);
                        FVector Gap = OnFence - Location - Zone;
                        FLOAT Distance = Gap.SizeSquared2D();
                        if (Gap.Z < 10.f && Distance < 400.f) {
                            Delta.Z -= Gap.Z - 5.63f;
                            if (Controller->RemoteRole != ROLE_AutonomousProxy) {
                                ZipP1 = ((FLedgeElement *)Next)->Start;
                                ZipP2 = ((FLedgeElement *)Next)->End;
                                // GMath_Zero is read through its member: its conversion would load
                                // the pointer earlier than retail does.
                                ((ASPlayerController *)Controller)
                                    ->eventZipLine(*GMath_Zero.Vector, FRotator(0, 0, 0));
                            }
                        }
                    }
                    if (Next->GetKind() == GEO_PipeH) {
                        FVector Zone = m_HandOverHandArmsZone;
                        FCoords Coords = ToWorld();
                        FVector PipeArms = Zone.TransformPointBy(Coords);
                        FVector OnPipe;
                        PointDistToLine(OnPipe, PipeArms, ((FLedgeElement *)Next)->Start,
                            ((FLedgeElement *)Next)->End);
                        FVector Gap = OnPipe - PipeArms;
                        FLOAT Distance = Gap.SizeSquared2D();
                        if (Gap.Z < -6.f && Distance < 600.f) {
                            Delta.Z = Gap.Z + Delta.Z + 6.f;
                            if (Controller->RemoteRole != ROLE_AutonomousProxy) {
                                NewZipP1 = ((FLedgeElement *)Next)->Start;
                                NewZipP2 = ((FLedgeElement *)Next)->End;
                                ((ASPlayerController *)Controller)->eventHandOverHand();
                            }
                        }
                        bCheckTop = false;
                    }
                }
                m_CurrentArmsZone = OldZone;
            }
            if (bCheckTop) {
                FLOAT Top = ZipP1.Z > ZipP2.Z ? ZipP1.Z : ZipP2.Z;
                if (HandsHeight + Delta.Z > Top && Acceleration.Z > 10.f) {
                    Delta.Z = Top - HandsHeight;
                    if (Controller->RemoteRole != ROLE_AutonomousProxy) {
                        if (CheckPipeTop(bIsLeftPart, Delta.Z, 0)) {
                            ((ASPlayerController *)Controller)->eventTopPipe(bIsLeftPart);
                        } else if (CheckPipeTop(bIsLeftPart, Delta.Z, 1)) {
                            ((ASPlayerController *)Controller)->eventTopPipeCrouch(bIsLeftPart);
                        } else {
                            FGeometricElement *Current = 0;
                            FGeometricElement *Next = 0;
                            FVector OldZone = m_CurrentArmsZone;
                            m_CurrentArmsZone = FVector(40.f, 0.f, 90.3f);
                            FindClimbables(Current, Next);
                            if (Next && Next->GetKind() == GEO_Ledge) {
                                FVector OnLedge;
                                FVector Normal;
                                Next->FindClosest(OnLedge, Normal, Arms);
                                FLOAT Distance = (OnLedge - Arms).SizeSquared2D();
                                if (Distance < 1000.f
                                    && appFabs(OnLedge.Z - Arms.Z) < 2.f)
                                    ((ASPlayerController *)Controller)->eventLedge();
                            }
                            m_CurrentArmsZone = OldZone;
                        }
                    }
                }
            }
        } else if (Slide < 10.f) {
            FVector OldZone = m_CurrentArmsZone;
            m_CurrentArmsZone = FVector(40.f, 0.f, -40.3f);
            FGeometricElement *Current = 0;
            FGeometricElement *Next = 0;
            FindClimbables(Current, Next);
            if (Next && Next->GetKind() == GEO_PipeH) {
                FVector Zone = m_HandOverHandArmsZone;
                FCoords Coords = ToWorld();
                FVector PipeArms = Zone.TransformPointBy(Coords);
                FVector OnPipe;
                PointDistToLine(OnPipe, PipeArms, ((FLedgeElement *)Next)->Start,
                    ((FLedgeElement *)Next)->End);
                FVector Gap = OnPipe - PipeArms;
                FLOAT Distance = Gap.SizeSquared2D();
                if (Gap.Z > -210.f && Distance < 600.f) {
                    Delta.Z = OnPipe.Z - -207.2f - m_HandOverHandArmsZone.Z - Location.Z;
                    Acceleration.Z = Delta.Z / DeltaTime;
                    if (Controller->RemoteRole != ROLE_AutonomousProxy) {
                        FCheckResult Hit(1.f);
                        FVector Start = Location;
                        FVector End = Start;
                        End.Z -= 207.2f;
                        FVector Extent(35.f, 35.f, 87.5f);
                        GetLevel()->SingleLineCheck(Hit, this, End, Start, 0x243, Extent);
                        if (Hit.Time == 1.f) {
                            FCoords Axes = GMath.UnitCoords / Rotation;
                            FVector Forward = End + Axes.XAxis * 97.9f + Axes.YAxis * 0.f;
                            GetLevel()->SingleLineCheck(Hit, this, Forward, End, 0x243, Extent);
                            if (Hit.Time == 1.f) {
                                NewZipP1 = ((FLedgeElement *)Next)->Start;
                                NewZipP2 = ((FLedgeElement *)Next)->End;
                                ((ASPlayerController *)Controller)->eventHandOverHand();
                            }
                        }
                    }
                }
            }
            m_CurrentArmsZone = OldZone;
        } else {
            FLOAT Bottom = (ZipP1.Z < ZipP2.Z ? ZipP1.Z : ZipP2.Z);
            FLOAT Height = m_HandOverHandArmsZone.Z + Location.Z - Bottom;
            if (Height < 210.f && Controller)
                Controller->eventTopSynchro();
        }
        FCheckResult Hit(1.f);
        GetLevel()->MoveActor(this, Delta, Rotation, Hit);
        if (Hit.Time < 1.f && Hit.Normal.Z > 0.f && Controller)
            Controller->eventNotifyHitWall(Hit.Normal, Hit.Actor);
    }
    Velocity = (Location - OldLocation) / DeltaTime;
}

// Scaffolding for the link, not part of the unit. Another object holds the pointer's address.
void Escape(void *);

void Driver_PhysOnPipe(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->physOnPipe(DeltaTime);
}

// Each body follows the recorded unit of that event (actor/actor_events_check_owner_updated.cpp,
// script/event_parameter_thunks.cpp and game/pawn/pawn_events.cpp), which declare their
// own classes. Never a unit.

// The link reads the functions below as context. Other sources record them.

// 0x927b0
FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : FIteratorActorList(InNext, 0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

struct AController_eventNotifyHitWall_Parms {
    FVector HitNormal;
    AActor *Wall;
    UBOOL   ReturnValue;
};

UBOOL AController::eventNotifyHitWall(FVector HitNormal, AActor *Wall)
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

struct ASPlayerController_eventZipLine_Parms {
    FVector  Position;
    FRotator Facing;
};

void ASPlayerController::eventZipLine(FVector Position, FRotator Facing)
{
    ASPlayerController_eventZipLine_Parms Parms;
    Parms.Position = Position;
    Parms.Facing = Facing;
    ProcessEvent(FindFunctionChecked(NAME_ZipLine, 0), &Parms, 0);
}

struct ASPlayerController_eventPipe_Parms {
    FVector  Position;
    FRotator Facing;
};

void ASPlayerController::eventPipe(FVector Position, FRotator Facing)
{
    ASPlayerController_eventPipe_Parms Parms;
    Parms.Position = Position;
    Parms.Facing = Facing;
    ProcessEvent(FindFunctionChecked(NAME_Pipe, 0), &Parms, 0);
}

struct ASPlayerController_eventOrthoPipeH_Parms {
    UBOOL bReverse;
};

void ASPlayerController::eventOrthoPipeH(UBOOL bReverse)
{
    ASPlayerController_eventOrthoPipeH_Parms Parms;
    Parms.bReverse = bReverse;
    ProcessEvent(FindFunctionChecked(NAME_OrthoPipeH, 0), &Parms, 0);
}

extern "C" void *__cdecl _alloca(unsigned int Size);
#define appAlloca(Size) ((Size) == 0 ? 0 : _alloca(((Size) + 7) & ~7))

// The element the pawn holds and the nearest one it can go on to. The body is that of the recorded
// unit in game/pawn/pawn_climbables.cpp. Name invented.
void ASBasePawn::FindClimbables(FGeometricElement *&Current,
                                                     FGeometricElement *&Next)
{
    if (m_CurrentArmsRadius == 0.f)
        return;

    FVector Zone = m_CurrentArmsZone;
    FCoords Coords = ToWorld();
    FVector Center = Zone.TransformPointBy(Coords);
    FLOAT Radius = m_CurrentArmsRadius;
    FLOAT Best = Radius;
    FLOAT BestNext = Radius;
    FVector Max(Center.X + Radius, Center.Y + Radius, Center.Z + Radius);
    FVector Min(Center.X - Radius, Center.Y - Radius, Center.Z - Radius);
    TArray<FGeometricElement *> &Elements = GetLevel()->GetElements(Min, Max, 500.f);
    if (Elements.Num() <= 0)
        return;

    FLOAT *Distances = (FLOAT *)appAlloca(Elements.Num() * sizeof(FLOAT));
    INT i;
    switch (Physics) {
    default:
        for (i = 0; i < Elements.Num(); i++)
            Distances[i] = Elements(i)->Distance(Center);
        break;
    case PHYS_OnPipeH:
        for (i = 0; i < Elements.Num(); i++) {
            FGeometricElement *Element = Elements(i);
            Distances[i] = Element->Distance(Center);
            if (Element->GetKind() == GEO_PipeH && Distances[i] < Best) {
                Best = Distances[i];
                Current = Element;
            }
        }
        break;
    case PHYS_OnPipe:
        for (i = 0; i < Elements.Num(); i++) {
            FGeometricElement *Element = Elements(i);
            Distances[i] = Element->Distance(Center);
            if (Element->GetKind() == GEO_Pipe && Distances[i] < Best) {
                Best = Distances[i];
                Current = Element;
            }
        }
        break;
    }

    if (!Current) {
        for (i = 0; i < Elements.Num(); i++) {
            if (Distances[i] < Best) {
                Best = Distances[i];
                Current = Elements(i);
            }
        }
        if (!Current)
            return;
    }

    for (i = 0; i < Elements.Num(); i++) {
        FGeometricElement *Element = Elements(i);
        INT Kind = Element->GetKind();
        if (Element == Current)
            continue;
        if (Current->GetKind() == GEO_Pipe
            && (Kind == GEO_PipeH || Kind == GEO_Fence || Kind == GEO_Ledge)
            && Distances[i] < BestNext) {
            BestNext = Distances[i];
            Next = Element;
        } else if (Current->GetKind() == GEO_PipeH && (Kind == GEO_Fence || Kind == GEO_Pipe)
                   && Distances[i] < Radius) {
            Next = Element;
            return;
        } else if (Current->GetKind() == GEO_Ledge && Kind == GEO_Pipe && Distances[i] < Radius) {
            Next = Element;
            return;
        } else if (Current->GetKind() == Kind && Distances[i] < BestNext) {
            if (Current->Touches(Element)) {
                BestNext = Distances[i];
                Next = Element;
            } else if (Current->GetKind() == GEO_Pipe && Kind == GEO_Pipe) {
                BestNext = Distances[i];
                Next = Element;
            }
        }
    }
}

// It tells the link what a caller of the retail function can rely on. Never a unit.

void LineChecked(AActor *Actor, FVector End, const FVector *Start, const FVector *Extent);

// FAKEMATCH: the original is ULevel::SingleLineCheck, 0x11d200
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    LineChecked(SourceActor, End, &Start, &Extent);
    Hit.Actor = SourceActor;
    Hit.Location = End;
    Hit.Normal = Extent;
    Hit.Item = TraceFlags;
    Hit.Time = Start.X;
    return Hit.Time > 0.f;
}

// Each body follows the recorded unit of that function (script/script_event_thunks.cpp,
// game/pawn/pawn_events.cpp, math/distance.cpp and game/pawn/sbase_pawn_pipe_top.cpp), which
// declare their own classes. Never a unit.

struct ASPlayerController_eventTopPipe_Parms {
    UBOOL bLeft;
};

void ASPlayerController::eventTopPipe(UBOOL bLeft)
{
    ASPlayerController_eventTopPipe_Parms Parms;
    Parms.bLeft = bLeft;
    ProcessEvent(FindFunctionChecked(NAME_TopPipe, 0), &Parms, 0);
}

struct ASPlayerController_eventTopPipeCrouch_Parms {
    UBOOL bLeft;
};

void ASPlayerController::eventTopPipeCrouch(UBOOL bLeft)
{
    ASPlayerController_eventTopPipeCrouch_Parms Parms;
    Parms.bLeft = bLeft;
    ProcessEvent(FindFunctionChecked(NAME_TopPipeCrouch, 0), &Parms, 0);
}

void ASPlayerController::eventLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_Ledge, 0), 0, 0);
}

void ASPlayerController::eventHandOverHand()
{
    ProcessEvent(FindFunctionChecked(NAME_HandOverHand, 0), 0, 0);
}

void AController::eventTopSynchro()
{
    ProcessEvent(FindFunctionChecked(NAME_TopSynchro, 0), 0, 0);
}

// 0x52350
FLOAT PointLineDist(const FVector &Point, const FVector &Start,
                                         const FVector &End)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT T = (Dir | Delta) / Dir.SizeSquared();
    Delta -= Dir * T;
    return Delta.Size();
}

// 0x1e2f70
BYTE ASBasePawn::CheckPipeTop(BYTE bLeft, FLOAT Up, BYTE bCrouched)
{
    FCheckResult Hit;
    Hit.Time = 1.f;
    FVector Start, End, Extent;
    FLOAT Forward, Height;
    Extent = FVector(35.f, 35.f, 87.5f);
    if (bCrouched) {
        Extent.Z = CrouchHeight;
        Forward = 92.7f;
        Height = 156.9f;
    } else {
        Forward = 79.4f;
        Height = 191.5f;
    }
    Start = Location;
    Start.Z += Up;
    FCoords Coords = GMath.UnitCoords / Rotation;
    BYTE Result = 0;
    End = Start
        + FVector(Coords.YAxis.X * 30.f, Coords.YAxis.Y * 30.f, Coords.YAxis.Z * 30.f);
    XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
    if (Hit.Time == 1.f) {
        Start = End;
        Start.Z += Height;
        XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
        if (Hit.Time == 1.f) {
            End = Start + Coords.YAxis * 15.f;
            XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
            if (Hit.Time == 1.f) {
                Start = End + Coords.XAxis * Forward;
                XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
                if (Hit.Time == 1.f)
                    Result = 1;
            }
        }
    }
    return Result;
}

// The bodies are those of the recorded units of these addresses (math/vector_operators.cpp to
// 0156.cpp, 0206.cpp, math/distance_closest_point_on_segment.cpp).
// game/pawn/pawn_pipe_climb_math_users.cpp holds some of them to the ordinary member convention.
// Never a unit.

// 0x40540
FVector operator^(const FVector &A, const FVector &B)
{
    return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}

// 0x405a0
FVector FVector::operator+(const FVector &V) const
{
    return FVector(X + V.X, Y + V.Y, Z + V.Z);
}

// 0x405d0
FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}

// 0x40600
FVector FVector::operator*(FLOAT Scale) const
{
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0x40630
FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}

// 0x40660
FVector FVector::operator-() const
{
    return FVector(-X, -Y, -Z);
}

// 0x406b0
FVector FVector::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}

// 0x406e0
FVector FVector::operator*=(FLOAT Scale)
{
    X *= Scale;
    Y *= Scale;
    Z *= Scale;
    return *this;
}

// FVector::operator/=
FVector FVector::operator/=(FLOAT Scale)
{
    FLOAT RScale = 1.f / Scale;
    X *= RScale;
    Y *= RScale;
    Z *= RScale;
    return *this;
}

// 0x40750
FLOAT FVector::Size() const
{
    return appSqrt(X * X + Y * Y + Z * Z);
}

// 0x40780
FLOAT FVector::SizeSquared() const
{
    return X * X + Y * Y + Z * Z;
}

// 0x407a0
UBOOL FVector::IsZero() const
{
    return X == 0.f && Y == 0.f && Z == 0.f;
}

// 0x40b20
FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

// FAKEMATCH: the original is FCoords::operator/, 0x411a0. This body only shows the link that the
// rotation's address is not kept.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    FCoords Coords = *this;
    Coords.XAxis.X *= (FLOAT)R.Pitch;
    Coords.YAxis.Y *= (FLOAT)R.Yaw;
    Coords.ZAxis.Z *= (FLOAT)R.Roll;
    return Coords;
}

// 0x41330
FVector FRotator::Vector()
{
    return (GMath.UnitCoords / *this).XAxis;
}

// 0x500c0
FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * (65535.f / (2.f * 3.1415927f)));
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * (65535.f / (2.f * 3.1415927f)));
    R.Roll = 0;
    return R;
}

// 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0x52c20. The last two parameters are the other way round in the recorded unit. The compiled body
// is the same, but the callers here hand the origin of the line over first.
__declspec(noinline) FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point,
                                           const FVector &Origin, const FVector &LinePoint)
{
    FVector Offset = Point - Origin;
    FVector Line = LinePoint - Origin;
    FVector Projected = Line * ((Line | Offset) / Line.SizeSquared());
    OutClosest = Projected + Origin;
    Offset -= Projected;
    return Offset.Size();
}

// 0x53200
__declspec(noinline) INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current)
{
    Current &= 0xFFFF;
    Desired &= 0xFFFF;
    INT Result = 0;
    if (Current == Desired)
        Result = Current;
    if (Current > Desired)
    {
        INT Delta = Current - Desired;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
    }
    else if (Desired > Current)
    {
        INT Delta = Desired - Current;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
    }
    return Result & 0xFFFF;
}
