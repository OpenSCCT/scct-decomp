// versus_hud_camera_network_update.cpp -- the frame update and the key prompts of the network camera page
#include "versus_hud_page_actors.h"
#include "versus_mgm_device_pages.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include "versus_mgm_contents.h"

// CameraNetworkHudPage::RefreshKeyBindings
void CameraNetworkHudPage::RefreshKeyBindings()
{
    appSprintf(ZoomKeys, L"%s / %s",
               *Controller->Player->GUIController->LocalizedKeyName[KEY_MouseWheelUp],
               *Controller->Player->GUIController->LocalizedKeyName[KEY_MouseWheelDown]);
    static_cast<MgmText *>(FindMgmChild(CameraArea, "PCtextCamNetwork1Binding")->Content)
        ->SetText(ZoomKeys);

    INT Key = FindBoundKey(L"Use");
    if (Key == -1)
        appSprintf(UseKey, L"");
    else
        appSprintf(UseKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmText *>(FindMgmChild(CameraArea, "PCtextCamNetwork2Binding")->Content)
        ->SetText(UseKey);
    Key = FindBoundKey(L"BTW");
    if (Key != -1)
        appSprintf(UseKey, L"%s / %s", UseKey,
                   *Controller->Player->GUIController->LocalizedKeyName[Key]);

    Key = FindBoundKey(L"AltFire | GadgetQuickChoice 1 | HoldBreath");
    if (Key == -1)
        appSprintf(FireKey, L"");
    else
        appSprintf(FireKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmText *>(FindMgmChild(CameraArea, "PCtextCamNetwork3Binding")->Content)
        ->SetText(FireKey);
}

// CameraNetworkHudPage::OnTick
bool CameraNetworkHudPage::OnTick(MgmPage *Shown, FLOAT DeltaSeconds)
{
    Pawn = static_cast<ASBasePawn *>(Controller->Pawn);
    if (Pawn && Pawn->UsedObject) {
        ASCamNetwork *Camera = static_cast<ASCamNetwork *>(Controller->SBPawn->UsedObject);
        if (Camera) {
            if (Camera->aUsedByPawn != Pawn)
                appSprintf(CameraLabel, L"%s", Camera->tCamAlreadyInUse);
            else if (Camera->CamName != "")
                appSprintf(CameraLabel, L"%s", Camera->CamName);
        } else {
            appSprintf(CameraLabel, L"");
        }
        CameraText->SetText(CameraLabel);
        UpdateAlert();
        if (PlayerProfile && PlayerProfile->bKeyboardConfigHasChanged && Page->Visible) {
            RefreshKeyBindings();
            PlayerProfile->bKeyboardConfigHasChanged = 0;
        }
    }
    return false;
}
