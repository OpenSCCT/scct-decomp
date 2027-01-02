// in_game_actions.cpp -- what the menus of a running game do for the player, the engine and the session
#include "in_game_menus.h"
#include "in_game_session.h"
#include "../game/objects/player_info.h"
#include "../input/input.h"

// CInGameMenusManager::QuitCoopGame -- leaves the game and tells the partner. The name is invented.
void CInGameMenusManager::QuitCoopGame()
{
    State = 3;
    FPlayerMessage Message;
    Message.Number = GetPlayerNumber();
    SendCoopMessage(COOP_Quit, &Message);
}

// CInGameMenusManager::ResetInput -- asks for the keys of the player and does nothing with them
void CInGameMenusManager::ResetInput(INT Option)
{
    GetInput();
}

// CInGameMenusManager::ShowSettings -- opens or closes the pages with the settings. The name is invented.
void CInGameMenusManager::ShowSettings(bool bShow)
{
    if (bShow)
        Options->LoadSettings();
    Options->Show(bShow);
}

// CInGameMenusManager::VirtualSlot20 -- keeps the settings and the profile
void CInGameMenusManager::VirtualSlot20()
{
    Options->SaveSettings();
    VirtualSlot16();
}

// CInGameMenusManager::ShowPause -- opens or closes the page that stops the game. The name is invented.
void CInGameMenusManager::ShowPause(INT bShow)
{
    if (Inventory && Inventory->IsShown())
        Inventory->Show(false);
    if (GetEngine()->IsOnlineGame()) {
        if (OnlinePausePage) {
            if (bShow)
                OnlinePausePage->Show(true);
            else
                OnlinePausePage->Leave();
        }
    } else if (PausePage) {
        if (PausePage->IsShown()) {
            if (bShow)
                PausePage->Leave();
            else
                PausePage->Show(false);
        } else if (!GetPlayer()->eventIsGamePaused())
            PausePage->Show(true);
    }
}

// CInGameMenusManager::OnEscape -- stops the game, lets it go on or leaves what is open. The name is invented.
void CInGameMenusManager::OnEscape(INT Option, INT Option2)
{
    UBOOL bCanPause = GetSlotsOfInteraction()->CanPause();
    if (!unk_a24 && bCanPause) {
        if (!GetEngine()->IsOnlineGame() && !GetEngine()->bMultiplayer)
            ShowPause(!GetPlayer()->eventIsGamePaused());
        else if (!GetController()->bRemote && !GetPlayer()->eventIsGamePaused())
            PauseCoopGame(1);
    } else if (!bCanPause) {
        if (Opsat.IsShown())
            Opsat.Escape();
        else if (Computer.IsShown())
            Computer.Escape();
    }
}

// CInGameMenusManager::LeaveSession -- hears no more of the session and ends it. The name is invented.
bool CInGameMenusManager::LeaveSession()
{
    RemoveSessionListener(this);
    if (GetEngine()->IsOnlineGame())
        GetEngine()->Disconnect(1, 0);
    return true;
}

// CInGameMenusManager::OnPlayerRemoved -- closes the pages before the game ends. The name is invented.
void CInGameMenusManager::OnPlayerRemoved(INT Player)
{
    if (State == 1) {
        if (GetController())
            GetPlayer()->eventEscapeView();
        State = 4;
    }
}

// CInGameMenusManager::VirtualSlot23 -- gives the player the name of his profile or of the session
void CInGameMenusManager::VirtualSlot23()
{
    AEPlayerController *Player = GetPlayer();
    if (GetEngine()->bMultiplayer) {
        FSessionPlayer Record;
        if (Player->bRemote)
            GetRemotePlayer(&Record);
        else
            GetLocalPlayer(&Record);
        Player->playerInfo->PlayerName = Record.Name;
    } else
        Player->playerInfo->PlayerName = ProfileName;
}

// CInGameMenusManager::SendInput -- tells the partner what the keys of the player do. The name is invented.
void CInGameMenusManager::SendInput()
{
    if (GetEngine()->IsOnlineGame() && !GetController()->bRemote) {
        UInput *Input = GetInput();
        for (INT i = 0; i < INPUT_KEY_COUNT; i++)
            SendBinding(i, &Input->Bindings[i]);
        SendBindingsEnd();
    }
}

// CInGameMenusManager::OnPlayersChanged -- takes the keys of the partner. The name is invented.
void CInGameMenusManager::OnPlayersChanged()
{
    if (GetEngine()->IsOnlineGame())
        ReceiveBindings(Interaction->GetViewport()->InputSelector->GetInputAt(1)->Bindings);
}

// CInGameMenusManager::CanOpenInventory -- whether the player can choose a gun now. The name is invented.
bool CInGameMenusManager::CanOpenInventory()
{
    if (!Interaction)
        return false;
    AEPlayerController *Player = GetPlayer();
    if (Player && Player->IManager && Player->eventCanAccessQuick() && !Player->bStopInput
        && (!PausePage || !PausePage->IsShown()) && (!OnlinePausePage || !OnlinePausePage->IsShown()))
        return !IsPlayerBusy();
    return false;
}
