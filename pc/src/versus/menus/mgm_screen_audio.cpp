// mgm_screen_audio.cpp -- MgmScreen: the sounds it plays

#include "../game/pawn/pawn_action_events.h"
#include "../engine/viewport_types.h"
#include "../render/scene_level_types.h"
#include "mgm_audio.h"
#include "mgm_hud_context.h"
#include "mgm_hud_pages.h"

extern const FVector &GMath_Zero;

// MgmScreen::PlaySound
void MgmScreen::PlaySound(USound *Sound)
{
    APlayerController *Actor = GMgmMenuSystem->Viewport->Actor;
    if (Actor && Actor->XLevel && Actor->XLevel->Engine && Actor->XLevel->Engine->Audio) {
        Actor->XLevel->Engine->Audio->PlaySound(0, 0, Sound, GMath_Zero, 1.f, 4096.f, 1.f,
                                                SF_No3D, 0.f, 0.f, -1);
    }
}
