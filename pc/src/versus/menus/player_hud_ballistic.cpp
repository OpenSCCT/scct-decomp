// player_hud_ballistic.cpp -- the frame of the aiming marks
#include "hud_page_actors.h"
#include "player_hud_classes.h"

// MgmArea::SetFrame
inline void MgmArea::SetFrame(INT Frame, bool bUpdate)
{
    SetTime(Frame * MillisecondsPerFrame * 0.001f, bUpdate);
}

// MgmPlayerHud::UpdateBallistic
void MgmPlayerHud::UpdateBallistic()
{
    if (Hud->BallisticValue <= 0.0f) {
        if (Ballistic->Visible) {
            Ballistic->SetVisible(0, 1);
            BallisticState = 0.0f;
        }
        return;
    }
    if (!Ballistic->Visible)
        Ballistic->SetVisible(1, 1);
    if (Hud->BallisticValue < 1.0) {
        Ballistic->SetFrame(INT(Hud->BallisticValue * 10.0f), 1);
        Ballistic->SetPlaying(0);
    } else if (BallisticState != Hud->BallisticValue) {
        BallisticState = Hud->BallisticValue;
        Ballistic->SetFrame(10, 1);
        Ballistic->SetPlaying(1);
    }
}
