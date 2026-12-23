// controller_tick.cpp -- the per-frame work of controllers and player controllers
#include "actor_tick_layout.h"

// AController::eventMayFall
void AController::eventMayFall()
{
    if (IsProbing(NAME_MayFall))
        ProcessEvent(FindFunctionChecked(NAME_MayFall, 0), 0, 0);
}

// AActor::TickSimulated: without a rule of its own, a client ticks like the server.
void AActor::TickSimulated(FLOAT DeltaTime)
{
    TickAuthoritative(DeltaTime);
}

FLOAT appFrand();

// AController::Tick
UBOOL AController::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    // Nothing to do for a controller at rest, or for one whose pawn is at rest and was not drawn
    // for five seconds in a game without a network.
    if (bStasis || TickType == LEVELTICK_ViewportsOnly
            || (Pawn && Pawn->bStasis
                && (Pawn->Physics == PHYS_None || Pawn->Physics == PHYS_Rotating)
                && GetLevel()->TimeSeconds - Pawn->LastRenderTime > 5.0
                && Level->NetMode == NM_Standalone)) {
        bTicked = GetLevel()->Ticked;
        return 1;
    }
    bTicked = GetLevel()->Ticked;

    if (Role >= ROLE_SimulatedProxy)
        TickAuthoritative(DeltaTime);

    if (Role == ROLE_Authority && TickType == LEVELTICK_All) {
        if (SightCounter < 0.f) {
            if (IsProbing(NAME_EnemyNotVisible)) {
                CheckEnemyVisible();
                SightCounter = 0.05f + 0.1f * appFrand();
            } else {
                SightCounter += 0.15f + 0.1f * appFrand();
            }
        }
        SightCounter -= DeltaTime;
        if (Pawn && !Pawn->bHidden && !Pawn->bAmbientCreature)
            ShowSelf();
    }

    if (Pawn)
        Rotation = Pawn->Rotation;

    if (MonitoredPawn) {
        if (!Pawn || MonitoredPawn->bDeleteMe || !MonitoredPawn->Controller) {
            eventMonitoredPawnAlert();
        } else if ((MonitoredPawn->Location - Pawn->Location).SizeSquared() > MonitorMaxDistSq
                   || (MonitoredPawn->Location - MonitorStartLoc).SizeSquared()
                       > 0.25f * MonitorMaxDistSq
                   || (MonitoredPawn->Velocity.SizeSquared() > 0.6f * MonitoredPawn->GroundSpeed
                       && (MonitoredPawn->Velocity | (MonitorStartLoc - Pawn->Location)) > 0.f
                       && (MonitoredPawn->Location - Pawn->Location).SizeSquared()
                           > 0.25f * MonitorMaxDistSq)) {
            eventMonitoredPawnAlert();
        }
    }
    return 1;
}

// APlayerController::Tick
UBOOL APlayerController::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    bTicked = GetLevel()->Ticked;
    TimeSinceLastFogChange += DeltaTime;

    // The sign that shows a player typing goes away a fifth of a second after the last key.
    if (Role == ROLE_Authority && PlayerReplicationInfo
            && PlayerReplicationInfo->ChattingTime + 0.2 < Level->TimeSeconds)
        PlayerReplicationInfo->IsChatting = 0;

    GetViewTarget();
    if (RemoteRole == ROLE_AutonomousProxy && !IsLocalPlayerController()) {
        ProcessState(DeltaTime);
        UpdateTimers(DeltaTime);
    } else if (Role >= ROLE_SimulatedProxy) {
        if (Player) {
            if (!PlayerInput)
                eventInitInputSystem();
            if (PlayerInput) {
                Player->ReadInput(DeltaTime);
                eventPlayerTick(DeltaTime);
                Player->ReadInput(-1.f);
            }
        }
        ProcessState(DeltaTime);
        UpdateTimers(DeltaTime);
        if (bDeleteMe)
            return 1;
        if (Physics != PHYS_None && Role != ROLE_AutonomousProxy)
            performPhysics(DeltaTime);
    }

    if (Role == ROLE_Authority && TickType == LEVELTICK_All) {
        if (SightCounter < 0.f)
            SightCounter += 0.2f;
        SightCounter -= DeltaTime;
        if (Pawn && !Pawn->bHidden)
            ShowSelf();
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
#pragma inline_depth(0)
void Driver_MayFall(APawn *A, APawn *B)
{
    A->Controller->eventMayFall();
    B->Controller->eventMayFall();
}
#pragma inline_depth()

void Driver_AController_Tick(AController *Controller, FLOAT DeltaTime, ELevelTick TickType)
{
    Controller->AController::Tick(DeltaTime, TickType);
}

void Driver_APlayerController_Tick(APlayerController *Controller, FLOAT DeltaTime, ELevelTick TickType)
{
    Controller->APlayerController::Tick(DeltaTime, TickType);
}
