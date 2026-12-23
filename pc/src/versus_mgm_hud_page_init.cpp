// versus_mgm_hud_page_init.cpp -- opening an in-game HUD page
#include "versus_build.h"
#include "versus_ansi_fstring.h"
#include "versus_mgm_hud_pages.h"

void SelectDefaultWidget(MgmArea *Page);

// MgmHudPage::InitResources
void MgmHudPage::InitResources()
{
    MgmGameScreen::InitResources();
    SelectDefaultWidget(Page);
}

// MgmHudPage::OnActivate
bool MgmHudPage::OnActivate(MgmPage *Shown)
{
    return true;
}
