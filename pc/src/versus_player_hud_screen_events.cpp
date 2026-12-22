// versus_player_hud_screen_events.cpp -- the player's display opens, closes and drops its interaction page
#include "versus_hud_page_screens.h"

// The controller of the menus. Its bit at 0x34 is set while a HUD is up.
class UInteraction {
public:
    void SetHudOpen(BYTE Value);
};

extern UInteraction *GGUIController;

bool CloseMgmScreen();

// MgmPlayerHud::ScreenEvent1
bool MgmPlayerHud::ScreenEvent1(INT Value)
{
    GGUIController->SetHudOpen(1);
    MgmHudPage::ScreenEvent1(Value);
    return true;
}

// MgmPlayerHud::CloseScreen
void MgmPlayerHud::CloseScreen()
{
    GGUIController->SetHudOpen(0);
    MgmScreen::CloseScreen();
}

// MgmPlayerHud::CloseInteractionPage
void MgmPlayerHud::CloseInteractionPage()
{
    if (InteractionPage) {
        CloseMgmScreen();
        InteractionPage = 0;
    }
}
