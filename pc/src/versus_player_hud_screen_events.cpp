// versus_player_hud_screen_events.cpp -- the player's display opens, closes and drops its interaction page
#include "versus_hud_page_actors.h"
#include "versus_player_hud_classes.h"

// The controller of the menus. Its bit at 0x34 is set while a HUD is up.
class UInteraction {
public:
    void SetHudOpen(BYTE Value);
};

extern UInteraction *GGUIController;

// MgmPlayerHud::OnActivate
bool MgmPlayerHud::OnActivate(MgmPage *Shown)
{
    GGUIController->SetHudOpen(1);
    MgmHudPage::OnActivate(Shown);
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
