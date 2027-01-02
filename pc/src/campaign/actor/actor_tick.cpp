// actor_tick.cpp -- what actors and controllers do in each tick
//
// The names of the functions are those of Versus.
#include "../engine/event_names.h"
#include "../level/level.h"
#include "../level/level_tick.h"
#include "actor_ticks.h"
#include "level_infos.h"
#include "pawns.h"

// AActor::TickAuthoritative: the scripts of the actor, its timers, its life span and its movement
void AActorTicks::TickAuthoritative(FLOAT DeltaTime)
{
    eventTick(DeltaTime);
    ProcessState(DeltaTime);
    VirtualSlot110(DeltaTime);

    if (LifeSpan != 0.0f) {
        if (LifeSpan <= 0.0001f) {
            XLevel->DestroyActor(this, 0);
            return;
        }
        LifeSpan -= DeltaTime;
        if (LifeSpan == 0.0f)
            LifeSpan = -0.001f;
    }
    if (!bDeleteMe && Physics != PHYS_None)
        performPhysics(DeltaTime);
}

// AActor::Tick: an actor at rest that was not drawn for five seconds does nothing
UBOOL AActor::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    AActorSlots *Slots = (AActorSlots *)this;
    if (bStasis && (Physics == PHYS_None || Physics == PHYS_Rotating) && XLevel->TimeSeconds - LastRenderTime > 5.0) {
        bTicked = XLevel->Ticked;
        return 1;
    }
    bTicked = XLevel->Ticked;

    Slots->UpdateAnimation(DeltaTime);
    if (TickType == TICK_1 && !Slots->PlayerControlled())
        return 1;
    Slots->TickAuthoritative(DeltaTime);
    if (!bDeleteMe) {
        if (bAffectedByRain && (bIsPawn || bIsMover || bIsGamePlayObject)) {
            if ((BYTE)XLevel->VirtualSlot52((INT)this)) {
                if (!bIsInRain)
                    TouchRain(Level->Weather);
            } else if (bIsInRain) {
                UnTouchRain(Level->Weather);
            }
            TickWeather(DeltaTime, 0);
        }
        Slots->TickSpecial(DeltaTime);
    }
    return 1;
}

// AController::Tick: a controller at rest does nothing, nor one whose pawn is at rest and was not drawn for five seconds
UBOOL AController::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (bStasis || (Pawn && Pawn->bStasis && (Pawn->Physics == PHYS_None || Pawn->Physics == PHYS_Rotating)
                    && XLevel->TimeSeconds - Pawn->LastRenderTime > 5.0)) {
        bTicked = XLevel->Ticked;
        return 1;
    }
    bTicked = XLevel->Ticked;

    ((AActorSlots *)this)->TickAuthoritative(DeltaTime);
    if (TickType == TICK_2) {
        if (SightCounter < 0.0f) {
            if (IsProbing(NAME_EnemyNotVisible)) {
                ((AControllerView *)this)->CheckEnemyVisible();
                SightCounter += 0.1f;
            } else {
                SightCounter += 0.2f;
            }
        }
        SightCounter -= DeltaTime;
        if (Pawn && !Pawn->bHidden)
            ((AControllerView *)this)->ShowSelf();
    }
    if (Pawn)
        Rotation = Pawn->Rotation;
    return 1;
}
