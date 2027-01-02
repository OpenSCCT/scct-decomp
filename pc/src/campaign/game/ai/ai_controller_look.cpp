// ai_controller_look.cpp -- where AEAIController looks while nothing catches its eye
#include "ai_controller_action_views.h"

// AEAIController::UpdateFocus (0x2b4310) -- keeps the last place to look at while it is good and chooses another one
// otherwise. The name is invented.
void AEAIControllerView::UpdateFocus(UBOOL bMayUseGun)
{
    if (!bListFilled)
        CollectFocusPoints();
    if (PrevStrictFocus != GDefaultVector && !bFocusNoisy && IsFocusValid()) {
        StrictFocus = PrevStrictFocus;
    } else if (!ChooseFocusPoint(StrictFocus, 0) && StrictFocus == GDefaultVector) {
        LookAhead(StrictFocus);
    }
    if (bMayUseGun)
        EPawn->bGunUp = EPawn->CurrentWeapon && EPawn->HandItem ? bFocusWithGun : 0;
    else
        EPawn->bGunUp = 0;
    PrevStrictFocus = StrictFocus;
    if (StrictFocus != GDefaultVector)
        m_bLookAtActive = 1;
    else
        m_bLookAtActive = 0;
}
