// merc_binocular_hud.cpp -- the page of the mercenary's binoculars
#include "../build.h"
#include "../core/ansi_fstring.h"
#include "mgm_device_pages.h"
#include "mgm_hud_pages.h"

// MercInteractionHudPage::MercInteractionHudPage
MercInteractionHudPage::MercInteractionHudPage() : MgmInteractionPage("Hud", "P_InterDEF")
{
}

// MercBinocularHudPage::MercBinocularHudPage
MercBinocularHudPage::MercBinocularHudPage() : MgmHudPage("Hud", "P_BinocularsDEF")
{
}
