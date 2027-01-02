// game_interactions.cpp -- the three interactions that tie the menus to a viewport
//
// The functions are named after the C++ blocks of the script classes.
#include "game_interactions.h"
#include "in_game_menus.h"
#include "pre_game_menus.h"

// USCMagmaInteractionMPGame::Load -- makes the menus of every player of a cooperative game
UBOOL CCoopGameInteraction::Load(UEngine *Engine)
{
    CMenuInteraction::Load(Engine);
    for (INT i = 1; i <= GetViewport()->InputSelector->GetPlayerCount(); i++) {
        APlayerController *Player = static_cast<CPlayerList *>(GetViewport()->InputSelector)->GetController(i);
        if (Player) {
            CMenuManager *Menus = new(L"CInGameMenusManager") CInGameMenusManager(this, i);
            if (Menus) {
                Menus->Initialize();
                Managers.AddItem((INT)Menus);
            }
            if (Player == GetController())
                SetMenus(Menus);
        }
    }
    return 1;
}

// USCMagmaInteractionPREGame::Load -- makes the menus before a game
UBOOL CPreGameInteraction::Load(UEngine *Engine)
{
    CMenuInteraction::Load(Engine);
    DWORD Player = GetViewport() && GetViewport()->InputSelector ? GetFirstPlayer() : 0;
    CMenuManager *Menus = new(L"CPreGameMenusManagerPC") CPreGameMenusManagerPC(this, Player);
    if (Menus) {
        Menus->Initialize();
        SetMenus(Menus);
    }
    return 1;
}

// USCMagmaInteractionPREGame::UnLoad -- ends the menus before a game
UBOOL CPreGameInteraction::UnLoad()
{
    CMenuManager *Menus = GetMenus();
    if (Menus) {
        Menus->VirtualSlot2();
        delete Menus;
    }
    SetMenus(0);
    CMenuInteraction::UnLoad();
    return 1;
}

// USCMagmaInteractionPREGame::ProcessKeyEvent -- offers a key to the menus and then to everything else
UBOOL CPreGameInteraction::ProcessKeyEvent(INT Key, INT Action, FLOAT Delta)
{
    CMenuManagerKeys *Menus = (CMenuManagerKeys *)GetMenus();
    Menus->bKeyHandled = true;
    if (Menus->HasPopup() && Menus->HandleKey(Key, Action, Delta))
        return 1;
    return CMenuInteraction::ProcessKeyEvent(Key, Action, Delta);
}

// USCMagmaInteractionPREGame::RestartMusic -- starts the music of the menus again when a game could not be started
void CPreGameInteraction::RestartMusic(UBOOL bLaunched)
{
    CMenuManagerKeys *Menus = (CMenuManagerKeys *)GetMenus();
    if (Menus) {
        Menus->ForgetSong();
        if (bLaunched)
            ((CPreGameMenuManager *)(CMenuManager *)Menus)->StartMusic();
    }
}

// USCMagmaInteractionSPGame::Load -- makes the menus of a game for one player
UBOOL CSoloGameInteraction::Load(UEngine *Engine)
{
    CMenuInteraction::Load(Engine);
    DWORD Player = GetViewport() && GetViewport()->InputSelector ? GetFirstPlayer() : 0;
    CMenuManager *Menus = new(L"CInGameMenusManager") CInGameMenusManager(this, Player);
    if (Menus) {
        Menus->Initialize();
        SetMenus(Menus);
    }
    return 1;
}

// USCMagmaInteractionSPGame::UnLoad -- ends the menus of a game for one player
UBOOL CSoloGameInteraction::UnLoad()
{
    CMenuManager *Menus = GetMenus();
    if (Menus) {
        Menus->VirtualSlot2();
        delete Menus;
    }
    SetMenus(0);
    CMenuInteraction::UnLoad();
    return 1;
}

// USCMagmaInteractionSPGame::Save -- lets the menus note what a saved game needs
UBOOL CSoloGameInteraction::Save()
{
    if (GetMenus())
        GetMenus()->VirtualSlot3();
    return 1;
}

// USCMagmaInteractionSPGame::Reload -- brings the menus back to what a saved game tells
UBOOL CSoloGameInteraction::Reload()
{
    CMenuManager *Menus = GetMenus();
    if (Menus) {
        Menus->Player = GetViewport() && GetViewport()->InputSelector ? GetFirstPlayer() : 0;
        Menus->VirtualSlot4();
    }
    return 1;
}

// USCMagmaInteractionSPGame::CanSave -- asks the player whether the game can be saved
UBOOL CSoloGameInteraction::CanSave()
{
    if (GetMenus() && GetMenus()->GetController()->eventCanSaveGame())
        return 1;
    return 0;
}

// USCMagmaInteractionSPGame::CanLoad -- asks the player whether a saved game can be loaded
UBOOL CSoloGameInteraction::CanLoad()
{
    if (GetMenus() && GetMenus()->GetController()->eventCanLoadGame())
        return 1;
    return 0;
}
