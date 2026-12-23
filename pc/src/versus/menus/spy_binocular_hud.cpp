// spy_binocular_hud.cpp -- the page of the spy's binoculars
#include "../build.h"
#include "../core/ansi_fstring.h"
#include "mgm_hud_pages.h"
#include "mgm_device_pages.h"
#include "../game/pawn/pawn_action_events.h"
#include "../game/mission/persistent_data.h"
#include "../magma/contents.h"
#include "mgm_bindings.h"

INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// SpyInteractionHudPage::SpyInteractionHudPage
SpyInteractionHudPage::SpyInteractionHudPage() : MgmInteractionPage("Hud", "P_InterATT")
{
}

// SpyBinocularHudPage::InitResources
void SpyBinocularHudPage::InitResources()
{
    Controller = static_cast<ASPlayerController *>(GetMgmPlayerController());
    if (Controller)
        Hud = Controller->myHUD;
    PlayerProfile = GetMgmPersistentData()->PlayerProfile;
    BindMgmArea(Zoom, Package, "A_ZoomAtt");
    FindMgmChild(Zoom, "IconZoomUp")->Visible = 0;
    FindMgmChild(Zoom, "IconZoomDown")->Visible = 0;
    FindMgmChild(Zoom, "textZoomAtt1")->Visible = 0;
    FindMgmChild(Zoom, "textZoomAtt2")->Visible = 0;
    FindMgmChild(Zoom, "PCtextZoomAtt3")->Visible = 0;
    FindMgmChild(Zoom, "PCtextZoomAtt3Binding")->Visible = 0;
    appSprintf(ZoomLabels[0], L"x6");
    appSprintf(ZoomLabels[1], L"x4");
    appSprintf(ZoomLabels[2], L"x2");
    ZoomValue = static_cast<MgmText *>(FindMgmChild(Zoom, "ZoomValue")->Content);
    ZoomValue->SetText(ZoomLabels[2]);
    ZoomLevel = 1;
    ZoomInside = static_cast<MgmImageKeyframe *>(FindMgmChild(Zoom, "zoomInside")->Content->Keyframe);
    ZoomInside->GetPosition(Center);
    Right.X = Center.X + 35;
    Right.Y = Center.Y;
    Left.X = Center.X - 35;
    Left.Y = Center.Y;
    RefreshKeyBindings();
    BindMgmArea(Speak, Package, "A_SpeakATTBin");
    SpeakText = static_cast<MgmText *>(FindMgmChild(Speak, "_TextSpeakATT")->Content);
    HideMgmChild(Speak, "Element4");
    FindMgmArea(Package, "A_GameInvite")->SetVisible(0, 1);
    MgmHudPage::InitResources();
}

// SpyBinocularHudPage::SpyBinocularHudPage
SpyBinocularHudPage::SpyBinocularHudPage() : MgmHudPage("Hud", "P_BinocularsATT")
{
}
