#include "versus_pawn_action_events.h"
#include "versus_viewport_types.h"
#include "versus_scene_level_types.h"
#include "versus_mgm_audio.h"
#include "versus_mgm_hud_context.h"
#include "versus_mgm_hud_pages.h"

enum ESoundFlags { SF_No3D = 0x10 };
extern const FVector &GMath_Zero;

void MgmScreen::PlaySound(USound *Sound)
{
    APlayerController *Actor = GMgmMenuSystem->Viewport->Actor;
    if (Actor && Actor->XLevel && Actor->XLevel->Engine && Actor->XLevel->Engine->Audio) {
        Actor->XLevel->Engine->Audio->PlaySound(0, 0, Sound, GMath_Zero, 1.f, 4096.f, 1.f,
                                                SF_No3D, 0.f, 0.f, -1);
    }
}
