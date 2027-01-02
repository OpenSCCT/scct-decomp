// game_menu_view.h -- the manager of the menus of a running game
//
// The names are invented, except that of the manager: the game allocates it as CInGameMenusManager.
#ifndef CAMPAIGN_MENUS_GAME_MENU_VIEW_H
#define CAMPAIGN_MENUS_GAME_MENU_VIEW_H

#include "menu_manager_views.h"

// VIEW: part of CGameMenuManager, to be joined with menu_manager.h
class CGameMenuView : public CMenuManagerView {
public:
    void QuitCoopGame();                                    // 0x2217e0, tells the other player
    void QuitGame();                                        // 0x223740
    void RestartMap(const TCHAR *MapName);                  // 0x223870
};

#endif // CAMPAIGN_MENUS_GAME_MENU_VIEW_H
