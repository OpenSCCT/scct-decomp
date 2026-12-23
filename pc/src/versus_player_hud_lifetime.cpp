// versus_player_hud_lifetime.cpp -- construction and destruction of the spy and mercenary HUD pages
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_player_hud_classes.h"

// SpyHud::SpyHud
SpyHud::SpyHud() : MgmPlayerHud("Hud", "P_HudATT")
{
}

// MercHud::MercHud
MercHud::MercHud() : MgmPlayerHud("Hud", "P_HudDEF")
{
}
