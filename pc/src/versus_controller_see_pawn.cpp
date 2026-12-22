// versus_controller_see_pawn.cpp -- what a controller can see
#define CONTROLLER_MEMBERS                                                                  \
    UBOOL SeePawn(APawn *Other, UBOOL bMaySkipChecks);                                      \
    UBOOL LineOfSightTo(AActor *Other, INT bUseLOSFlag);                                    \
    void CheckEnemyVisible();                                                               \
    void ShowSelf();                                                                        \
    UBOOL IsProbing(FName ProbeName);                                                       \
    void eventSeePlayer(APawn *Seen);                                                       \
    void eventSeeMonster(APawn *Seen);                                                      \
    void eventEnemyNotVisible();
#include "versus_controller_layout.h"

inline FLOAT appSqrt(FLOAT Value) { return ((FLOAT)sqrt(Value)); }
FLOAT appFrand();
FLOAT Abs_4f020(FLOAT A);       // the ordinary copy of Abs

// AController::SeePawn: whether this controller's pawn notices Other. bMaySkipChecks lets chance
// skip it now and then, the more often the farther away Other is.
UBOOL AController::SeePawn(APawn *Other, UBOOL bMaySkipChecks)
{
    if (!Other || !Pawn)
        return 0;
    if (Other != Enemy) {
        bLOSflag = !bLOSflag;
        FLOAT MaxDist = Pawn->SightRadius * Min(1.f, Other->Visibility * 0.0078125f);
        if ((Other->Location - Pawn->Location).SizeSquared() > MaxDist * MaxDist)
            return 0;
        FLOAT Dist = appSqrt((Other->Location - Pawn->Location).SizeSquared());
        if (bMaySkipChecks && appFrand() * Dist > 0.1f * MaxDist)
            return 0;

        FVector SightDir = (Other->Location - Pawn->Location).SafeNormal();
        FVector LookDir = Rotation.Vector();
        Stimulus = SightDir | LookDir;
        if (Stimulus < Pawn->PeripheralVision)
            return 0;
        if (bMaySkipChecks && appFrand() * Dist > 0.1f * MaxDist) {
            SightDir.Z *= 2.f;
            SightDir.Normalize();
            if ((SightDir | LookDir) < Pawn->PeripheralVision)
                return 0;
            FLOAT Height = Abs_4f020(Other->Location.Z - Pawn->Location.Z);
            if (appFrand() * Dist < Height)
                return 0;
        }
        Stimulus = 1.f;
        return LineOfSightTo(Other, bMaySkipChecks);
    }
    return LineOfSightTo(Other, 0);
}

// AController::CheckEnemyVisible. Its caller is in another file; noinline keeps it out of the
// driver below.
__declspec(noinline) void AController::CheckEnemyVisible()
{
    if (Enemy && !LineOfSightTo(Enemy, 0))
        eventEnemyNotVisible();
}

// AController::ShowSelf: tells the controllers that can see this one's pawn about it.
void AController::ShowSelf()
{
    if (!Pawn)
        return;
    for (AController *C = Level->ControllerList; C; C = C->nextController)
        if (C != this && (bIsPlayer || C->bIsPlayer) && C->SightCounter < 0.f
                && (bIsPlayer ? C->IsProbing(NAME_SeePlayer) : C->IsProbing(NAME_SeeMonster))
                && C->SeePawn(Pawn, 1)) {
            if (bIsPlayer)
                C->eventSeePlayer(Pawn);
            else
                C->eventSeeMonster(Pawn);
        }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Vector()
{
    FVector (FRotator::*Function)() = &FRotator::Vector;
    Escape(&Function);
}
void Driver_CheckEnemy(AController *A)
{
    for (; A; A = A->nextController) {
        if (A->SightCounter < 0.f) {
            if (A->IsProbing(NAME_EnemyNotVisible)) {
                A->CheckEnemyVisible();
                if (A->bIsPlayer)
                    A->nextController->CheckEnemyVisible();
            }
        }
    }
}
void Driver_SeePawn(AController *A, APawn *B, UBOOL *Out)
{
    Out[0] = A->SeePawn(B, Out[1]);
    Out[1] = A->SeePawn(B, Out[2]);
    A->ShowSelf();
    ((AController *)Out)->ShowSelf();
}
