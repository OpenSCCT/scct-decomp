// game_interactions.h -- how a viewport starts the menus of its game, ends them and tells them what happens
//
// The functions are named after the C++ blocks of the script classes. The names of the managers are the tags of their
// memory.
#ifndef CAMPAIGN_MENUS_GAME_INTERACTIONS_H
#define CAMPAIGN_MENUS_GAME_INTERACTIONS_H

#include "magma_interaction.h"
#include "menu_manager.h"

class UEngine;

// The number of the player at a place of the list.
// VIEW: part of ActorInputSelector, to be joined with engine/viewport.h
class CPlayerList : public CInputSelector {
public:
    BYTE GetPlayer(INT Index);                      // 0x145e20
};

// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CMenuManagerKeys : public CMenuManager {
public:
    UBOOL HandleKey(INT Key, INT Action, FLOAT Delta);              // 0x1d4ac0

    INT HasPopup() const { return *(const INT *)(unk_d0 + 0x14); }  // 0xe4, a guess
    void ForgetSong() { *(INT *)(unk_d0 + 0x1c) = 0; }              // 0xec, a guess
};

// VIEW: part of USCMagmaInteraction, to be joined with magma_interaction.h
class CMenuInteraction : public USCMagmaInteraction {
public:
    UBOOL Load(UEngine *Engine);                    // 0x10da70
    UBOOL UnLoad();                                 // 0x10da80
    UBOOL ProcessKeyEvent(INT Key, INT Action, FLOAT Delta);        // 0x10db60
    APlayerController *GetController();             // 0x10e2a0

    BYTE GetFirstPlayer()
    {
        return static_cast<CPlayerList *>(GetViewport()->InputSelector)->GetPlayer(0);
    }
    CMenuManager *GetMenus() const { return (CMenuManager *)m_pMenusManager; }
    void SetMenus(CMenuManager *Menus) { m_pMenusManager = (INT)Menus; }
};

// VIEW: part of USCMagmaInteractionSPGame, to be joined with magma_interaction.h
class CSoloGameInteraction : public CMenuInteraction {
public:
    UBOOL Load(UEngine *Engine);
    UBOOL UnLoad();
    UBOOL Save();
    UBOOL Reload();
    UBOOL CanSave();
    UBOOL CanLoad();
};

// VIEW: part of USCMagmaInteractionPREGame, to be joined with magma_interaction.h
class CPreGameInteraction : public CMenuInteraction {
public:
    UBOOL Load(UEngine *Engine);
    UBOOL UnLoad();
    UBOOL ProcessKeyEvent(INT Key, INT Action, FLOAT Delta);
    void RestartMusic(UBOOL bLaunched);
};

// VIEW: part of USCMagmaInteractionMPGame, to be joined with magma_interaction.h
class CCoopGameInteraction : public CMenuInteraction {
public:
    UBOOL Load(UEngine *Engine);

private:
    TArray<INT> Managers;                           // 0x98, m_arrMenusManager
};

#endif // CAMPAIGN_MENUS_GAME_INTERACTIONS_H
