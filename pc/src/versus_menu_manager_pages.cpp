// versus_menu_manager_pages.cpp -- UMenuManager: creation of the HUD pages
#include "versus_menu_manager.h"
#include "versus_player_hud_classes.h"

void *MagmaMalloc(unsigned int Bytes, const TCHAR *Tag);
void MagmaFree(void *Pointer);
inline void *operator new(unsigned int Bytes) { return MagmaMalloc(Bytes, 0); }
inline void operator delete(void *Pointer) { MagmaFree(Pointer); }

enum EHudPage {
    HUDPAGE_Spy,
    HUDPAGE_Merc,
    HUDPAGE_Spectator,
    HUDPAGE_EndGame
};

// UMenuManager::OpenHudPage
void UMenuManager::OpenHudPage(INT Page)
{
    MgmScreen *Screen;

    GMgmHudFlag_347f5c = 0;
    switch (Page) {
    case HUDPAGE_Spectator:
        Screen = new SpectatorHudPage;
        break;
    case HUDPAGE_Spy:
        Screen = new SpyHud;
        break;
    case HUDPAGE_Merc:
        Screen = new MercHud;
        break;
    case HUDPAGE_EndGame:
        Screen = new EndGameHudPage;
        break;
    default:
        return;
    }
    OpenMgmScreen(Screen, 1, 1);
}
