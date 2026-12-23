// mgm_screen_lookup.cpp -- MgmScreen: finding its controls

#include "../core/containers.h"
#include "mgm_hud_pages.h"
#include "../magma/files.h"
#include "../magma/children.h"

ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Destination);

// MgmScreen::FindChild
MgmChild *MgmScreen::FindChild(const FString &Name)
{
    return FindMgmChild(Page, appToAnsi(*Name, 0));
}
