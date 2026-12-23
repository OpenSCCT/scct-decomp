// sticky_camera_hud.cpp -- the page of a sticky camera
#include "../build.h"
#include "../core/ansi_fstring.h"
#include "mgm_device_pages.h"
#include "../game/pawn/pawn_action_events.h"
#include "../game/mission/persistent_data.h"
#include "mgm_bindings.h"

// StickyCameraHudPage::InitResources
void StickyCameraHudPage::InitResources()
{
    APlayerController *Player = GetMgmPlayerController();
    if (Player)
        Hud = Player->myHUD;
    PlayerProfile = GetMgmPersistentData()->PlayerProfile;
    BindMgmArea(Background, Package, "StickyCamFond");
    FindMgmChild(Background, "IconStickyCamUp")->Visible = 0;
    FindMgmChild(Background, "IconStickyCamA")->Visible = 0;
    FindMgmChild(Background, "IconStickyCamB")->Visible = 0;
    FindMgmChild(Background, "textStickyCam1")->Visible = 0;
    FindMgmChild(Background, "textStickyCam2")->Visible = 0;
    FindMgmChild(Background, "textStickyCam3")->Visible = 0;
    FindMgmChild(Background, "cadre")->Visible = 0;
    RefreshKeyBindings();
    FindMgmArea(Package, "A_GameInvite")->SetVisible(0, 1);
    MgmHudPage::InitResources();
}

// StickyCameraHudPage::StickyCameraHudPage
StickyCameraHudPage::StickyCameraHudPage() : MgmHudPage("Hud", "P_StickyCam")
{
    Controller = GetMgmPlayerController();
}
