// spy_binocular_hud.cpp -- the page of the spy's binoculars
#include "../build.h"
#include "../core/ansi_fstring.h"
#include "mgm_hud_pages.h"
#include "mgm_device_pages.h"

// SpyInteractionHudPage::SpyInteractionHudPage
SpyInteractionHudPage::SpyInteractionHudPage() : MgmInteractionPage("Hud", "P_InterATT")
{
}

// SpyBinocularHudPage::SpyBinocularHudPage
SpyBinocularHudPage::SpyBinocularHudPage() : MgmHudPage("Hud", "P_BinocularsATT")
{
}
