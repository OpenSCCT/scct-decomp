// versus_pawn_walking_step_link.cpp -- the functions ASBasePawn::physWalking calls, link context
//
// Never a unit of its own. The functions have their units elsewhere; the copies here are written on
// this header's classes, so that the link gives the caller the registers retail uses.
#include "versus_pawn_walking_step_layout.h"

enum { NAME_PROBEMIN = 300, NAME_PROBEMAX = 364 };      // names invented

// 0x407a0
inline UBOOL FVector::IsZero() const
{
    return X == 0.f && Y == 0.f && Z == 0.f;
}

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
    if (ProbeName.Index < NAME_PROBEMIN || ProbeName.Index >= NAME_PROBEMAX)
        return 1;
    if (!StateFrame)
        return 1;
    return (StateFrame->ProbeMask
            & ((unsigned __int64)1 << (ProbeName.Index - NAME_PROBEMIN))) != 0;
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
        || (Object->StateFrame->ProbeMask & ((unsigned __int64)1 << (Name - NAME_PROBEMIN))) != 0;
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
