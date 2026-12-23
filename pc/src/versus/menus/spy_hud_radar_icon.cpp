// spy_hud_radar_icon.cpp -- the spy's HUD page: one icon on the radar

#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../collision/level_trace_vector.h"

// SpyHud::UpdateRadarIcon
bool SpyHud::UpdateRadarIcon(FVector Location, FLOAT Sine, FLOAT Cosine, INT Team, INT Index)
{
    switch (Team) {
    case 0:
        if (Index > 1)
            return true;
        return PositionRadarIcons(Teammates(Index), TeammatesHigher(Index), TeammatesLower(Index),
                                 0, Location, Sine, Cosine);
    case 1:
        if (Index > 3)
            return true;
        return PositionRadarIcons(Enemies(Index), EnemiesHigher(Index), EnemiesLower(Index),
                                 EnemyArrows(Index), Location, Sine, Cosine);
    }
    return false;
}
