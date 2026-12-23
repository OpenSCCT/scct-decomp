// versus_player_controller_tick.cpp -- the per-frame work of a player controller
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_actor_tick_layout.h"

// APlayerController::Tick, 0x130240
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
void Driver_130240(APlayerController *Controller, FLOAT DeltaTime, ELevelTick TickType)
{
    Controller->APlayerController::Tick(DeltaTime, TickType);
}
