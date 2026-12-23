// pawn_hand_pipe_physics.cpp -- moves a pawn hand over hand along a horizontal pipe
//
// A stretch of pipe is known by its two ends (ZipP1, ZipP2). Near an end the pawn slows down, holds
// on, or goes over to the pipe, fence or zip line that starts there.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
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
#include "pawn_hand_pipe_layout.h"

FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point, const FVector &Origin,
                      const FVector &LinePoint);
INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current);

// The check result constructor, 0x927b0.
inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0), Time(InTime),
      Item(-1), Material(0), bNonBlocking(0)
{
}

// AController::eventTopSynchro. The event name is entry 0x20c0 of the name table.
inline void AController::eventTopSynchro()
{
    ProcessEvent(FindFunctionChecked(NAME_TopSynchro, 0), 0, 0);
}

// AController::eventNoGE. The event name is entry 0x20b9 of the name table.
inline void AController::eventNoGE()
{
    ProcessEvent(FindFunctionChecked(NAME_NoGE, 0), 0, 0);
}

// ASBasePawn::physOnPipeH. The name is that of the symbol list for this address.
void ASBasePawn::physOnPipeH(FLOAT DeltaTime)
{
    FGeometricElement *Current = 0;
    FGeometricElement *Next = 0;
    FVector OldArmsZone = m_CurrentArmsZone;
    bSimulateGravity = 0;
    FLOAT HeightChange =
        (FLOAT)(CollisionHeight - ((ASBasePawn *)GetClass()->Defaults.Data)->CollisionHeight);
    if (appFabs(ZipP1.X - NewZipP1.X) > 1.f || appFabs(ZipP2.X - NewZipP2.X) > 1.f
        || appFabs(ZipP1.Y - NewZipP1.Y) > 1.f || appFabs(ZipP2.Y - NewZipP2.Y) > 1.f) {
        ZipP1 = NewZipP1;
        ZipP2 = NewZipP2;
    }

    bool bSlow;

    // Hang the hands on the pipe and face along it.
    FVector ArmsZone = m_HandOverHandArmsZone;
    FVector Arms = ArmsZone + Location;
    Arms.Z += HeightChange;
    FVector Dir;
    Dir = (ZipP1 - ZipP2).SafeNormal();
    if ((Rotation.Vector() | Dir) < 0.f)
        Dir = -Dir;
    FVector Nearest;
    PointDistToLine(Nearest, Arms, ZipP1, ZipP2);
    {
        FVector Goal;
        Goal = Nearest;
        Goal.Z -= ArmsZone.Z;
        Goal.Z -= HeightChange;
        FVector Delta = Goal - Location;
        FLOAT Distance = Delta.Size();
        FVector Step = Delta.SafeNormal() * (DeltaTime * 500.f);
        FRotator NewRotation = Rotation;
        FRotator DirRotation = Dir.Rotation();
        DirRotation.Yaw &= 0xfffc;
        {
            FVector Move;
            UBOOL bFar = Step.Size() < Distance && Distance > 0.1f;
            if (bFar) {
                Move = Step;
            } else {
                Move = Delta;
                if (Rotation.Yaw == DirRotation.Yaw)
                    Controller->eventTopSynchro();
            }
            FCheckResult Hit(1.f);
            NewRotation.Yaw = FixedTurnTo(DirRotation.Yaw, 1000.f, NewRotation.Yaw);
            NewRotation.Pitch = 0;
            NewRotation.Roll = 0;
            ULevel *Level = XLevel;
            Level->MoveActor(this, Move, NewRotation, Hit);
            if (Hit.Time < 1.f && Controller)
                Controller->eventNoGE();
        }
    }

    // Slow down near the end of the pipe.
    FLOAT OldDistance = (Nearest - ZipP1).Size();
    FLOAT OtherDistance = (Nearest - ZipP2).Size();
    if (OtherDistance < OldDistance)
        OldDistance = OtherDistance;
    FVector Move;
    PointDistToLine(Move, Arms + Dir * Acceleration.X * DeltaTime, ZipP1, ZipP2);
    bSlow = false;
    if (appFabs(Acceleration.X) < 120.f)
        bSlow = true;
    FLOAT NewDistance = (Move - ZipP1).Size();
    OtherDistance = (Move - ZipP2).Size();
    if (OtherDistance < NewDistance)
        NewDistance = OtherDistance;
    if (NewDistance < OldDistance) {
        FLOAT Limit = 27.f;
        if (Acceleration.X > 0.f && Acceleration.X < 120.f)
            Limit = 95.f;
        m_CurrentArmsZone = FVector(40.f, 0.f, 90.3f);
        FindClimbables(Current, Next);
        m_CurrentArmsZone = OldArmsZone;
        if (appFabs(Acceleration.X) >= 120.f && Next && Next->GetKind() == GEO_Fence) {
            Limit = 0.f;
            if (Controller->RemoteRole != 3 && NewDistance < 3.f) {
                ZipP1 = ((FLedgeElement *)Next)->Start;
                ZipP2 = ((FLedgeElement *)Next)->End;
                // GMath_Zero is read through its member: its conversion would load the pointer earlier
                // than retail does.
                ((ASPlayerController *)Controller)
                    ->eventZipLine(*GMath_Zero.Vector, FRotator(0, 0, 0));
            }
        }
        if (NewDistance < Limit && OldDistance > Limit)
            Acceleration *= (Limit - OldDistance) / (NewDistance - OldDistance);
        else if (OldDistance <= Limit && NewDistance < Limit)
            Acceleration.X = Acceleration.Y = Acceleration.Z = 0.f;
    }

    FVector OldLocation = Location;
    {
        FLOAT Speed = Acceleration.X;
        FVector Move, Delta;
        Move = Delta = Dir * Speed * DeltaTime;
        if (Delta.IsZero())
            goto Done;
        FCheckResult Hit(1.f);
        if (Acceleration.X > 0.f && Acceleration.X < 120.f) {
            GetLevel()->SingleLineCheck(Hit, this, Location + Delta + Dir * 140.f, Location, 0x201,
                                        GMath_Zero);
            if (Hit.Time < 1.f) {
                if (((ASBasePawn *)Hit.Actor)->ZoneConfig == 3
                    && !((Dir | Hit.Actor->Rotation.Vector()) > 0.f)) {
                    Move = GMath_Zero;
                } else {
                    GetLevel()->SingleLineCheck(Hit, this, Location + Delta + Dir * 70.f, Location,
                                                0x201, GMath_Zero);
                    if (Hit.Time < 1.f)
                        Move = GMath_Zero;
                }
            }
        }
        GetLevel()->MoveActor(this, Move, Rotation, Hit);
        if (Controller->RemoteRole == 3)
            goto Done;
        if (Hit.Time < 1.f && Controller)
            Controller->eventNotifyHitWall(Hit.Normal, Hit.Actor);
    }
    if (Next) {
        if (Current->GetKind() == GEO_Pipe)
            Next = Current;
        if (Next->GetKind() == GEO_PipeH && Current->GetKind() == GEO_PipeH && !bSlow) {
            if (ZipP1 == ((FLedgeElement *)Next)->Start && ZipP2 == ((FLedgeElement *)Next)->End)
                Next = Current;
            FVector Position;
            FVector Normal;
            Next->FindClosest(Position, Normal, Arms);
            Position.Z = Arms.Z;
            FLOAT Gap = (Position - Arms).SizeSquared2D();
            if (Gap < 961.f) {
                FCoords Coords = GMath.UnitCoords / Rotation;
                FVector NewDir;
                FLOAT FirstDistance = (Location - ((FLedgeElement *)Next)->Start).SizeSquared2D();
                FLOAT SecondDistance = (Location - ((FLedgeElement *)Next)->End).SizeSquared2D();
                if (FirstDistance < SecondDistance)
                    NewDir = ((FLedgeElement *)Next)->End - ((FLedgeElement *)Next)->Start;
                else
                    NewDir = ((FLedgeElement *)Next)->Start - ((FLedgeElement *)Next)->End;
                NewZipP1 = ((FLedgeElement *)Next)->Start;
                NewZipP2 = ((FLedgeElement *)Next)->End;
                if (NewDir.Y * Coords.XAxis.X - NewDir.X * Coords.XAxis.Y > 0.f)
                    ((ASPlayerController *)Controller)->eventOrthoPipeH(0);
                else
                    ((ASPlayerController *)Controller)->eventOrthoPipeH(1);
            }
        }
        if (Next->GetKind() == GEO_Pipe) {
            FVector PipeZone = m_PipeArmsZone;
            FCoords World = ToWorld();
            FVector PipeArms = PipeZone.TransformPointBy(World);
            FVector Position;
            FVector Normal;
            Next->FindClosest(Position, Normal, PipeArms);
            Position.Z = PipeArms.Z;
            FLOAT Distance = (Position - PipeArms).Size();
            FLOAT Reach = m_PipeArmsZone.X - 34.f;
            if (((FLedgeElement *)Next)->Start.Z > Location.Z
                && ((FLedgeElement *)Next)->End.Z > Location.Z) {
                Reach = 48.f - m_PipeArmsZone.X;
                if (Distance < Reach) {
                    FCheckResult Hit(1.f);
                    FCoords Coords = GMath.UnitCoords / Rotation;
                    FVector Start = Location;
                    FVector End = Start + Coords.XAxis * 86.35f;
                    FVector Extent(35.f, 35.f, 87.5f);
                    GetLevel()->SingleLineCheck(Hit, this, End, Start, 0x243, Extent);
                    if (Hit.Time == 1.f) {
                        Start = End;
                        Start.Z += 205.f;
                        GetLevel()->SingleLineCheck(Hit, this, Start, End, 0x243, Extent);
                        if (Hit.Time == 1.f) {
                            m_geoNormal = Normal;
                            ZipP1 = ((FLedgeElement *)Next)->Start;
                            ZipP2 = ((FLedgeElement *)Next)->End;
                            ((ASPlayerController *)Controller)
                                ->eventPipe(Position, FRotator(0, 0, 0));
                        }
                    }
                }
            } else if (Distance < Reach) {
                m_geoNormal = Normal;
                ZipP1 = ((FLedgeElement *)Next)->Start;
                ZipP2 = ((FLedgeElement *)Next)->End;
                ((ASPlayerController *)Controller)->eventPipe(Position, FRotator(0, 0, 0));
            }
        }
    }
Done:
    Velocity = (Location - OldLocation) / DeltaTime;
}

// Scaffolding for the link, not part of the unit. Another object holds the pointer's address.
void Escape(void *);

void Driver_PhysOnPipeH(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->physOnPipeH(DeltaTime);
}
