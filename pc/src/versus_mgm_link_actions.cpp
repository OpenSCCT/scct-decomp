// versus_mgm_link_actions.cpp -- what the frame and sound actions of the Magma library do
//
// The class names follow the menu file reader (versus_mgm_reader.h). Execute is the third
// slot of the vtables at 0x10bf0dc4 and 0x10bf1ca4. The method names are invented.

#include "versus_mgm_globals.h"

// MgmFrameAction::Execute
void MgmFrameAction::Execute()
{
    if (Link.Area)
        Link.Area->SetTime(Link.Area->MillisecondsPerFrame * Frame * 0.001f, 1);
}

// MgmSoundAction::Execute
void MgmSoundAction::Execute()
{
    if (GMgmSoundPlayer)
        GMgmSoundPlayer->PlaySound(Sound);
}
