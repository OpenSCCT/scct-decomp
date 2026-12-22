// versus_sbase_hud_attacker.cpp -- ASHud::execHudAtt, which draws what the attacking side's vision
// shows of the objectives
#include "versus_sbase_hud_layout.h"

// ASHud::HudAtt: what execHudAtt runs, in line there; name taken from it
inline void ASHud::HudAtt(UCanvas *Canvas)
{
    if (LockedObjective && !LockedObjective->bActive && !LockedObjective->bLocked)
        LockedObjective = 0;
    UnkFunc_10afb090(Canvas);
    UnkFunc_10af8c00(Canvas, 1);
}

// ASHud::execHudAtt
void ASHud::execHudAtt(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;

    if (EnhancedRealityLevel)
        HudAtt(Canvas);
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_HudAttacker() { RegisterNative((Native)&ASHud::execHudAtt); }
