// player_menu_events.cpp -- what AEPlayerController asks the menus and tells them
#include "../../engine/client.h"
#include "player_controller_view.h"

// AEPlayerController::ThrowMenuEvent (0x2bcdc0) -- virtual function 184: hands an event to the menus of the player. The
// name is that of the function of the menus that it calls.
bool AEPlayerControllerView::ThrowMenuEvent(INT eEvent, INT iParam1, INT iParam2)
{
    UViewport *Viewport = (UViewport *)Player;
    if (Viewport && Viewport->MenuInteraction) {
        ((UMenuInteractionView *)Viewport->MenuInteraction)->ThrowMenuEvent(this, eEvent, iParam1, iParam2);
        return true;
    }
    return false;
}

// AEPlayerController::IsPendingOperation (0x2bd150) -- whether the menus of the player are busy, named after the script
// native that does the same.
UBOOL AEPlayerControllerView::IsPendingOperation()
{
    UViewport *Viewport = (UViewport *)Player;
    if (Viewport && Viewport->MenuInteraction)
        return ((UMenuInteractionView *)Viewport->MenuInteraction)->IsPendingOperation(this);
    return 0;
}

// AEPlayerController::execIsPendingOperation (0x2c41f0) -- script native 1219.
void AEPlayerController::execIsPendingOperation(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = ((AEPlayerControllerView *)this)->IsPendingOperation();
}

// AEPlayerController::PauseGame (0x2c3170) -- calls the script event of this name for the game without its sounds.
UBOOL AEPlayerControllerView::PauseGame(UBOOL bPause)
{
    return eventPauseGame(bPause, 0);
}

// AEPlayerController::ShouldRenderPawn (0x2c1f40) -- virtual function 167, a guess with an invented name: whether the
// body of the player is drawn for an actor that looks. On a split screen only the player's own view leaves it out.
UBOOL AEPlayerControllerView::ShouldRenderPawn(AActor *Viewer)
{
    UEngine *Engine = Pawn->XLevel->Engine;
    if (Engine->bMultiplayer && !Engine->bOnline)
        return !bHideSam || Pawn->bRenderViewport != Viewer->bRenderViewport || bInCinematic;
    return !bHideSam || bInCinematic || bRemote;
}

// AEPlayerController::ResetAllRumble (0x2c3010) -- stops every vibration of the player's controller, named after the
// script native that calls it.
void AEPlayerControllerView::ResetAllRumble()
{
    if (Rumble)
        ((URumbleView *)Rumble)->eventReset();
    if (XLevel && XLevel->Engine && XLevel->Engine->Client)
        XLevel->Engine->VirtualSlot51(XLevel->Engine->Client);
}
