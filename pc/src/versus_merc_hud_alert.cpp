#include "versus_build.h"
#include "versus_arrays.h"
#include "versus_player_hud_classes.h"

void MercHud::SetAlertVisible(BYTE Visible)
{
    if (Visible) {
        if (!MessageAlert->Visible) {
            MessageAlert->SetVisible(1, 1);
            MessageAlert->SetTime(0.0f, 1);
            MessageAlert->SetPlaying(1);
        }
    } else if (MessageAlert->Visible) {
        MessageAlert->SetVisible(0, 1);
    }
}
