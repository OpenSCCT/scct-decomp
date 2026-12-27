// pawn_falling_physics.cpp -- drops an SBasePawn under gravity

#include "pawn_falling_layout.h"
#include "../../render/render_globals.h"

// How far a wall is felt for beyond the pawn and how much its sides are drawn in. Name invented.

#define MINFLOORZ      0.7f         // names invented
#define FALLGRAVITY    -1500.f
#define MAXFALLSPEED2D 417.f
#define TERMINALSPEED  2500.f

// The velocity after a time under an acceleration. Half the acceleration is applied: that is what
// the function computes. Name invented.
inline FVector FallVelocity(FVector StartVelocity, FVector Accel, FLOAT Time)
{
    FVector NewVelocity = StartVelocity + Accel * 0.5f * Time;
    return NewVelocity;
}

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (Class != SomeBase)
        return Class->PrimeProduct % SomeBase->Prime == 0;
    return 1;
}

inline UBOOL FVector::Normalize()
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

inline void AController::eventFellOutOfWorld()
{
    ProcessEvent(FindFunctionChecked(NAME_FellOutOfWorld, 0), 0, 0);
}

// The distance between two points.
inline FLOAT FDist(const FVector &A, const FVector &B)
{
    FVector D(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
    return D.Size();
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

// ASBasePawn::physFalling -- the player steers a little, walls take the steering away, and a pawn
// of the other side below draws the falling pawn to itself.
void ASBasePawn::physFalling(FLOAT DeltaTime, INT Iterations)
{
    if (Level->fDeathPawnHeight != 0.f && Location.Z < Level->fDeathPawnHeight
        && Controller->RemoteRole != ROLE_AutonomousProxy)
        Controller->eventFellOutOfWorld();

    FVector OldAcceleration = Acceleration;
    FLOAT Control = AirControl;
    FLOAT MaxAccel = Control * AccelRate;
    FCheckResult Hit(1.f);
    FVector OldHitNormal;
    BYTE bHitWall = 0;
    BYTE bHitSecondWall = 0;

    Acceleration.Z = 0.f;
    FVector Velocity2D = Velocity;
    Velocity2D.Z = 0.f;
    FLOAT Speed2D = appSqrt(Velocity2D.SizeSquared());
    if (Speed2D < 10.f && Control > 0.f)
        MaxAccel += (10.f - Speed2D) / DeltaTime;
    else if (Control <= 0.05f)
        MaxAccel = 0.f;
    if (Acceleration.SizeSquared() > MaxAccel * MaxAccel) {
        Acceleration = Acceleration.SafeNormal();
        Acceleration *= MaxAccel;
    }

    // Do not steer into a wall.
    FVector TestWalk = (Velocity + Acceleration * 0.5f * DeltaTime) * DeltaTime;
    TestWalk.Z = 0.f;
    FLOAT TestSize = TestWalk.Size();
    if (TestSize > 0.f) {
        FVector Side = TestWalk / TestSize;
        TestWalk += Side * WallMargin;
        FLOAT SideX = Side.X;
        Side.X = -Side.Y;
        Side.Y = SideX;
        FVector Extent(CollisionRadius - WallMargin, CollisionRadius - WallMargin,
                       CollisionHeight - 10.f);
        GetLevel()->SingleLineCheck(Hit, this, Location + TestWalk + Side * WallMargin, Location,
                                    0xd6, Extent);
        if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
            if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                Hit.Actor->NotifyBump(this);
                NotifyBump(Hit.Actor);
            }
            processHitWall(Hit.Normal, Hit.Actor);
            OldHitNormal = Hit.Normal;
            bHitWall = 1;
            Acceleration -= Hit.Normal * (Hit.Normal | Acceleration);
            FLOAT Dot = Hit.Normal | Velocity;
            Velocity -= Hit.Normal * Dot;

            FVector TestWalk = (Velocity + Acceleration * 0.5f * DeltaTime) * DeltaTime;
            TestWalk.Z = 0.f;
            FLOAT TestSize = TestWalk.Size();
            if (TestSize > 0.f) {
                Side = TestWalk / TestSize;
                TestWalk += Side * WallMargin;
                SideX = Side.X;
                Side.X = -Side.Y;
                Side.Y = SideX;
                FVector Extent(CollisionRadius - WallMargin, CollisionRadius - WallMargin,
                               CollisionHeight - 10.f);
                GetLevel()->SingleLineCheck(Hit, this, Location + TestWalk + Side * WallMargin,
                                            Location, 0xd6, Extent);
                if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                    if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                        Hit.Actor->NotifyBump(this);
                        NotifyBump(Hit.Actor);
                    }
                    processHitWall(Hit.Normal, Hit.Actor);
                    Velocity.X = Velocity.Y = 0.f;
                    Acceleration.X = Acceleration.Y = 0.f;
                    bHitSecondWall = 1;
                } else {
                    FVector Extent(CollisionRadius - WallMargin, CollisionRadius - WallMargin,
                                   CollisionHeight - 10.f);
                    GetLevel()->SingleLineCheck(Hit, this, Location + TestWalk - Side * WallMargin,
                                                Location, 0xd6, Extent);
                    if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                        if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                            Hit.Actor->NotifyBump(this);
                            NotifyBump(Hit.Actor);
                        }
                        processHitWall(Hit.Normal, Hit.Actor);
                        Velocity.X = Velocity.Y = 0.f;
                        Acceleration.X = Acceleration.Y = 0.f;
                        bHitSecondWall = 1;
                    }
                }
            }
        }
        if (!bHitWall) {
            FVector Extent(CollisionRadius - WallMargin, CollisionRadius - WallMargin,
                           CollisionHeight - 10.f);
            GetLevel()->SingleLineCheck(Hit, this, Location + TestWalk - Side * WallMargin,
                                        Location, 0xd6, Extent);
            if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                    Hit.Actor->NotifyBump(this);
                    NotifyBump(Hit.Actor);
                }
                processHitWall(Hit.Normal, Hit.Actor);
                OldHitNormal = Hit.Normal;
                bHitWall = 1;
                Acceleration -= Hit.Normal * (Hit.Normal | Acceleration);
                Velocity -= Hit.Normal * (Hit.Normal | Velocity);

                FVector TestWalk = (Velocity + Acceleration * 0.5f * DeltaTime) * DeltaTime;
                TestWalk.Z = 0.f;
                FLOAT TestSize = TestWalk.Size();
                if (TestSize > 0.f) {
                    Side = TestWalk / TestSize;
                    TestWalk += Side * WallMargin;
                    SideX = Side.X;
                    Side.X = -Side.Y;
                    Side.Y = SideX;
                    FVector Extent(CollisionRadius - WallMargin, CollisionRadius - WallMargin,
                                   CollisionHeight - 10.f);
                    GetLevel()->SingleLineCheck(Hit, this, Location + TestWalk + Side * WallMargin,
                                                Location, 0xd6, Extent);
                    if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                        if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                            Hit.Actor->NotifyBump(this);
                            NotifyBump(Hit.Actor);
                        }
                        processHitWall(Hit.Normal, Hit.Actor);
                        Velocity.X = Velocity.Y = 0.f;
                        Acceleration.X = Acceleration.Y = 0.f;
                        bHitSecondWall = 1;
                    } else {
                        FVector Extent(CollisionRadius - WallMargin, CollisionRadius - WallMargin,
                                       CollisionHeight - 10.f);
                        GetLevel()->SingleLineCheck(Hit, this,
                                                    Location + TestWalk - Side * WallMargin,
                                                    Location, 0xd6, Extent);
                        if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                            if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                                Hit.Actor->NotifyBump(this);
                                NotifyBump(Hit.Actor);
                            }
                            processHitWall(Hit.Normal, Hit.Actor);
                            Velocity.X = Velocity.Y = 0.f;
                            Acceleration.X = Acceleration.Y = 0.f;
                            bHitSecondWall = 1;
                        }
                    }
                }
            }
        }
    }

    FLOAT RemainingTime = DeltaTime;
    m_AttackTarget = 0;

    // Look for a pawn of the other side to land on.
    if (Role == ROLE_Authority) {
        FLOAT BestAim = 0.92f;
        for (INT i = GetLevel()->Actors.Num() - 1; i >= 0; i--) {
            ASBasePawn *Other = (ASBasePawn *)GetLevel()->Actors(i);
            if (Other && Other->IsA(ASBasePawn::StaticClass()) && Other->Controller
                && Other->Controller->eventCanBeDropAttacked() && Other->SPawnType != SPawnType) {
                if (Other->Location.Z + 180.f < Location.Z && Velocity.Z < 0.f
                    && ((FLOAT)fabs(Velocity.X) > 40.f || (FLOAT)fabs(Velocity.Y) > 40.f)) {
                    FVector ToOther = Other->Location - Location;
                    FVector Heading = Velocity;
                    ToOther.Normalize();
                    Heading.Normalize();
                    Heading += Rotation.Vector();
                    Heading.Z -= 3.f;
                    Heading.Normalize();
                    FLOAT Aim = ToOther | Heading;
                    if (Aim >= BestAim) {
                        FCheckResult Hit(1.f);
                        FVector Above = Other->Location;
                        Above.Z += 100.f;
                        if (GetLevel()->SingleLineCheck(Hit, this, Above, Location, 0x29f,
                                                        GMath_Zero)) {
                            BestAim = Aim;
                            m_AttackTarget = Other;
                        }
                    }
                }

                // Attack a pawn close below and ahead, unless the fall hurts too much. Other is
                // tested again here: the test gives no instruction of its own, but without it
                // the link expands the vector operators that retail calls in this condition.
                FLOAT Fallen = ((ASPlayerController *)Controller)->fZMaxFalling - Location.Z;
                if ((Fallen < Fell_MinHeightForDmg
                     || Health > (Fallen - Fell_MinHeightForDmg)
                                     / (Fell_MaxHeightForDmg - Fell_MinHeightForDmg)
                                     * ((ASBasePawn *)(UObject *)GetClass()->Defaults.Data)->Health)
                    && FDist(Location, Other->Location) < CollisionHeight * 2.1
                    && Other && ((Other->Location - Location) | Rotation.Vector()) > 0.7) {
                    FLOAT Above = Location.Z - Other->Location.Z;
                    if (Above < CollisionHeight * 0.5
                        && Location.Z - CollisionHeight - Other->Location.Z
                               + Other->CollisionHeight > -100.f
                        && Velocity.Z < -800.0) {
                        FCheckResult Hit(1.f);
                        GetLevel()->SingleLineCheck(Hit, this, Location, Other->Location, 0x29f,
                                                    GMath_Zero);
                        if (Hit.Time == 1.f || Hit.Actor == Other) {
                            if (Other->bStickySkinned)
                                Controller->eventStickyBlast(Base);
                            else
                                Controller->eventDropAttack(Other);
                        }
                    }
                }
            }
        }
    }

    FVector OldLocation;
    while (RemainingTime > 0.f && Iterations < 8) {
        Iterations++;
        FLOAT TimeTick;
        if (RemainingTime > 0.05f)
            TimeTick = Min(0.05f, RemainingTime * 0.5f);
        else
            TimeTick = RemainingTime;
        RemainingTime -= TimeTick;

        OldLocation = Location;
        bJustTeleported = 0;
        FVector OldVelocity = Velocity;
        FVector Accel = Acceleration;
        Accel.Z += FALLGRAVITY;
        Velocity = FallVelocity(OldVelocity, Accel, TimeTick);

        if (m_AttackTarget) {
            FVector ToTarget = m_AttackTarget->Location - Location;
            if (ToTarget.Size() > 200.0) {
                ToTarget.Normalize();
                ToTarget *= 200.f;
            }
            FLOAT Pull = (m_AttackTarget->Velocity.Size() + 100.f) * 0.04f;
            if (Pull > 20.f)
                Pull = 20.f;
            ToTarget *= Pull;
            Velocity.X = (FLOAT)(ToTarget.X * 0.5) + Velocity.X * 0.5;
            Velocity.Y = (FLOAT)(ToTarget.Y * 0.5) + Velocity.Y * 0.5;
        }

        FVector Velocity2D = Velocity;
        Velocity2D.Z = 0.f;
        if (Velocity2D.SizeSquared() > MAXFALLSPEED2D * MAXFALLSPEED2D) {
            Velocity2D = Velocity2D.SafeNormal();
            Velocity2D = Velocity2D * MAXFALLSPEED2D;
            Velocity2D.Z = Velocity.Z;
            Velocity = Velocity2D;
        }

        FVector Delta = Velocity * TimeTick;
        FVector Rest = Delta;
        FVector Undone = GMath_Zero;
        if (Delta.SizeSquared2D() < 0.009f)
            Delta.X = Delta.Y = 0.f;
        Rest -= Delta;
        FLOAT FallSpeed = Velocity.Z;
        GetLevel()->MoveActor(this, Delta, Rotation, Hit, 0, 0, 0, 0, &Undone);
        Rest += Undone;
        if (bDeleteMe)
            return;

        if (Hit.Time < 1.f) {
            if (Hit.Actor->IsA(ASBasePawn::StaticClass()) && FallSpeed != Velocity.Z)
                return;
            if (Hit.Normal.Z >= MINFLOORZ) {
                RemainingTime += TimeTick * (1.f - Hit.Time);
                if (!bJustTeleported && Hit.Time > 0.1f && Hit.Time * TimeTick > 0.003f)
                    Velocity = (Location - OldLocation) / (Hit.Time * TimeTick);
                FLOAT LandSpeed = Velocity.Size2D();
                GroundSpeed = LandSpeed;
                if (LandFrom(Hit.Normal, Hit.Actor, RemainingTime, Iterations))
                    return;

                // The floor only holds an edge of the pawn: look for the wall to push it off.
                FCheckResult WallHit(1.f);
                FVector Feet = Location;
                Feet.Z -= CollisionHeight * 0.2f + 8.f;
                FVector Extent(CollisionRadius * 0.9f, CollisionRadius * 0.9f,
                               CollisionHeight * 0.9f);
                FVector Dir;
                if (bHitWall) {
                    Dir = -OldHitNormal;
                } else if (Velocity.SizeSquared2D() > 0.f) {
                    Dir = Velocity;
                    Dir.Z = 0.f;
                    Dir = -Dir.SafeNormal();
                } else {
                    Dir = FVector(1.f, 0.f, 0.f);
                }
                FVector End = Feet + Dir * 0.2f * CollisionRadius;
                GetLevel()->SingleLineCheck(WallHit, this, End, Feet, 0x97, Extent);
                FCheckResult PushHit(1.f);
                if (WallHit.Time < 1.f && WallHit.Normal.Z < 0.3f) {
                    GetLevel()->MoveActor(this, WallHit.Normal * 0.1f * CollisionRadius, Rotation,
                                          PushHit, 0, 0, 0, 0, &Undone);
                    if (PushHit.Time < 0.1f)
                        processLanded(WallHit.Normal, WallHit.Actor, RemainingTime, Iterations);
                } else {
                    End = Feet - Dir * 0.2f * CollisionRadius;
                    GetLevel()->SingleLineCheck(WallHit, this, End, Feet, 0x97, Extent);
                    if (WallHit.Time < 1.f && WallHit.Normal.Z < 0.3f) {
                        GetLevel()->MoveActor(this, WallHit.Normal * 0.1f * CollisionRadius,
                                              Rotation, PushHit, 0, 0, 0, 0, &Undone);
                        if (PushHit.Time < 0.1f)
                            processLanded(WallHit.Normal, WallHit.Actor, RemainingTime, Iterations);
                    } else {
                        FLOAT DirX = Dir.X;
                        Dir.X = -Dir.Y;
                        Dir.Y = DirX;
                        End = Feet + Dir * 0.2f * CollisionRadius;
                        GetLevel()->SingleLineCheck(WallHit, this, End, Feet, 0x97, Extent);
                        if (WallHit.Time < 1.f && WallHit.Normal.Z < 0.3f) {
                            GetLevel()->MoveActor(this, WallHit.Normal * 0.1f * CollisionRadius,
                                                  Rotation, PushHit, 0, 0, 0, 0, &Undone);
                            if (PushHit.Time < 0.1f)
                                processLanded(WallHit.Normal, WallHit.Actor, RemainingTime,
                                              Iterations);
                        } else {
                            End = Feet - Dir * 0.2f * CollisionRadius;
                            GetLevel()->SingleLineCheck(WallHit, this, End, Feet, 0x97, Extent);
                            if (WallHit.Time < 1.f && WallHit.Normal.Z < 0.3f) {
                                GetLevel()->MoveActor(this, WallHit.Normal * 0.1f * CollisionRadius,
                                                      Rotation, PushHit, 0, 0, 0, 0, &Undone);
                                if (PushHit.Time < 0.1f)
                                    processLanded(WallHit.Normal, WallHit.Actor, RemainingTime,
                                                  Iterations);
                            } else {
                                processLanded(WallHit.Normal, WallHit.Actor, RemainingTime,
                                              Iterations);
                                return;
                            }
                        }
                    }
                }
            } else {
                processHitWall(Hit.Normal, Hit.Actor);
                FVector FirstNormal = Hit.Normal;
                FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
                if (bHitWall) {
                    if ((OldHitNormal | Hit.Normal) < 0.f || bHitSecondWall) {
                        Slide = Delta;
                        TwoWallAdjust(Delta, Slide, Hit.Normal, OldHitNormal, Hit.Time);
                    }
                    bHitSecondWall = 1;
                } else {
                    bHitWall = 1;
                    OldHitNormal = FirstNormal;
                }
                if ((Slide | Delta) >= 0.f) {
                    Rest += Slide;
                    if (Slide.SizeSquared2D() < 0.009f)
                        Slide.X = Slide.Y = 0.f;
                    Rest -= Slide;
                    GetLevel()->MoveActor(this, Slide, Rotation, Hit, 0, 0, 0, 0, &Undone);
                    Rest += Undone;
                    if (Hit.Time < 1.f) {
                        if (Hit.Normal.Z >= MINFLOORZ) {
                            processLanded(Hit.Normal, Hit.Actor, 0.f, Iterations);
                            return;
                        }
                        processHitWall(Hit.Normal, Hit.Actor);
                        if (!bHitSecondWall) {
                            bHitSecondWall = 1;
                            FVector DesiredDir = Delta.SafeNormal();
                            TwoWallAdjust(DesiredDir, Slide, Hit.Normal, FirstNormal, Hit.Time);
                            // between two slopes that face each other
                            UBOOL bDitch = FirstNormal.Z > 0.f && Hit.Normal.Z > 0.f
                                           && Slide.Z == 0.f && (Hit.Normal | FirstNormal) < 0.f;
                            if (Slide.SizeSquared2D() < 0.009f)
                                Slide.X = Slide.Y = 0.f;
                            GetLevel()->MoveActor(this, Slide, Rotation, Hit, 0, 0, 0, 0, &Undone);
                            Rest += Undone;
                            if (bDitch || Hit.Normal.Z >= MINFLOORZ) {
                                processLanded(Hit.Normal, Hit.Actor, 0.f, Iterations);
                                return;
                            }
                        }
                    }
                }
                FLOAT OldVelocityZ = OldVelocity.Z;
                OldVelocity = (Location - OldLocation) / TimeTick;
                OldVelocity.Z = OldVelocityZ;
            }
        }

        if (!bJustTeleported) {
            Velocity = (Location + Rest - OldLocation) / TimeTick;
            if (Velocity.Z < OldVelocity.Z || OldVelocity.Z >= 0.f)
                Velocity.Z = 2.f * Velocity.Z - OldVelocity.Z;
            if (Velocity.SizeSquared() > TERMINALSPEED * TERMINALSPEED) {
                Velocity = Velocity.SafeNormal();
                Velocity *= TERMINALSPEED;
            }
        }
    }

    if (((ASPlayerController *)Controller)->fZMaxFalling < Location.Z)
        ((ASPlayerController *)Controller)->fZMaxFalling = Location.Z;
    Acceleration = OldAcceleration;
}

void Escape(void *);

// Scaffolding for the link, not part of the unit.
void Driver_PhysFalling(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->ASBasePawn::physFalling(DeltaTime, 0);
}

// Never a unit of its own. The functions have their units elsewhere; the copies here are written on
// this header's classes, so that the link gives the caller the registers retail uses.

// The link reads the functions below as context. Other sources record them.

// 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0xb0630
__declspec(noinline) void AActor::TwoWallAdjust(const FVector &DesiredDir, FVector &Delta,
                                                const FVector &HitNormal,
                                                const FVector &OldHitNormal, FLOAT HitTime)
{
    if ((OldHitNormal | HitNormal) <= 0.f) {
        FVector Dir = HitNormal ^ OldHitNormal;
        Dir = Dir.SafeNormal();
        Delta = Dir * ((Dir | Delta) * (1.f - HitTime));
        if ((Delta | DesiredDir) < 0.f)
            Delta = Delta * -1.f;
    } else {
        Delta = (Delta - HitNormal * (HitNormal | Delta)) * (1.f - HitTime);
        if ((Delta | DesiredDir) <= 0.f)
            Delta = GMath_Zero;
    }
}

struct AController_eventStickyBlast_Parms {
    AActor *Attached;
};

// 0x1e7860
__declspec(noinline) void AController::eventStickyBlast(AActor *Attached)
{
    AController_eventStickyBlast_Parms Parms;
    Parms.Attached = Attached;
    ProcessEvent(FindFunctionChecked(NAME_StickyBlast, 0), &Parms, 0);
}

struct AController_eventDropAttack_Parms {
    ASBasePawn *PawnToAttack;
};

// 0x1e7830
__declspec(noinline) void AController::eventDropAttack(ASBasePawn *PawnToAttack)
{
    AController_eventDropAttack_Parms Parms;
    Parms.PawnToAttack = PawnToAttack;
    ProcessEvent(FindFunctionChecked(NAME_DropAttack, 0), &Parms, 0);
}

struct AController_eventMyNotifyLanded_Parms {
    FVector HitNormal;
    FLOAT   TimeLeft;
    AActor *LandedOn;
    UBOOL   ReturnValue;
};

__declspec(noinline) UBOOL AController::eventMyNotifyLanded(FVector HitNormal, FLOAT TimeLeft,
                                                            AActor *LandedOn)
{
    AController_eventMyNotifyLanded_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.HitNormal = HitNormal;
    Parms.TimeLeft = TimeLeft;
    Parms.LandedOn = LandedOn;
    ProcessEvent(FindFunctionChecked(NAME_MyNotifyLanded, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// Whether a trace from the pawn down finds something close below it. Name invented.
__forceinline UBOOL IsFloorClose(ASBasePawn *P)
{
    FCheckResult Hit;
    Hit.Time = 1.f;
    FVector End = P->Location;
    End.Z -= P->CollisionHeight * 0.2f + 8.f;
    P->GetLevel()->SingleLineCheck(
        Hit, P, End, P->Location, 0x297,
        FVector(P->CollisionRadius, P->CollisionRadius, P->CollisionHeight) * 0.9f);
    return Hit.Time != 1.f;
}

// 0x1e4390
__declspec(noinline) UBOOL ASBasePawn::LandFrom(const FVector &HitNormal, AActor *HitActor,
                                                FLOAT RemainingTime, INT Iterations)
{
    if (!IsFloorClose(this))
        return 0;
    if (Controller && Controller->RemoteRole != ROLE_AutonomousProxy) {
        Floor = HitNormal;
        Controller->eventMyNotifyLanded(HitNormal, RemainingTime, HitActor);
        if (Physics == PHYS_Walking)
            Acceleration = Acceleration.SafeNormal();
        if (Physics != PHYS_RootMotion)
            startNewPhysics(RemainingTime, Iterations);
    }
    return 1;
}

UBOOL MoveActorBy(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                  FCheckResult *Hit, UBOOL Flags, FVector *Undone);

// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780, which is 4328 bytes in retail. This body
// tells the link that it reads the move and the rotation and that it keeps no address.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, FVector *Undone)
{
    FCheckResult Result = Hit;
    FVector Move = Delta;
    FVector Left = *Undone;
    FRotator Turned = NewRotation;
    UBOOL bMoved = MoveActorBy(this, Actor, Move, Turned, &Result,
                               bTest + bIgnorePawns + bIgnoreBases + bNoFail, &Left);
    Hit = Result;
    *Undone = Left;
    return bMoved;
}

UBOOL TraceLine(ULevel *Level, FCheckResult *Hit, AActor *SourceActor, const FVector &End,
                const FVector &Start, DWORD TraceFlags, const FVector &Extent);

// FAKEMATCH: the original is ULevel::SingleLineCheck, 0x11d200. This body tells the link that only
// the address of Start is handed on.
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    FCheckResult Result = Hit;
    FVector To = End;
    FVector Size = Extent;
    UBOOL bClear = TraceLine(this, &Result, SourceActor, To, Start, TraceFlags, Size);
    Hit = Result;
    return bClear;
}

UBOOL Driver_FallCallees(ASBasePawn *A, ASBasePawn *B, AActor *Other, FVector *V)
{
    FVector N = V[0].SafeNormal();
    FVector M = V[1].SafeNormal();
    Escape(&N);
    Escape(&M);
    N += V[2] / V[3].X;
    M += V[4] / V[5].X;
    Escape(&N);
    Escape(&M);
    A->Controller->eventMyNotifyLanded(V[1], 1.f, B);
    B->Controller->eventMyNotifyLanded(V[2], 2.f, A);
    A->Controller->eventStickyBlast(Other);
    B->Controller->eventStickyBlast(A);
    A->Controller->eventDropAttack(B);
    B->Controller->eventDropAttack(A);
    UBOOL Owned = Other->IsOwnedBy(A) + A->IsOwnedBy(Other) + B->IsOwnedBy(A);
    Owned += A->LandFrom(V[2], Other, V[3].X, 1);
    return Owned + B->LandFrom(V[4], A, V[5].X, 2);
}
