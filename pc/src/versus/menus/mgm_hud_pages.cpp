// mgm_hud_pages.cpp -- choosing the HUD page for the player's state

#include "../build.h"
#include "../core/ansi_fstring.h"
#include "mgm_hud_pages.h"

// MgmGameScreen::MgmGameScreen
MgmGameScreen::MgmGameScreen(const FString &PackageName, const FString &PageName)
    : MgmScreen(PackageName, PageName)
{
}

// MgmHudPage::MgmHudPage
MgmHudPage::MgmHudPage(const FString &PackageName, const FString &PageName)
    : MgmGameScreen(PackageName, PageName)
{
}

// MgmInteractionPage::MgmInteractionPage
MgmInteractionPage::MgmInteractionPage(const FString &PackageName, const FString &PageName)
    : MgmHudPage(PackageName, PageName)
{
}
