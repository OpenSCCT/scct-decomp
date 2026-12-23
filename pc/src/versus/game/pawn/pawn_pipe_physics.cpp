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
