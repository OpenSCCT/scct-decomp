// i3dl2_listener.cpp -- the reverberation of a zone
//
// The function was compiled without optimisation, as the sounds next to it were.
#include "i3dl2_listener.h"

#pragma optimize("", off)

// UI3DL2Listener::PostEditChange: has the sound system take over the settings.
void UI3DL2Listener::PostEditChange()
{
    UObject::PostEditChange();
    Updated = 1;
}
