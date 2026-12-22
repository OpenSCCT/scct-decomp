// versus_hud_sticky_camera_prompts.cpp -- the key names the sticky camera page shows beside each action
#include "versus_hud_page_screens.h"

// StickyCameraHudPage::RefreshKeyBindings
void StickyCameraHudPage::RefreshKeyBindings()
{
    appSprintf(ZoomKeys, L"%s / %s",
               *Controller->Player->GUIController->LocalizedKeyName[KEY_MouseWheelUp],
               *Controller->Player->GUIController->LocalizedKeyName[KEY_MouseWheelDown]);
    static_cast<MgmTextContent *>(FindMgmChild(Background, "PCtextStickyCam1Binding")->Content)
        ->SetExternalText(ZoomKeys);

    INT Key = FindBoundKey(L"Use");
    if (Key == -1)
        appSprintf(UseKey, L"");
    else
        appSprintf(UseKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmTextContent *>(FindMgmChild(Background, "PCtextStickyCam2Binding")->Content)
        ->SetExternalText(UseKey);

    Key = FindBoundKey(L"AltFire | GadgetQuickChoice 1 | HoldBreath");
    if (Key == -1)
        appSprintf(FireKey, L"");
    else
        appSprintf(FireKey, L"%s", *Controller->Player->GUIController->LocalizedKeyName[Key]);
    static_cast<MgmTextContent *>(FindMgmChild(Background, "PCtextStickyCam3Binding")->Content)
        ->SetExternalText(FireKey);
}
