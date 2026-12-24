// pawn_walking_step.cpp -- walks an SBasePawn over the floor

#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // defined below
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // defined below
#include "pawn_walking_step_layout.h"
#include "../../render/render_globals.h"
#include "../../math/core_math.h"

// FAKEMATCH: the originals are the members of FVector in versus/math/core_math.h, which give retail's bytes
// elsewhere. The calls of Square only bring the x87 products of this function into its order.
inline FLOAT FVector::Size() const { return appSqrt(Square(X) + Square(Y) + Square(Z)); }
inline FLOAT FVector::SizeSquared() const { return (Square(X) + Square(Y) + Square(Z)); }

// How far a wall is felt for beyond the pawn and how much its sides are drawn in. Name invented.
extern const FVector &GDownVector;

// The distances a pawn keeps from the floor it walks on. Names invented.
static const FLOAT MinFloorDistance = 1.39f;
static const FLOAT MaxFloorDistance = 1.42f;

#define MAX_STEP_HEIGHT     36.0f           // names invented
#define MAX_WALK_ITERATIONS 8
#define MAX_WALK_STEP       0.05f
#define SLIDE_DISTANCE      34.0f
#define MIN_FLOOR_NORMAL_Z  0.7f
#define SHORT_MOVE_SQUARED  0.009f
#define WALL_TRACE          0xd6
#define FLOOR_TRACE         0xdf

// ASBasePawn::physWalking
void ASBasePawn::physWalking(FLOAT DeltaTime, INT Iterations)
{
    if (!Controller) return;
    if (Base && Base->bIsAMover)
        ((ASPlayerController *)Controller)->fLastTimeOnAMover = Level->TimeSeconds;

    // A pawn that stands on another one attacks it.
    ASBasePawn *Below = (ASBasePawn *)Base;
    if (Below && Role == ROLE_Authority && Below->IsA(ASBasePawn::StaticClass())
        && Below->Controller && Below->Controller->eventCanBeDropAttacked()) {
        if (((ASBasePawn *)Base)->bStickySkinned) {
            Controller->eventStickyBlast(Base);
            return;
        }
        if (!bIsCrouched) {
            Controller->eventDropAttack((ASBasePawn *)Base);
            return;
        } else if (UnCrouch(1)) {
            Controller->eventDropAttack((ASBasePawn *)Base);
            return;
        }
    }

    FVector Speed;
    FVector AccelDir;
    if ((Physics == PHYS_RootMotion && bUseRootMotionAdditionnalPhysics)
        || Physics == PHYS_Repositionnal) {
        Speed = vDeltaMove;
        if (vDeltaMove.IsZero()) {
            AccelDir = vDeltaMove;
            GroundSpeed = 0.f;
        } else {
            AccelDir = vDeltaMove.SafeNormal();
        }
    } else {
        Velocity.Z = 0.f;
        Acceleration.Z = 0.f;
        if (Acceleration.IsZero()) {
            AccelDir = Acceleration;
            GroundSpeed = 0.f;
        } else {
            AccelDir = Acceleration.SafeNormal();
        }
        calcVelocity(AccelDir, DeltaTime, GroundSpeed, 8.f, 0, 1);
        Speed = Velocity;
        Speed.Z = 0.f;
    }

    FVector GravDir = GDownVector;
    FVector Down = GravDir * MAX_STEP_HEIGHT;
    FCheckResult Hit(1.f);
    FVector OldLocation = Location;
    FVector OldFloor = Floor;
    bJustTeleported = 0;
    // FAKEMATCH: the original is an expression that defines OldBase twice, not known, 0x1c6b40.
    // The test folds away. A plain copy of Base puts OldBase in another frame slot.
    AActor *OldBase = Base ? Base : 0;
    INT bCheckedFall = 0;
    FLOAT RemainingTime = DeltaTime;
    FVector Rest = GMath_Zero;
    FVector Undone = GMath_Zero;

    // Do not walk into a wall.
    FVector TestWalk = Speed * DeltaTime;
    TestWalk.Z = 0.f;
    FLOAT TestSize = TestWalk.Size();
    if (TestSize > 0.f) {
        FVector Start = Location - Down * 0.5f;
        FLOAT TestHeight = CollisionHeight + Down.Z * 0.5f;
        FVector Direction = TestWalk / TestSize;
        TestWalk += Direction * WallMargin;
        FVector Side(-Direction.Y, Direction.X, Direction.Z);
        GetLevel()->SingleLineCheck(Hit, this, Start + TestWalk + Side * WallMargin, Start,
                                    WALL_TRACE,
                                    FVector(CollisionRadius - WallMargin,
                                            CollisionRadius - WallMargin, TestHeight));
        if (Hit.Time == 1.f || (FLOAT)fabs(Direction | Hit.Normal) > 0.0001f) {
            // FAKEMATCH: the original is source the compiler removed or numbered away, not known.
            // This block leaves no code. It moves the compiler's symbol numbers by the count that
            // gives retail's operand order and frame slots, 0x1c6b40.
            if (0) {
                processHitWall(2.f * Hit.Normal, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
                processHitWall(Floor, Base);
            }
            if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                    Hit.Actor->NotifyBump(this);
                    NotifyBump(Hit.Actor);
                }
                processHitWall(Hit.Normal, Hit.Actor);
                Velocity -= (Hit.Normal | Velocity) * Hit.Normal;
                Speed -= (Hit.Normal | Speed) * Hit.Normal;

                FVector TestWalk = Speed * DeltaTime;
                TestWalk.Z = 0.f;
                TestSize = TestWalk.Size();
                if (TestSize > 0.f) {
                    Side = TestWalk / TestSize;
                    FLOAT SideX = Side.X;
                    TestWalk += WallMargin * Side;
                    Side.X = -Side.Y;
                    Side.Y = SideX;
                    GetLevel()->SingleLineCheck(Hit, this, Start + TestWalk + WallMargin * Side,
                                                Start, WALL_TRACE,
                                                FVector(CollisionRadius - WallMargin,
                                                        CollisionRadius - WallMargin, TestHeight));
                    if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                        if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                            Hit.Actor->NotifyBump(this);
                            NotifyBump(Hit.Actor);
                        }
                        processHitWall(Hit.Normal, Hit.Actor);
                        Speed = GMath_Zero;
                    } else {
                        GetLevel()->SingleLineCheck(Hit, this,
                                                    Start + TestWalk - WallMargin * Side, Start,
                                                    WALL_TRACE,
                                                    FVector(CollisionRadius - WallMargin,
                                                            CollisionRadius - WallMargin,
                                                            TestHeight));
                        if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                            if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                                Hit.Actor->NotifyBump(this);
                                NotifyBump(Hit.Actor);
                            }
                            processHitWall(Hit.Normal, Hit.Actor);
                            Speed = GMath_Zero;
                        }
                    }
                }
            } else {
                GetLevel()->SingleLineCheck(Hit, this, Start + TestWalk - Side * WallMargin, Start,
                                            WALL_TRACE,
                                            FVector(CollisionRadius - WallMargin,
                                                    CollisionRadius - WallMargin, TestHeight));
                if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                    if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                        Hit.Actor->NotifyBump(this);
                        NotifyBump(Hit.Actor);
                    }
                    processHitWall(Hit.Normal, Hit.Actor);
                    Velocity -= (Hit.Normal | Velocity) * Hit.Normal;
                    Speed -= (Hit.Normal | Speed) * Hit.Normal;

                    FVector TestWalk = Speed * DeltaTime;
                    TestWalk.Z = 0.f;
                    TestSize = TestWalk.Size();
                    if (TestSize > 0.f) {
                        Side = TestWalk / TestSize;
                        FLOAT SideX = Side.X;
                        TestWalk += WallMargin * Side;
                        Side.X = -Side.Y;
                        Side.Y = SideX;
                        GetLevel()->SingleLineCheck(Hit, this,
                                                    Start + TestWalk + WallMargin * Side, Start,
                                                    WALL_TRACE,
                                                    FVector(CollisionRadius - WallMargin,
                                                            CollisionRadius - WallMargin,
                                                            TestHeight));
                        if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                            if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                                Hit.Actor->NotifyBump(this);
                                NotifyBump(Hit.Actor);
                            }
                            processHitWall(Hit.Normal, Hit.Actor);
                            Speed = GMath_Zero;
                        } else {
                            GetLevel()->SingleLineCheck(Hit, this,
                                                        Start + TestWalk - WallMargin * Side,
                                                        Start, WALL_TRACE,
                                                        FVector(CollisionRadius - WallMargin,
                                                                CollisionRadius - WallMargin,
                                                                TestHeight));
                            if (Hit.Actor && (Hit.Normal | TestWalk) * Hit.Time < WallMargin) {
                                if (!Hit.Actor->bWorldGeometry && !IsOwnedBy(Hit.Actor)) {
                                    Hit.Actor->NotifyBump(this);
                                    NotifyBump(Hit.Actor);
                                }
                                processHitWall(Hit.Normal, Hit.Actor);
                                Speed = GMath_Zero;
                            }
                        }
                    }
                }
            }
        }
    }

    while (RemainingTime > 0.f && Iterations < MAX_WALK_ITERATIONS && Controller) {
        Iterations++;
        FLOAT TimeStep;
        if (RemainingTime > MAX_WALK_STEP)
            TimeStep = Min(MAX_WALK_STEP, RemainingTime * 0.5f);
        else
            TimeStep = RemainingTime;
        RemainingTime -= TimeStep;
        FVector StepLocation = Location;
        FVector Delta = Speed * TimeStep;
        if (Delta.IsNearlyZero()) {
            RemainingTime = 0.f;
        } else {
            if (!bCanWalkOffLedges) {
                if (!m_AttackTarget) {
                    bCanWalkOffLedges = 1;
                } else {
                    Delta = CheckForLedges(AccelDir, Delta, GravDir, bCheckedFall, OldBase);
                    if (Delta.Size() == 0.f)
                        RemainingTime = 0.f;
                }
            }

            Rest = Delta;
            if (Delta.SizeSquared() < SHORT_MOVE_SQUARED)
                Delta = GMath_Zero;
            Rest -= Delta;
            GetLevel()->MoveActor(this, Delta, Rotation, Hit, 0, 0, 0, 0, &Undone);
            Rest += Undone;
            if (Hit.Time < 1.f) {
                Rest = GMath_Zero;
                FLOAT MoveSize = Delta.Size();
                FVector DesiredDir = Delta / MoveSize;
                if (bCanWalkOffLedges) {
                    FCheckResult StepHit(1.f);
                    stepUp(GravDir, DesiredDir, Delta * (1.f - Hit.Time), StepHit);
                    GetLevel()->SingleLineCheck(
                        StepHit, this, Location - FVector(0.f, 0.f, MaxFloorDistance + 0.1f),
                        Location, FLOOR_TRACE,
                        GetCylinderExtent());
                    if (StepHit.Time == 1.f || StepHit.Normal.Z < MIN_FLOOR_NORMAL_Z) {
                        GetLevel()->FarMoveActor(this, OldLocation);
                        Hit.Normal.Z = 0.f;
                        Hit.Normal = Hit.Normal.SafeNormal();
                        FVector Slide = (Delta - Hit.Normal * (Hit.Normal | Delta))
                            * (1.f - Hit.Time);
                        MoveSize = Slide.Size();
                        if (MoveSize > SHORT_MOVE_SQUARED) {
                            DesiredDir = Slide / MoveSize;
                            stepUp(GravDir, DesiredDir, Slide, StepHit);
                            GetLevel()->SingleLineCheck(
                                StepHit, this,
                                Location - FVector(0.f, 0.f, MaxFloorDistance + 0.1f), Location,
                                FLOOR_TRACE,
                                GetCylinderExtent());
                            if (StepHit.Time == 1.f || StepHit.Normal.Z < MIN_FLOOR_NORMAL_Z)
                                GetLevel()->FarMoveActor(this, OldLocation);
                        }
                    }
                }
                if (Physics == PHYS_Falling) {
                    RemainingTime += TimeStep
                        * (1.f - Min(1.f, (Location - StepLocation).Size2D() / MoveSize));
                    eventFalling();
                    Controller->eventFalling();
                    if (Physics == PHYS_Flying) {
                        Velocity = FVector(0.f, 0.f, AirSpeed);
                        Acceleration = FVector(0.f, 0.f, AccelRate);
                    }
                    startNewPhysics(RemainingTime, Iterations);
                    return;
                }
            }
        }

        // Keep to the floor.
        GetLevel()->SingleLineCheck(Hit, this, Location + Down, Location, FLOOR_TRACE,
                                    GetCylinderExtent());
        FLOAT FloorDistance = Hit.Time * MAX_STEP_HEIGHT;
        Floor = Hit.Normal;
        if (Hit.Normal.Z < MIN_FLOOR_NORMAL_Z && !Delta.IsNearlyZero()
            && (Delta | Hit.Normal) < 0.f) {
            FVector Rise(0.f, 0.f, SLIDE_DISTANCE);
            FVector Slide = Rise - Hit.Normal * (Rise | Hit.Normal);
            Slide *= -1.f;
            if (Slide.SizeSquared() < SHORT_MOVE_SQUARED)
                Slide = GMath_Zero;
            GetLevel()->MoveActor(this, Slide, Rotation, Hit, 0, 0, 0, 0, &Undone);
            Rest += Undone;
            if (Hit.Actor != Base)
                SetBase(Hit.Actor, Hit.Normal, 1);
        } else if (Hit.Time < 1.f && (Hit.Actor != Base || FloorDistance > MaxFloorDistance)) {
            GetLevel()->MoveActor(this, Down, Rotation, Hit, 0, 0, 0, 0, &Undone);
            Rest += Undone;
            if (Hit.Actor != Base)
                SetBase(Hit.Actor, Hit.Normal, 1);
        } else if (FloorDistance < MinFloorDistance) {
            FVector FloorNormal = Hit.Normal;
            FVector Rise(0.f, 0.f, (MinFloorDistance + MaxFloorDistance) * 0.5f - FloorDistance);
            GetLevel()->MoveActor(this, Rise, Rotation, Hit);
            Hit.Time = 0.f;
            Hit.Normal = FloorNormal;
        }

        // The flag is never set. The shipped editor's copy keeps it in a register and tests it at
        // 0x11203eed and 0x1120413e. Name invented.
        UBOOL bNoFloor = 0;
        if (!bNoFloor && Hit.Time < 1.f && Hit.Normal.Z >= MIN_FLOOR_NORMAL_Z) {
            // Slide down a slope that is too steep to stand on.
            if (Hit.Normal.Z < 1.f && Hit.Normal.Z * 8.f < 3.3f) {
                FVector Gravity(0.f, 0.f, -1500.f);
                // The shipped editor's copy takes the larger of 0.5 and 8 here, 0x11203f63.
                FVector Fall = DeltaTime * Gravity / (2.f * Max(0.5f, 8.f)) * DeltaTime;
                FVector Slide = Fall - Hit.Normal * (Fall | Hit.Normal);
                Delta = Slide;
                if ((Slide | Fall) >= 0.f) {
                    if (Slide.SizeSquared() < SHORT_MOVE_SQUARED)
                        Delta = GMath_Zero;
                    GetLevel()->MoveActor(this, Delta, Rotation, Hit, 0, 0, 0, 0, &Undone);
                    Rest += Undone;
                }
            }
        } else {
            if (!bNoFloor && bCanJump && !bCheckedFall && Controller
                && Controller->IsProbing(NAME_MayFall)) {
                bCheckedFall = 1;
                Controller->eventMayFall();
            }
            if (!bJustTeleported && !bNoFloor
                && (!bCanJump || (!bCanWalkOffLedges && (bIsWalking || bIsCrouched)))) {
                Velocity = GMath_Zero;
                Acceleration = GMath_Zero;
                GetLevel()->FarMoveActor(this, OldLocation);
                if (OldBase
                    && (OldBase->bStatic || OldBase->bWorldGeometry || !OldBase->bMovable))
                    SetBase(OldBase, OldFloor, 1);
                if (Controller)
                    Controller->MoveTimer = -1.f;
                return;
            }

            UBOOL bFall = FloorDistance > 32.f;
            if (!bFall) {
                FVector Extent = GetCylinderExtent();
                Extent.X *= 0.5f;
                Extent.Y *= 0.5f;
                GetLevel()->SingleLineCheck(Hit, this, Location + Down, Location, 0x2df, Extent);
                bFall = Hit.Time == 1.f;
            }
            if (bFall) {
                FLOAT DesiredDistance = Delta.Size();
                FLOAT Distance = (Location - StepLocation).Size2D();
                if (DesiredDistance == 0.f)
                    RemainingTime = 0.f;
                else
                    RemainingTime += TimeStep * (1.f - Min(1.f, Distance / DesiredDistance));
                if (!bJustTeleported && !bNoVelocityUpdate && Distance > 0.f)
                    Velocity = (Location - OldLocation) / (DeltaTime - RemainingTime);
                bNoVelocityUpdate = 0;
                Velocity.Z = 0.f;
                if (Controller && Controller->RemoteRole != ROLE_AutonomousProxy)
                    Controller->eventMyFalling(0.f);
                return;
            }
        }
    }

    if (!bJustTeleported && !bNoVelocityUpdate)
        Velocity = (Location + Rest - OldLocation) / DeltaTime;
    bNoVelocityUpdate = 0;
    Velocity.Z = 0.f;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_PhysWalking(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->ASBasePawn::physWalking(DeltaTime, 0);
}

// Never a unit of its own. The functions have their units elsewhere; the copies here are written on
// this header's classes, so that the link gives the caller the registers retail uses.

// The link reads the functions below as context. Other sources record them.

// 0x407a0

// 0x11dcd0
inline UBOOL FVector::IsNearlyZero() const
{
    return Abs(X) < 0.0001f && Abs(Y) < 0.0001f && Abs(Z) < 0.0001f;
}

// 0x92b40
__declspec(noinline) UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (Class != SomeBase)
        return Class->PrimeProduct % SomeBase->Prime == 0;
    return 1;
}

// 0x40450
__declspec(noinline) UBOOL UObject::IsProbing(FName ProbeName) const
{
    if (ProbeName.Index < NAME_ProbeFirst || ProbeName.Index >= NAME_ProbeEnd)
        return 1;
    if (!StateFrame)
        return 1;
    return (StateFrame->ProbeMask
            & ((unsigned __int64)1 << (ProbeName.Index - NAME_ProbeFirst))) != 0;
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

struct AController_eventCanBeDropAttacked_Parms {
    UBOOL ReturnValue;
};

// 0x1e7890
__declspec(noinline) UBOOL AController::eventCanBeDropAttacked()
{
    AController_eventCanBeDropAttacked_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CanBeDropAttacked, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// True when the state code of Object listens to one of the probe events. Name invented.
inline UBOOL Listens(UObject *Object, INT Name)
{
    return !Object->StateFrame
        || (Object->StateFrame->ProbeMask & ((unsigned __int64)1 << (Name - NAME_ProbeFirst))) != 0;
}

// 0x1e77f0
__declspec(noinline) void AActor::eventFalling()
{
    if (Listens(this, NAME_Falling))
        ProcessEvent(FindFunctionChecked(NAME_Falling, 0), 0, 0);
}

// 0x12f620
__declspec(noinline) void AController::eventMayFall()
{
    if (Listens(this, NAME_MayFall))
        ProcessEvent(FindFunctionChecked(NAME_MayFall, 0), 0, 0);
}

struct AController_eventMyFalling_Parms {
    FLOAT TimeLeft;
};

// 0x1e77c0
__declspec(noinline) void AController::eventMyFalling(FLOAT TimeLeft)
{
    AController_eventMyFalling_Parms Parms;
    Parms.TimeLeft = TimeLeft;
    ProcessEvent(FindFunctionChecked(NAME_MyFalling, 0), &Parms, 0);
}

UBOOL MoveActorBy(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                  FVector *HitLocation, FVector *HitNormal, FLOAT *Time, UBOOL Flags,
                  FVector *Undone);

// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780, which is 4328 bytes in retail. This body
// tells the link that it reads the move and the rotation and that it keeps no address.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, FVector *Undone)
{
    FVector Move = Delta;
    FVector Left = *Undone;
    FRotator Turned = NewRotation;
    FVector HitLocation = Hit.Location;
    FVector HitNormal = Hit.Normal;
    FLOAT Time = Hit.Time;
    UBOOL bMoved = MoveActorBy(this, Actor, Move, Turned, &HitLocation, &HitNormal, &Time,
                               bTest + bIgnorePawns + bIgnoreBases + bNoFail, &Left);
    Hit.Location = HitLocation;
    Hit.Normal = HitNormal;
    Hit.Time = Time;
    *Undone = Left;
    return bMoved;
}

UBOOL MoveActorTo(ULevel *Level, AActor *Actor, const FVector &Dest, UBOOL Flags);

// FAKEMATCH: the original is ULevel::FarMoveActor, 0x11b4b0. This body tells the link that no
// address is kept.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &DestLocation,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bAttachedMove)
{
    FVector Dest = DestLocation;
    return MoveActorTo(this, Actor, Dest, bTest + bNoCheck + bAttachedMove);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

UBOOL Driver_WalkCallees(ASBasePawn *A, ASBasePawn *B, AActor *Other, FVector *V)
{
    FVector N = V[0].SafeNormal();
    FVector M = V[1].SafeNormal();
    Escape(&N);
    Escape(&M);
    N += V[2] / V[3].X;
    M += V[4] / V[5].X;
    N -= V[4];
    M -= V[2];
    Escape(&N);
    Escape(&M);
    A->Controller->eventStickyBlast(Other);
    B->Controller->eventStickyBlast(A);
    A->Controller->eventDropAttack(B);
    B->Controller->eventDropAttack(A);
    A->Controller->eventMayFall();
    B->Controller->eventMayFall();
    A->Controller->eventMyFalling(V[1].X);
    B->Controller->eventMyFalling(V[1].Y);
    A->eventFalling();
    B->eventFalling();
    A->calcVelocity(V[1], V[2].X, V[2].Y, 8.f, 0, 1);
    B->calcVelocity(V[2], V[2].X, V[2].Y, 8.f, 1, 0);
    N = A->CheckForLedges(V[1], V[2], V[3], *(INT *)Other, Other->Base);
    M = B->CheckForLedges(V[4], V[2], V[3], *(INT *)Other, Other->Base);
    Escape(&N);
    Escape(&M);
    UBOOL Owned = Other->IsOwnedBy(A) + A->IsOwnedBy(Other) + B->IsOwnedBy(A);
    Owned += A->Controller->eventCanBeDropAttacked() + B->Controller->eventCanBeDropAttacked();
    Owned += V[0].IsZero() + V[1].IsZero() + V[2].IsNearlyZero() + V[3].IsNearlyZero();
    return Owned + A->UnCrouch(1) + B->UnCrouch(0);
}
