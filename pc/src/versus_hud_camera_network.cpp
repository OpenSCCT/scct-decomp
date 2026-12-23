// versus_hud_camera_network.cpp -- the page a mercenary sees through a network camera
#include "versus_hud_page_actors.h"
#include "versus_mgm_device_pages.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_bindings.h"

// CameraNetworkHudPage::CameraNetworkHudPage
CameraNetworkHudPage::CameraNetworkHudPage() : MgmHudPage("Hud", "P_CamNetwork")
{
    Controller = static_cast<ASPlayerController *>(GetMgmPlayerController());
    if (Controller) {
        Hud = static_cast<ASHud *>(Controller->myHUD);
        Pawn = static_cast<ASBasePawn *>(Controller->Pawn);
    }
    PlayerProfile = GetMgmPersistentData()->PlayerProfile;
}

// CameraNetworkHudPage::InitResources
void CameraNetworkHudPage::InitResources()
{
    BindMgmArea(CameraArea, Package, "A_CamNetwork");
    CameraText = static_cast<MgmText *>(FindMgmChild(CameraArea, "textCamNetwork4")->Content);
    BindMgmArea(MessageAlert, Package, "A_MessageAlert");
    FindMgmChild(CameraArea, "IconStickyCamUp")->Visible = 0;
    FindMgmChild(CameraArea, "IconCamNetA")->Visible = 0;
    FindMgmChild(CameraArea, "IconCamNetB")->Visible = 0;
    FindMgmChild(CameraArea, "IconCamNetX")->Visible = 0;
    FindMgmChild(CameraArea, "textCamNetwork1")->Visible = 0;
    FindMgmChild(CameraArea, "textCamNetwork2")->Visible = 0;
    FindMgmChild(CameraArea, "textCamNetwork3")->Visible = 0;
    FindMgmChild(CameraArea, "textCamNetwork5")->Visible = 0;
    RefreshKeyBindings();
    FindMgmArea(Package, "A_GameInvite")->SetVisible(0, 1);
    MgmHudPage::InitResources();
}
