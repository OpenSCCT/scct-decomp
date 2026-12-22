// versus_hud_spy_binocular_update.cpp -- the frame update and the close of the spy binoculars
#include "versus_hud_page_screens.h"

// SpyBinocularHudPage::UpdateScreen
bool SpyBinocularHudPage::UpdateScreen(INT Message, INT Argument)
{
    INT Level = INT(Controller->fBinocularVisionFOV * 0.1f);
    if (Level != ZoomLevel) {
        if (Level == 1) {
            ZoomValue->SetExternalText(ZoomLabels[0]);
            ZoomInside->SetPosition(Right);
        } else if (Level == 2) {
            ZoomValue->SetExternalText(ZoomLabels[1]);
            ZoomInside->SetPosition(Center);
        } else {
            ZoomValue->SetExternalText(ZoomLabels[2]);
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
