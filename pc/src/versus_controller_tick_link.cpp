// versus_controller_tick_link.cpp -- the controller functions the controller tick calls
//
// Linked beside versus_controller_tick.cpp and versus_player_controller_tick.cpp, whose code
// depends on where these functions take their arguments. A body that is not retail's is marked.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_actor_tick_layout.h"

FLOAT appFrand();
FLOAT Abs_4f020(FLOAT A);       // the ordinary copy of Abs, 0x4f020

// FAKEMATCH: the original is AController::ShowSelf, 0xf1e10; this body is close to it, not equal.
// It tells the controllers that can see this one's pawn about it.
void AController::ShowSelf()
{
    if (!Pawn)
        return;
    for (AController *C = Level->ControllerList; C; C = C->nextController)
        if (C != this && (bIsPlayer || C->bIsPlayer) && C->SightCounter < 0.f
                && C->IsProbing(bIsPlayer ? NAME_SeePlayer : NAME_SeeMonster)
                && C->SeePawn(Pawn, 1)) {
            if (bIsPlayer)
                C->eventSeePlayer(Pawn);
            else
                C->eventSeeMonster(Pawn);
        }
}

// FAKEMATCH: the original is AController::SeePawn, 0xf1170; this body is close to it, not equal.
// Whether this controller's pawn notices Other. bMaySkipChecks lets chance skip it now and then,
// the more often the farther away Other is.
UBOOL AController::SeePawn(APawn *Other, UBOOL bMaySkipChecks)
{
    if (!Other || !Pawn)
        return 0;
    if (Other == Enemy)
        return LineOfSightTo(Other, 0);

    bLOSflag = !bLOSflag;
    FLOAT MaxDist = Pawn->SightRadius * Min(1.f, Other->Visibility * 0.0078125f);
    if (MaxDist * MaxDist < (Other->Location - Pawn->Location).SizeSquared())
        return 0;
    FLOAT Dist = (Other->Location - Pawn->Location).Size();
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
        if (appFrand() * Dist > Abs_4f020(Other->Location.Z - Pawn->Location.Z))
            return 0;
    }
    Stimulus = 1.f;
    return LineOfSightTo(Other, bMaySkipChecks);
}

// AController::CheckEnemyVisible, 0xf1de0
void AController::CheckEnemyVisible()
{
    if (Enemy && !LineOfSightTo(Enemy, 0))
        eventEnemyNotVisible();
}

struct AController_eventSeen_Parms {
    APawn *Seen;
};

// AController::eventSeePlayer, 0xf20c0
void AController::eventSeePlayer(APawn *Seen)
{
    if (IsProbing(NAME_SeePlayer)) {
        AController_eventSeen_Parms Parms;
        Parms.Seen = Seen;
        ProcessEvent(FindFunctionChecked(NAME_SeePlayer, 0), &Parms, 0);
    }
}

// AController::eventSeeMonster, 0xf2070
void AController::eventSeeMonster(APawn *Seen)
{
    if (IsProbing(NAME_SeeMonster)) {
        AController_eventSeen_Parms Parms;
        Parms.Seen = Seen;
        ProcessEvent(FindFunctionChecked(NAME_SeeMonster, 0), &Parms, 0);
    }
}

// AController::eventEnemyNotVisible, 0xf2110
__declspec(noinline) void AController::eventEnemyNotVisible()
{
    if (IsProbing(NAME_EnemyNotVisible))
        ProcessEvent(FindFunctionChecked(NAME_EnemyNotVisible, 0), 0, 0);
}

// AController::eventMonitoredPawnAlert, 0x1312e0
void AController::eventMonitoredPawnAlert()
{
    ProcessEvent(FindFunctionChecked(NAME_MonitoredPawnAlert, 0), 0, 0);
}

// AActor::UpdateTimers, 0x130400
__declspec(noinline) void AActor::UpdateTimers(FLOAT DeltaTime)
{
    if (TimerRate > 0.f) {
        TimerCounter += DeltaTime;
        if (TimerCounter >= TimerRate) {
            INT Count = (INT)(TimerCounter / TimerRate);
            TimerCounter -= Count * TimerRate;
            if (Count && !bTimerLoop)
                TimerRate = 0.f;
            eventTimer();
        }
    }
}

// AActor::eventTimer, 0x131260
__declspec(noinline) void AActor::eventTimer()
{
    if (IsProbing(NAME_Timer))
        ProcessEvent(FindFunctionChecked(NAME_Timer, 0), 0, 0);
}

struct APlayerController_eventPlayerTick_Parms {
    FLOAT DeltaTime;
};

// APlayerController::eventPlayerTick, 0x1312a0
__declspec(noinline) void APlayerController::eventPlayerTick(FLOAT DeltaTime)
{
    if (IsProbing(NAME_PlayerTick)) {
        APlayerController_eventPlayerTick_Parms Parms;
        Parms.DeltaTime = DeltaTime;
        ProcessEvent(FindFunctionChecked(NAME_PlayerTick, 0), &Parms, 0);
    }
}

// APlayerController::eventInitInputSystem, which retail only has inside APlayerController::Tick
void APlayerController::eventInitInputSystem()
{
    ProcessEvent(FindFunctionChecked(NAME_InitInputSystem, 0), 0, 0);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ControllerTickLink(AController *A, AController *B, APawn *Seen)
{
    A->ShowSelf();
    A->CheckEnemyVisible();
    A->eventSeePlayer(Seen);
    B->eventSeePlayer(Seen);
    A->eventSeeMonster(Seen);
    B->eventSeeMonster(Seen);
    B->eventEnemyNotVisible();
    A->UpdateTimers(A->Stimulus);
    B->UpdateTimers(A->Stimulus);
    A->eventTimer();
}
