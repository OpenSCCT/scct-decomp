// versus_uniaudio_frame_update_users.cpp -- an ordinary caller of FSArray's destructor, as context
//
// Never a unit. Compiled without /GL. Retail's other objects call this destructor as well, which
// leaves the object in ecx, where the exception clean-up of UUNIAudioSubsystem::Update passes it.
#include "versus_uniaudio_frame_scene.h"

// Scaffolding for the link, not part of any unit.
void ReleaseSimpleArray(FSArray *Array)
{
    Array->~FSArray();
}
