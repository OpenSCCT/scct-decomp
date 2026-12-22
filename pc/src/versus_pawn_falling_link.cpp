// versus_pawn_falling_link.cpp -- the functions ASBasePawn::physFalling calls, linked in as context
//
// Never a unit of its own. The functions have their units elsewhere; the copies here are written on
// this header's classes, so that the link gives the caller the registers retail uses.
#include "versus_pawn_falling_layout.h"

// 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return *GMath_Zero;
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
            Delta = *GMath_Zero;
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);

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
