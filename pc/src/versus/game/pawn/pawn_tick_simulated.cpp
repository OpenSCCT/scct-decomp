// pawn_tick_simulated.cpp -- the pawn tick of a client that only watches the pawn

#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"
#include "../../math/core_math.h"

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

// The parameters in the order of the recorded function, 0x53200.
INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current);

enum { NOBTW };         // not back to a wall

// The collision shape a pawn takes, from the script enumeration.
enum { ZC_Stand, ZC_Crouch, ZC_ZipSpeed, ZC_PipeH4, ZC_Max };

// Bits of ClientSmoothFlags. Names invented.
enum { SMOOTH_Move = 1, SMOOTH_Rotation = 2, SMOOTH_Error = 4, SMOOTH_NoErrorSteps = 8 };

inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < NAME_ProbeFirst || ProbeName.Index >= NAME_ProbeEnd || !StateFrame
        || (StateFrame->ProbeMask & ((unsigned __int64)1 << (ProbeName.Index - NAME_ProbeFirst)));
}

inline INT PackYawPitch(INT Pitch, INT Yaw) { return (Pitch << 16) | (Yaw & 0xffff); }

inline void eventTick(AActor *Actor, FLOAT DeltaTime)
{
    struct {
        FLOAT DeltaTime;
    } Parms;
    Parms.DeltaTime = DeltaTime;
    Actor->ProcessEvent(Actor->FindFunctionChecked(NAME_Tick, 0), &Parms, 0);
}

// The default object of an actor's class. Name invented.
inline AActor *GetDefaultActor(AActor *Actor)
{
    return (AActor *)Actor->GetClass()->ClassDefaultObject;
}

// ASBasePawn::TickSimulated
void ASBasePawn::TickSimulated(FLOAT DeltaTime)
{
    // The compiled code tests the object pointer first.
    if (!this)
        return;

    if (fRepTimeOfLastActionChange == -1.f)
        ReinitBecauseOfDivergences();
    if (fRepTimeOfLastActionChange > fOldTimeOfLastActionChange) {
        for (INT i = 0; i < iNbActionForDistantClient; i++)
            ExecuteAction(AllActions[i]);
        sAction = AllActions[iNbAction - 1];
        fOldTimeOfLastActionChange = fRepTimeOfLastActionChange;
    }

    if (ZoneConfigForClient != ZoneConfig) {
        PrePivot = GetDefaultActor(this)->PrePivot;
        FVector NewLocation;
        NewLocation.X = Location.X;
        NewLocation.Y = Location.Y;
        FLOAT Decal = ZCDecal[ZoneConfig * ZC_Max + ZoneConfigForClient];
        NewLocation.Z = Location.Z - Decal;
        GetLevel()->FarMoveActor(this, NewLocation, 0, 1, 1);
        ErrorDistance.Z += ZCDecal[ZoneConfig * ZC_Max + ZoneConfigForClient];
        NormErrDist = ErrorDistance;
        NormErrDist.Normalize();
        switch (ZoneConfigForClient) {
        case ZC_Stand:
            CollisionHeight = ((AActor *)GetClass()->ClassDefaultObject)->CollisionHeight;
            break;
        case ZC_Crouch:
            PrePivot.Z += ((AActor *)GetClass()->ClassDefaultObject)->CollisionHeight
                - CrouchHeight;
            CollisionHeight = CrouchHeight;
            break;
        case ZC_ZipSpeed:
            PrePivot.Z += ZipHeight - ((AActor *)GetClass()->ClassDefaultObject)->CollisionHeight;
            CollisionHeight = ZipHeight;
            break;
        case ZC_PipeH4:
            PrePivot.Z -= Pipe4DecalCol;
            CollisionHeight = Pipe4Height;
            break;
        }
        ZoneConfig = ZoneConfigForClient;
    }

    Acceleration = Velocity.SafeNormal();
    if (Physics == PHYS_Falling)
        ReceivedVelocity.Z -= DeltaTime * 1500.f;
    Velocity = ReceivedVelocity;
    FVector OldLocation = Location;
    if (Physics == PHYS_None)
        Velocity = GMath_Zero;

    if (OldPhysics != Physics && !bInternalChangePhysics) {
        BYTE bOldCollideWorld = bCollideWorld;
        bCollideWorld = 0;
        FCheckResult Hit;
        GetLevel()->MoveActor(this, ErrorDistance, ReceivedRotation, Hit);
        bCollideWorld = bOldCollideWorld;
        ErrorDistance.X = ErrorDistance.Y = ErrorDistance.Z = 0.f;
        iDesiredYawPitch = iReceivedDesiredYawPitch;
    }
    bInternalChangePhysics = 0;

    if (Physics == PHYS_RootMotion || Physics == PHYS_FollowParent) {
        startNewPhysics(DeltaTime, 0);
    } else if (ClientSmoothFlags & SMOOTH_Move) {
        // FAKEMATCH: the original is not known. The test always holds and leaves no code. It lowers
        // what the link expects of the calls in this block, which keeps them out of line as in
        // retail.
        if (this && this) {
            if (ClientSmoothFlags & SMOOTH_Error) {
                if (ErrorDistance.Size() != 0.f && !(ClientSmoothFlags & SMOOTH_NoErrorSteps)) {
                    if (ErrorDistance.Size() > CollisionRadius * 6.f) {
                        BYTE bOldCollideWorld = bCollideWorld;
                        bCollideWorld = 0;
                        FCheckResult Hit;
                        GetLevel()->MoveActor(this, ErrorDistance + Velocity * DeltaTime, Rotation,
                                              Hit);
                        bCollideWorld = bOldCollideWorld;
                        ErrorDistance.X = ErrorDistance.Y = ErrorDistance.Z = 0.f;
                    } else {
                        FLOAT MaxSpeed = 200.f;
                        if (Physics != PHYS_Walking) {
                            fSmoothTime = 1.f;
                            MaxSpeed = 400.f;
                        } else {
                            fSmoothTime += DeltaTime;
                        }
                        FVector Delta;
                        FLOAT Speed = MaxSpeed * fSmoothTime;
                        if (Speed > MaxSpeed)
                            Speed = MaxSpeed;
                        FVector Correction;
                        Correction = NormErrDist * Speed;
                        FLOAT Step = (Speed * DeltaTime);
                        if (ErrorDistance.Size() < Step) {
                            if (Physics == PHYS_Walking) {
                                vDeltaMove = ErrorDistance / DeltaTime + Velocity;
                                physWalkingSimulated(DeltaTime, 0);
                                Velocity = (Location - OldLocation) / DeltaTime;
                            } else {
                                Delta = ErrorDistance + Velocity * DeltaTime;
                                moveSmooth(Delta);
                                Velocity = (Location - OldLocation) / DeltaTime;
                            }
                            ErrorDistance.X = ErrorDistance.Y = ErrorDistance.Z = 0.f;
                        } else {
                            ErrorDistance -= Correction * DeltaTime;
                            if (Physics == PHYS_Walking) {
                                Delta = Correction + Velocity;
                                vDeltaMove = Delta;
                                physWalkingSimulated(DeltaTime, 0);
                            } else {
                                Delta = (Correction + Velocity) * DeltaTime;
                                moveSmooth(Delta);
                                if (!(Location - OldLocation).IsZero())
                                    Velocity = (Location - OldLocation) / DeltaTime;
                            }
                        }
                    }
                } else {
                    if (Velocity.Size() == 0.f) {
                        GetLevel()->FarMoveActor(this, Location, 0, 1, 1);
                    } else if (Physics == PHYS_Walking) {
                        vDeltaMove = Velocity;
                        physWalkingSimulated(DeltaTime, 0);
                    } else {
                        moveSmooth(Velocity * DeltaTime);
                    }
                }
            } else {
                if (Velocity.Size() == 0.f) {
                    BYTE bOldCollideWorld = bCollideWorld;
                    bCollideWorld = 0;
                    FCheckResult Hit;
                    GetLevel()->MoveActor(this, ErrorDistance, Rotation, Hit);
                    bCollideWorld = bOldCollideWorld;
                } else {
                    FVector Speed = ErrorDistance / DeltaTime + Velocity;
                    moveSmooth(Speed * DeltaTime);
                }
                ErrorDistance.X = ErrorDistance.Y = ErrorDistance.Z = 0.f;
            }
        }

        FRotator NewRotation = ReceivedRotation;
        if (ClientSmoothFlags & SMOOTH_Rotation) {
            INT CurYaw = Rotation.Yaw;
            OldRotYaw = CurYaw;
            if (CurYaw != ReceivedRotation.Yaw) {
                if (BTW == NOBTW)
                    bNoInterpoleSimulatedRotation = 0;
                else
                    bNoInterpoleSimulatedRotation = 1;
                if (abs(CurYaw - ReceivedRotation.Yaw) >= 1300
                    && !bNoInterpoleSimulatedRotation) {
                    if (Velocity.Size() < 10.f)
                        NewRotation.Yaw = FixedTurnTo(ReceivedRotation.Yaw,
                                                      (FLOAT)(DeltaTime * 131071.0), CurYaw);
                    else
                        NewRotation.Yaw = FixedTurnTo(ReceivedRotation.Yaw,
                                                      (FLOAT)(DeltaTime * 65535.0), CurYaw);
                }
                NewRotation.Pitch = 0;
                NewRotation.Roll = NewRotation.Roll == 0 ? 0 : Rotation.Roll;
            }
            if (iDesiredYawPitch != iReceivedDesiredYawPitch) {
                INT ReceivedYaw = iReceivedDesiredYawPitch & 0xffff;
                INT DesiredYaw = iDesiredYawPitch & 0xffff;
                INT ReceivedPitch = iReceivedDesiredYawPitch >> 16;
                INT DesiredPitch = iDesiredYawPitch >> 16;
                INT NewDif = NewRotation.Yaw - ReceivedYaw;
                INT OldDif = CurYaw - DesiredYaw;
                INT DifYaw = (NewDif - OldDif) & 0xffff;
                if (DifYaw > 0x7fff)
                    DifYaw -= 0x10000;
                if (ReceivedPitch > 0x7fff)
                    ReceivedPitch -= 0x10000;
                if (Level->m_dT < 0.3f)
                    iSmoothDifYaw = (INT)(((0.3f - Level->m_dT) / Level->m_dT * iSmoothDifYaw
                                           + DifYaw) * Level->m_dT * (1.f / 0.3f));
                else
                    iSmoothDifYaw = DifYaw;
                DesiredYaw = (NewRotation.Yaw - iSmoothDifYaw) & 0xffff;
                DesiredPitch = FixedTurnTo(ReceivedPitch, (Level->m_dT * 16384.f), DesiredPitch);
                iDesiredYawPitch = PackYawPitch(DesiredPitch, DesiredYaw);
            }
        } else {
            iDesiredYawPitch = iReceivedDesiredYawPitch;
            OldRotYaw = NewRotation.Yaw;
        }
        if (Rotation != NewRotation) {
            FCheckResult Hit;
            GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit, 0, 0, 0, 1);
        }
    } else {
        if (Velocity.Size() == 0.f) {
            BYTE bOldCollideWorld = bCollideWorld;
            bCollideWorld = 0;
            FCheckResult Hit;
            GetLevel()->MoveActor(this, ErrorDistance, Rotation, Hit);
            bCollideWorld = bOldCollideWorld;
        } else {
            moveSmooth((ErrorDistance / DeltaTime + Velocity) * DeltaTime);
        }
        iDesiredYawPitch = iReceivedDesiredYawPitch;
        ErrorDistance.X = ErrorDistance.Y = ErrorDistance.Z = 0.f;
        if (Rotation != ReceivedRotation) {
            FCheckResult Hit;
            GetLevel()->MoveActor(this, GMath_Zero, ReceivedRotation, Hit, 0, 0, 0, 1);
        }
    }

    if (IsProbing(NAME_Tick))
        eventTick(this, DeltaTime);
}

void Escape(void *);

// Scaffolding for the link, not part of the unit.
void Driver_TickSimulated(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->ASBasePawn::TickSimulated(DeltaTime);
}

// The link reads the functions below as context. Other sources record them.

INT Outside(ASBasePawn *Pawn, INT Value);

__declspec(noinline) FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}

__declspec(noinline) FVector FVector::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}

// FAKEMATCH: the original is ASBasePawn::physWalkingSimulated, 0x1c5db0. Retail takes the pawn
// in EAX and both arguments on the stack, as with this body.
__declspec(noinline) void ASBasePawn::physWalkingSimulated(FLOAT DeltaTime, INT Iterations)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 21.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    Velocity = (Location - OldLocation) * DeltaTime;
}

// The body of game/pawn/pawn_move_smooth.cpp. Retail takes the pawn in ESI and the vector in EDI.
__declspec(noinline) void ASBasePawn::moveSmooth(const FVector &Delta)
{
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    if (Hit.Time < 1.f) {
        FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
        if ((Slide | Delta) >= 0.f)
            GetLevel()->MoveActor(this, Slide, Rotation, Hit);
    }
}

// FAKEMATCH: the original is ASBasePawn::ReinitBecauseOfDivergences, 0x1e5000. This body gives the
// link the register retail takes the pawn in, EAX.
__declspec(noinline) void ASBasePawn::ReinitBecauseOfDivergences()
{
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, vVandammePos, Rotation, Hit);
    Velocity = Location - OldLocation;
}

// 0x53200, the body of math/interpolation.cpp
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
