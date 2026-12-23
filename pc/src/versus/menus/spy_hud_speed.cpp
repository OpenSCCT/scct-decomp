// spy_hud_speed.cpp -- the spy HUD's movement speed indicator
#include "../math/core_math.h"
#include "../build.h"
#include "../../unreal_containers.h"
#include "player_hud_classes.h"
#include "../game/hud/hud_actor_types.h"

// MgmArea::SetFrame
inline void MgmArea::SetFrame(INT Frame, bool bUpdate)
{
    SetTime(MillisecondsPerFrame * Frame * 0.001f, bUpdate);
}

// SpyHud::UpdateSpeed
void SpyHud::UpdateSpeed()
{
    if (Controller->bFastSpeed) {
        if (Speed->GetFrame() > 0) {
            Speed->SetPlaying(0);
            Speed->SetTime(0, 1);
        }
    } else if (!Speed->Playing) {
        Speed->SetFrame(1, 1);
        Speed->SetPlaying(1);
    }
}
