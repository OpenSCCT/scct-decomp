// versus_sbase_damage_hud_calls_link.cpp -- what a damage effect calls
//
// Link context, not a unit: it gives the calls the register conventions retail uses. The two ASHud
// methods are recorded from versus_sbase_hud_effects.cpp; ASHud::AddVisualSfx is left out here
// because the link would inline it.
#include "versus_sbase_damage_hud.h"

enum { SPAWNOFFENSE = 0, SPAWNDEFENSE = 1 };

// ASHud::SetHudPerturbationLength (recorded elsewhere)
void ASHud::SetHudPerturbationLength(FLOAT Length)
{
    P = (ASBasePawn *)PlayerOwner->ViewTarget;
    if (P && P->SPawnType == SPAWNDEFENSE) {
        if (!bPerturbation) {
            HudPerturbationLength = Length;
            TimetobeginPerturb = Level->TimeSeconds;
            bPerturbation = 1;
        } else {
            HudPerturbationLength = Level->TimeSeconds - TimetobeginPerturb + Length;
        }
    }
}

// ASHud::SetHudProjection (recorded elsewhere)
void ASHud::SetHudProjection(INT Splash, INT SnowToStay, INT Clean)
{
    if (P->SPawnType == SPAWNDEFENSE) {
        TimeToSplash = Splash;
        TimeSnowToStay = SnowToStay;
        TimeToClean = Clean;
        if (TimeBeginProj)
            TimeBeginProj = Level->TimeSeconds;
        if (bNeigeDisp) {
            TimeBeginClean = 0;
            Disparition = 0;
            TimeStopProj = Level->TimeSeconds;
        } else {
            bProjection = 1;
        }
    }
}

// FAKEMATCH: the original is ASGoggle::eventSwitchMode, 0x1b27d0, which sends the script event
// SwitchMode. This body only keeps its register convention.
__declspec(noinline) void ASGoggle::eventSwitchMode(FLOAT NewMode)
{
    FLOAT Parms = NewMode;
    ProcessEvent(FindFunctionChecked(Name, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_DamageHudCalls(ASHud *Hud, ASHud *Other)
{
    Hud->SetHudPerturbationLength(1.0f);
    Other->SetHudPerturbationLength(2.0f);
    Hud->SetHudProjection(1, 2, 3);
    Other->SetHudProjection(3, 2, 1);
}
