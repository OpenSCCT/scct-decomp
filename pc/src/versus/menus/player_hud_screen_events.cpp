// player_hud_screen_events.cpp -- the player's display opens, closes and drops its interaction page
#include "hud_page_actors.h"
#include "player_hud_classes.h"
#include "../engine/interactions.h"
#include "../magma/interface/interface_interaction.h"

// MgmPlayerHud::OnActivate
bool MgmPlayerHud::OnActivate(MgmPage *Shown)
{
    static_cast<UMagmaInteraction *>(GMagmaInteraction)->SetInHud(1);
    MgmHudPage::OnActivate(Shown);
    return true;
}

// MgmPlayerHud::CloseScreen
void MgmPlayerHud::CloseScreen()
{
    static_cast<UMagmaInteraction *>(GMagmaInteraction)->SetInHud(0);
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
