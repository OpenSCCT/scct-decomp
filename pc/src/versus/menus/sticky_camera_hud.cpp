// sticky_camera_hud.cpp -- the page of a sticky camera

#include "../build.h"
#include "../core/ansi_fstring.h"
#include "mgm_device_pages.h"

// StickyCameraHudPage::StickyCameraHudPage
StickyCameraHudPage::StickyCameraHudPage() : MgmHudPage("Hud", "P_StickyCam")
{
    Controller = GetMgmPlayerController();
}
