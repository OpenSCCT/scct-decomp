// player_controller_tick.cpp -- what the controller of a player does in each tick
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../level/level.h"
#include "../level/level_tick.h"
#include "level_infos.h"
#include "pawns.h"
#include "player_controller_views.h"

extern INT GFramesToSkip;               // 0x111c8b58

// UERumble::eventUpdate: asks the script how strong the two motors run now
void UERumble::eventUpdate(FLOAT DeltaTime, FLOAT &Heavy, FLOAT &Light)
{
    struct {
        FLOAT DeltaTime;
        FLOAT Heavy;
        FLOAT Light;
    } Parms;
    Parms.DeltaTime = DeltaTime;
    Parms.Heavy = Heavy;
    Parms.Light = Light;
    ProcessEvent(FindFunctionChecked(ENGINE_Update), &Parms);
    Heavy = Parms.Heavy;
    Light = Parms.Light;
}

// APlayerController::UpdateRumble: sets the motors of the controller. They stand still while the game is paused and for
// a dead player. The name is invented.
void APlayerControllerView::UpdateRumble(FLOAT DeltaTime)
{
    FLOAT Heavy = 0.0f;
    FLOAT Light = 0.0f;
    if (Rumble && ControllerSlots()->CanRumble())
        Rumble->eventUpdate(DeltaTime, Heavy, Light);
    if (!bRemote) {
        if ((Level && Level->Pauser && !m_bForceRumble) || GFramesToSkip != -1) {
            Player->VirtualSlot25(0, 0);
        } else if (Pawn) {
            if (Pawn->Health > 0) {
                Player->VirtualSlot25(*(INT *)&Heavy, *(INT *)&Light);
            } else if (Rumble && ControllerSlots()->CanRumble()) {
                Rumble->heavyBuildup = -1.0f;
                Rumble->lightBuildup = -1.0f;
                Player->VirtualSlot25(*(INT *)&Heavy, *(INT *)&Light);
            } else {
                Player->VirtualSlot25(0, 0);
            }
        } else {
            Player->VirtualSlot25(*(INT *)&Heavy, *(INT *)&Light);
        }
    }
}

// APlayerController::Tick: reads the input of the player. The input between two ticks counts for both.
UBOOL APlayerController::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    bTicked = XLevel->Ticked;
    if (!ViewTarget) {
        if (Pawn)
            ViewTarget = Pawn;
        else
            ViewTarget = this;
    }
    if (IsA(ACamera::StaticClass()) && !(ShowFlags & 0x800))
        return 1;

    if (Player) {
        if (!PlayerInput)
            eventInitInputSystem();
        if (PlayerInput) {
            FLOAT OldMouseX = aMouseX;
            FLOAT OldMouseY = aMouseY;
            Player->ReadInput(-1.0f);
            aMouseX = OldMouseX;
            aMouseY = OldMouseY;
            Player->ReadInput(DeltaTime);
            eventPlayerTick(DeltaTime);
            aMouseX = 0.0f;
            aMouseY = 0.0f;
            ((APlayerControllerSlots *)this)->UpdateRumble(DeltaTime);
        }
    }
    ProcessState(DeltaTime);
    VirtualSlot110(DeltaTime);
    if (!bDeleteMe) {
        if (Physics != PHYS_None)
            performPhysics(DeltaTime);
        if (TickType == TICK_2) {
            if (SightCounter < 0.0f)
                SightCounter += 0.2f;
            SightCounter -= DeltaTime;
            if (Pawn && !Pawn->bHidden)
                ((AControllerView *)this)->ShowSelf();
        }
    }
    return 1;
}
