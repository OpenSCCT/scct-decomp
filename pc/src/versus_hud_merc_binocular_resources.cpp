// versus_hud_merc_binocular_resources.cpp -- finds the elements of the mercenary's sniper view
#include "versus_hud_page_screens.h"
#include "versus_mgm_inline_lookups.h"

__forceinline MgmArea *GetArea(MgmPackage *Package, MgmId Id)
{
    return Package->FindArea(Id);
}

__forceinline MgmArea *FindMgmArea(MgmPackage *Package, const ANSICHAR *Name)
{
    return GetArea(Package, MgmNameId(Name));
}

__forceinline MgmChild *FindMgmChild(MgmArea *Area, const ANSICHAR *Name)
{
    return Area->GetChild(Name);
}

static inline MgmTextContent *GetTextContent(const MgmChild *Child)
{
    return static_cast<MgmTextContent *>(Child->Content);
}
inline const TCHAR *GetText(const FString &Text)
{
    INT Length = Text.Num();
    if (Length)
        return *Text;
    return L"";
}
// MercBinocularHudPage::InitResources
void MercBinocularHudPage::InitResources()
{
    Controller = static_cast<ASPlayerController *>(GetMgmPlayerController());
    if (Controller)
        Hud = static_cast<ASHud *>(Controller->myHUD);
    PlayerProfile = GetMgmPersistentData()->PlayerProfile;

    Zoom = FindMgmArea(Package, "A_ZoomDef");
    Frame = FindMgmArea(Package, "MERC_SNIPE_frame");
    FindMgmChild(Zoom, "IconZoomUp")->Visible = 0;
    FindMgmChild(Zoom, "IconZoomDown")->Visible = 0;
    FindMgmChild(Zoom, "textZoomDef1")->Visible = 0;
    FindMgmChild(Zoom, "textZoomDef2")->Visible = 0;
    FindMgmChild(Zoom, "textZoomDef3")->Visible = 0;
    FindMgmChild(Zoom, "PCtextZoomDef4")->Visible = 0;
    FindMgmChild(Zoom, "PCtextZoomDef4Binding")->Visible = 0;
    ZoomValue = static_cast<MgmTextContent *>(FindMgmChild(Zoom, "ZoomValue")->Content);
    ZoomValue->SetExternalText(ZoomLabels[2]);
    ZoomLevel = 1;
    appSprintf(ZoomLabels[0], L"x6");
    appSprintf(ZoomLabels[1], L"x4");
    appSprintf(ZoomLabels[2], L"x2");

    Sights = static_cast<MgmImageContent *>(FindMgmChild(Zoom, "sights")->Content)->GetImage();
    HorizontalAxis = static_cast<MgmImageContent *>(FindMgmChild(Zoom, "horizontalAxis")->Content)->GetImage();
    VerticalAxis = static_cast<MgmImageContent *>(FindMgmChild(Zoom, "verticalAxis")->Content)->GetImage();
    Sights->GetPosition(Position);
    MgmImage *Image = static_cast<MgmImageContent *>(FindMgmChild(Zoom, "sights")->Content)->GetImage();
    HalfWidth = INT((Image->Region.Right - Image->Region.Left) * 0.5f);
    HalfHeight = INT((Image->Region.Bottom - Image->Region.Top) * 0.5f);

    BreathGauge = FindMgmArea(Package, "A_GaugeBreath");
    DistanceText = "";
    Distance = GetTextContent(FindMgmChild(Zoom, "distance"));
    Distance->SetExternalText(GetText(DistanceText));

    MessageAlert = FindMgmArea(Package, "A_MessageAlert");
    Speak = FindMgmArea(Package, "A_SpeakDEFBin");
    SpeakText = GetTextContent(FindMgmChild(Speak, "_TextSpeakDEF"));
    FindMgmChild(Speak, "Element4")->Visible = 0;
    RefreshKeyBindings();
    MgmArea *Invite = FindMgmArea(Package, "A_GameInvite");
    Invite->SetVisible(0, 1);

    ReticuleMessageChild = FindMgmChild(FindMgmArea(Package, "A_MessageReticule"), "messageReticule");
    ReticuleMessageText = GetTextContent(ReticuleMessageChild);
    ReticuleMessage = "";
    ReticuleMessageText->SetExternalText(*ReticuleMessage);
    ReticuleMessageKeyframe = ReticuleMessageChild->Content->Keyframe;
    MgmHudPage::InitResources();
}
