// menu_manager_views.h -- what the pages of a running game need beside menu_manager.h
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_MENU_MANAGER_VIEWS_H
#define CAMPAIGN_MENUS_MENU_MANAGER_VIEWS_H

#include "menu_manager.h"
#include "../game/player/echelon_player_controller.h"

// VIEW: part of CMoviePlayer, to be joined with menu_manager.h
class CMoviePlayerView : public CMoviePlayer {
public:
    void StopNow();                                         // 0x1d56e0
};

// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CMenuManagerView : public CMenuManager {
public:
    bool CloseTopPage();                                    // 0x1d59b0
    void CenterCursor();                                    // 0x1d63e0
};

// VIEW: part of AEPlayerController, to be joined with echelon_player_controller.h
class CMenuPlayerView : public AEPlayerController {
public:
    void StopRenderWorld(UBOOL bStop);                      // 0x103800, of APlayerController
    UBOOL PauseGame(UBOOL bPause);                          // 0x2c3170
};

// The player whose menus these are.
inline CMenuPlayerView *GetMenuPlayer(CMenuManager *Manager)
{
    return (CMenuPlayerView *)Manager->GetController();
}
inline CMoviePlayerView *GetMovies(CMenuManager *Manager)
{
    return (CMoviePlayerView *)Manager->Movies;
}

#endif // CAMPAIGN_MENUS_MENU_MANAGER_VIEWS_H
