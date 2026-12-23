// versus_player_hud_radar_icon_base.cpp -- the HUD both teams share puts nobody on the radar
#include "versus_hud_page_actors.h"
#include "versus_player_hud_classes.h"

// MgmPlayerHud::UpdateRadarIcon: each team's HUD has its own.
bool MgmPlayerHud::UpdateRadarIcon(FVector Location, FLOAT Sine, FLOAT Cosine, INT Team, INT Index)
{
    return false;
}
