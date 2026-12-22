// versus_menu_manager_pages.cpp -- UMenuManager: creation of the HUD pages
#include "versus_menu_manager.h"

void *MagmaMalloc(unsigned int Bytes, const TCHAR *Tag);
void MagmaFree(void *Pointer);
inline void *operator new(unsigned int Bytes) { return MagmaMalloc(Bytes, 0); }
inline void operator delete(void *Pointer) { MagmaFree(Pointer); }

// The pages' sizes; versus_mgm_hud_pages.h, versus_spy_hud.h and versus_merc_hud.h have their members.
class SpectatorHudPage : public MgmScreen {
public:
    SpectatorHudPage();
    BYTE unk_b4[0xad0 - 0xb4];
};

class SpyHud : public MgmScreen {
public:
    SpyHud();
    BYTE unk_b4[0x2cd8 - 0xb4];
};

class MercHud : public MgmScreen {
public:
    MercHud();
    BYTE unk_b4[0x2e58 - 0xb4];
};

class EndGameHudPage : public MgmScreen {
public:
    EndGameHudPage();
    BYTE unk_b4[0xc8 - 0xb4];
};

enum EHudPage {
    HUDPAGE_Spy,
    HUDPAGE_Merc,
    HUDPAGE_Spectator,
    HUDPAGE_EndGame
};

extern BYTE GMgmHudFlag_347f5c;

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
