// versus_sbase_hud_switch.cpp -- turning parts of the HUD on and off
#include "versus_sbase_hud_drawing_layout.h"

// ASHud::SwitchHudPart (name invented): the orders 1 to 5 hide a part of the HUD, 6 to 10 bring it
// back
void ASHud::SwitchHudPart(INT Order)
{
    switch (Order) {
        case 10:
            bShutDown = 0;
            bReticuleOff = 0;
            break;
        case 9:
            bTimeOff = 0;
            break;
        case 8:
            if (bGadgetOff) {
                TimeToUnShutGadget = Level->TimeSeconds;
                bGadgetOff = 0;
            }
            break;
        case 7:
            if (bLifeOff) {
                TimeToUnShutLife = Level->TimeSeconds;
                bLifeOff = 0;
            }
            break;
        case 6:
            if (bAMMOOff)
                eventStopHudShutDown();
            bAMMOOff = 0;
            bROFOff = 0;
            break;
        case 5:
            bAMMOOff = 1;
            bROFOff = 1;
            break;
        case 4:
            if (!bLifeOff) {
                TimeToShutLife = Level->TimeSeconds;
                bLifeOff = 1;
            }
            break;
        case 3:
            if (!bGadgetOff) {
                TimeToShutGadget = Level->TimeSeconds;
                bGadgetOff = 1;
            }
            break;
        case 2:
            bTimeOff = 1;
            break;
        case 1:
            bReticuleOff = 1;
            break;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_HudSwitch(ASHud *Hud, INT Order)
{
    Hud->SwitchHudPart(Order);
    Hud[1].SwitchHudPart(Order + 1);
}
