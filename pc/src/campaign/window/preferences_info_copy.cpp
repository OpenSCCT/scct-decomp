// preferences_info_copy.cpp -- the copy of the description of one page of the preferences
//
// The name of the structure is that of core/preferences_info.h.
#include "../core/containers.h"
#include "../core/preferences_info.h"

// FAKEMATCH: the constructor of the line that keeps such a description (0x1b400 has it in line). Without a caller the
// compiler leaves the copy out. The name is invented.
#pragma inline_depth(0)
void CopyPreferencesInfo(void *Place, const FPreferencesInfo &Info)
{
    new(Place) FPreferencesInfo(Info);
}
#pragma inline_depth()
