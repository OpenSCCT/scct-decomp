// versus_controller_tick.cpp -- the per-frame work of controllers and player controllers
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_actor_tick_layout.h"

FLOAT appFrand();

// AController::Tick, 0x12ff30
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

// Scaffolding for the link, not part of the unit.
void Driver_12ff30(AController *Controller, FLOAT DeltaTime, ELevelTick TickType)
{
    Controller->AController::Tick(DeltaTime, TickType);
}
