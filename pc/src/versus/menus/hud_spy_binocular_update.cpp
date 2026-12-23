// hud_spy_binocular_update.cpp -- the frame update and the close of the spy binoculars
#include "hud_page_actors.h"
#include "mgm_device_pages.h"
#include "../magma/files.h"
#include "../magma/children.h"
#include "../magma/contents.h"

// SpyBinocularHudPage::OnTick
bool SpyBinocularHudPage::OnTick(MgmPage *Shown, FLOAT DeltaSeconds)
{
    INT Level = INT(Controller->fBinocularVisionFOV * 0.1f);
    if (Level != ZoomLevel) {
        if (Level == 1) {
            ZoomValue->SetText(ZoomLabels[0]);
            ZoomInside->SetPosition(Right);
        } else if (Level == 2) {
            ZoomValue->SetText(ZoomLabels[1]);
            ZoomInside->SetPosition(Center);
        } else {
            ZoomValue->SetText(ZoomLabels[2]);
            ZoomInside->SetPosition(Left);
        }
        ZoomLevel = Level;
    }
    UpdateSpeak();
    if (PlayerProfile && PlayerProfile->bKeyboardConfigHasChanged && Page->Visible) {
        RefreshKeyBindings();
        PlayerProfile->bKeyboardConfigHasChanged = 0;
    }
    return false;
}

// SpyBinocularHudPage::CloseScreen
void SpyBinocularHudPage::CloseScreen()
{
    ZoomInside->SetPosition(Center);
    MgmHudPage::CloseScreen();
}
