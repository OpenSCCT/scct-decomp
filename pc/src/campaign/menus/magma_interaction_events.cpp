// magma_interaction_events.cpp -- how USCMagmaInteraction passes the engine's events on to the menus
#include "magma_interaction_events.h"
#include "menu_key_event.h"
#include "../canvas/ucanvas.h"
#include "../engine/engine_clock.h"
#include "../magma/interface/magma_manager.h"
#include "../core/archive.h"
#include "../core/target_platform.h"
#include "../script/script_params.h"

enum {
    KEY_LeftMouse  = 0x01,
    KEY_RightMouse = 0x02,
    KEY_MouseX     = 0xe4,
    KEY_MouseY     = 0xe5
};

// Make the two materials that the menus draw with, and draw what is left of their last one. Invented names.
void PrepareMenuMaterials();                        // 0x1dafa0
void FlushMenuMaterial(UViewport *Viewport);        // 0x1daac0

// FMenuKeyEvent::FMenuKeyEvent: a character that a player has typed. It is the one of menu_key_event.cpp: this file of the
// original saw the body as well.
inline FMenuKeyEvent::FMenuKeyEvent(_WORD InCharacter, UViewport *Viewport, INT Unused)
{
    character = InCharacter;
    key = 0;
    bTranslatesKeys = &Viewport->Actor->translateMagmaKeys;
    Command = &Viewport->Input->Bindings[0];
}

// CMenuManager::GetCursorPosition
magma::Point CMenuManagerProgress::GetCursorPosition()
{
    return GetPageStack()->mousePosition;
}

// USCMagmaInteraction::Serialize: the menus refer to objects as well, but no file holds them
void CMagmaInteractionEvents::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        CMenuManagerProgress *Menus = GetMenus();
        if (Menus)
            ((CMenuManagerSlots *)Menus)->Serialize(Ar);
    }
}

// USCMagmaInteraction::Tick: the pages move on, then the manager
void CMagmaInteractionEvents::Tick(FLOAT DeltaTime)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus) {
        Menus->GetPageStack()->Tick((INT)(DeltaTime * 1000.0f));
        ((CMenuManagerSlots *)Menus)->Tick(DeltaTime);
    }
}

// USCMagmaInteraction::PostRender: draws the open pages
void CMagmaInteractionEvents::PostRender(UCanvas *Canvas)
{
    PrepareMenuMaterials();
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus && Menus->GetPageStack())
        Menus->GetPageStack()->Draw();
    FlushMenuMaterial(Canvas->Viewport);
}

// USCMagmaInteraction::ProcessKeyEvent: one function for each thing a key can do
UBOOL CMagmaInteractionEvents::ProcessKeyEvent(INT Key, INT Action, FLOAT Delta)
{
    switch (Action) {
    case 1:
        return KeyPressed(Key, Delta);
    case 2:
        return KeyHeld(Key, Delta);
    case 3:
        return KeyReleased(Key, Delta);
    case 4:
        return AxisMoved(Key, Delta);
    default:
        return 0;
    }
}

// USCMagmaInteraction::KeyHeld: no page hears about it
UBOOL CMagmaInteractionEvents::KeyHeld(INT Key, FLOAT Delta)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus) {
        magma::PageStack *Pages = Menus->GetPageStack();
        if (Pages && Pages->GetTopPage(false))
            return Menus->bKeyHandled;
    }
    return 0;
}

// USCMagmaInteraction::EndProgress
void CMagmaInteractionEvents::EndProgress(bool bStopped, INT Result, INT Option)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus && Menus->GetPageStack())
        Menus->EndProgress(bStopped, Result, Option);
}

// USCMagmaInteraction::BeginProgress
bool CMagmaInteractionEvents::BeginProgress(INT Kind, const FString &Title, const FString &Text)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus && Menus->GetPageStack())
        return Menus->BeginProgress(Kind, Title, Text);
    return false;
}

// USCMagmaInteraction::SetProgress
void CMagmaInteractionEvents::SetProgress(FLOAT Percent)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus && Menus->GetPageStack())
        Menus->SetProgress(Percent);
}

// USCMagmaInteraction::BeginWait
bool CMagmaInteractionEvents::BeginWait(const FString &Title, const FString &Text)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus && Menus->GetPageStack())
        return Menus->BeginWait(Title, Text);
    return false;
}

// USCMagmaInteraction::AcceptProgress
void CMagmaInteractionEvents::AcceptProgress(INT Option)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus && Menus->GetPageStack())
        Menus->AcceptProgress(Option);
}

// USCMagmaInteraction::CancelProgress
void CMagmaInteractionEvents::CancelProgress(INT Option)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus && Menus->GetPageStack())
        Menus->CancelProgress(Option);
}

// USCMagmaInteraction::GetViewportWidth: 640 without a player
FLOAT CMagmaInteractionEvents::GetViewportWidth()
{
    APlayerController *Player = GetPlayerViewport() ? GetPlayerViewport()->Actor : 0;
    if (Player)
        return Player->fViewportResX;
    return 640.0f;
}

// USCMagmaInteraction::execKeyType: event function KeyType(out EInputKey Key)
void CMagmaInteractionEvents::execKeyType(FFrame &Stack, void *const Result)
{
    P_GET_INT(Key);
    P_FINISH;
    GetMagmaManager()->SetViewport(GetPlayerViewport());
    *(UBOOL *)Result = ProcessKeyType(Key);
}

// USCMagmaInteraction::execKeyEvent: event function KeyEvent(out EInputKey Key, out EInputAction Action, float Delta)
void CMagmaInteractionEvents::execKeyEvent(FFrame &Stack, void *const Result)
{
    P_GET_BYTE_REF(Key);
    P_GET_BYTE_REF(Action);
    P_GET_FLOAT(Delta);
    P_FINISH;
    GetMagmaManager()->SetViewport(GetPlayerViewport());
    *(UBOOL *)Result = ProcessKeyEvent(*Key, *Action, Delta);
}

// USCMagmaInteraction::execTick: event function Tick(float DeltaTime)
void CMagmaInteractionEvents::execTick(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;
    GetMagmaManager()->SetViewport(GetPlayerViewport());
    Tick(DeltaTime);
}

// USCMagmaInteraction::execPostRender: event function PostRender(Canvas Canvas)
void CMagmaInteractionEvents::execPostRender(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;
    GetMagmaManager()->SetViewport(GetPlayerViewport());
    Canvas->ClipX = Canvas->SizeX;
    Canvas->ClipY = Canvas->SizeY;
    Canvas->Style = 1;
    PostRender(Canvas);
}

// USCMagmaInteraction::ProcessKeyType: a character for the open page
UBOOL CMagmaInteractionEvents::ProcessKeyType(INT Key)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (!Menus)
        return 0;
    magma::PageStack *Pages = Menus->GetPageStack();
    if (Pages && Pages->GetTopPage(false) && GetPlayerViewport()) {
        FMenuKeyEvent Event((_WORD)Key, GetPlayerViewport(), 0);
        Pages->KeyDown(Event);
        return 1;
    }
    return 0;
}

// USCMagmaInteraction::KeyPressed: a key or a mouse button for the open page. Two clicks within 0.3 seconds are a
// double click.
UBOOL CMagmaInteractionEvents::KeyPressed(INT Key, FLOAT Delta)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (!Menus)
        return 0;
    magma::PageStack *Pages = Menus->GetPageStack();
    if (Pages && Pages->GetTopPage(false) && GetPlayerViewport()) {
        FMenuKeyEvent Event(Key, GetPlayerViewport());
        if (Key != KEY_LeftMouse && Key != KEY_RightMouse) {
            if (Event.key != -1 || Event.IsNotCommand(L""))
                Pages->KeyDown(Event);
        } else {
            INT Button = (Key != KEY_LeftMouse) + 1;
            magma::Point Position = Pages->mousePosition;
            DOUBLE Now = EngineSeconds();
            DOUBLE Elapsed = Now - Menus->LastClickTime();
            if (Elapsed < 0.3 && Elapsed >= 0.0) {
                Pages->MouseDblClick(magma::MouseEvent(Button, Position));
            } else {
                Pages->MouseDown(magma::MouseEvent(Button, Position));
                Menus->LastClickTime() = Now;
            }
        }
        return Menus->bKeyHandled;
    }
    return 0;
}

// USCMagmaInteraction::KeyReleased: a key or a mouse button for the open page
UBOOL CMagmaInteractionEvents::KeyReleased(INT Key, FLOAT Delta)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (!Menus)
        return 0;
    magma::PageStack *Pages = Menus->GetPageStack();
    if (Pages && Pages->GetTopPage(false) && GetPlayerViewport()) {
        FMenuKeyEvent Event(Key, GetPlayerViewport());
        if (Key != KEY_LeftMouse && Key != KEY_RightMouse) {
            if (Event.key != -1 || Event.IsNotCommand(L""))
                Pages->KeyUp(Event);
        } else {
            Pages->MouseUp(magma::MouseEvent((Key != KEY_LeftMouse) + 1, Menus->GetCursorPosition()));
        }
        return Menus->bKeyHandled;
    }
    return 0;
}

// USCMagmaInteraction::ShowEngineError: a message box with one button
void CMagmaInteractionEvents::ShowEngineError(const FString &Text)
{
    CMenuManagerProgress *Menus = GetMenus();
    if (Menus && Menus->GetPageStack())
        Menus->ShowMessage(0, L"Engine Error", Text, 2, 0, 0, L"", L"", 0, 0, 0);
}
