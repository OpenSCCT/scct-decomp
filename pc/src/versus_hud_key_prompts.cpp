// versus_hud_key_prompts.cpp -- the key names the binocular pages show beside each action
#include "versus_hud_page_actors.h"
#include "versus_mgm_device_pages.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include "versus_mgm_contents.h"

#define FIRE_COMMAND L"AltFire | GadgetQuickChoice 1 | HoldBreath"


// MercBinocularHudPage::RefreshKeyBindings
void MercBinocularHudPage::RefreshKeyBindings()
{
    appSprintf(ZoomKeys, L"%s / %s",
               *Controller->Player->GUIController->LocalizedKeyName[KEY_MouseWheelUp],
               *Controller->Player->GUIController->LocalizedKeyName[KEY_MouseWheelDown]);
    static_cast<MgmText *>(FindMgmChild(Zoom, "PCtextZoomDef1Binding")->Content)
        ->SetText(ZoomKeys);

    INT Key = FindBoundKey(L"SwitchBinocularVision");
    if (Key == -1)
        appSprintf(SwitchKey, L"");
    else
        appSprintf(SwitchKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmText *>(FindMgmChild(Zoom, "PCtextZoomDef2Binding")->Content)
        ->SetText(SwitchKey);

    Key = FindBoundKey(FIRE_COMMAND);
    if (Key == -1)
        appSprintf(FireKey, L"");
    else
        appSprintf(FireKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmText *>(FindMgmChild(Zoom, "PCtextZoomDef3Binding")->Content)
        ->SetText(FireKey);

    Key = FindBoundKey(L"HackComm");
    if (Key == -1)
        appSprintf(HackKey, L"");
    else
        appSprintf(HackKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmText *>(FindMgmChild(Zoom, "PCtextZoomDef4Binding")->Content)
        ->SetText(HackKey);
}

// SpyBinocularHudPage::RefreshKeyBindings
void SpyBinocularHudPage::RefreshKeyBindings()
{
    appSprintf(ZoomKeys, L"%s / %s",
               *Controller->Player->GUIController->LocalizedKeyName[KEY_MouseWheelUp],
               *Controller->Player->GUIController->LocalizedKeyName[KEY_MouseWheelDown]);
    static_cast<MgmText *>(FindMgmChild(Zoom, "PCtextZoomAtt1Binding")->Content)
        ->SetText(ZoomKeys);

    INT Key = FindBoundKey(L"SwitchBinocularVision");
    if (Key == -1)
        appSprintf(SwitchKey, L"");
    else
        appSprintf(SwitchKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmText *>(FindMgmChild(Zoom, "PCtextZoomAtt2Binding")->Content)
        ->SetText(SwitchKey);

    Key = FindBoundKey(L"HackComm");
    if (Key == -1)
        appSprintf(HackKey, L"");
    else
        appSprintf(HackKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmText *>(FindMgmChild(Zoom, "PCtextZoomAtt3Binding")->Content)
        ->SetText(HackKey);
}
