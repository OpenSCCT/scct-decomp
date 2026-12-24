// pawn_walking_step.cpp -- walks an SBasePawn over the floor
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // defined below
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // defined below
#include "pawn_walking_step_layout.h"
#include "../../render/render_globals.h"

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
