// versus_sbase_damage_hud.cpp -- what a player sees and hears when he is hurt
#include "versus_sbase_damage_hud.h"

enum { REN_Vision36 = 36, REN_Vision37 = 37, REN_Vision38 = 38 };   // names invented

// ASPlayerController::ClientDamageHudEffect: an extinguisher's spray (7) changes the goggles' mode
// when a vision is on and splashes the visor. A flash grenade (8) blinds a player who uses none of
// the three visions, with a whistle. Damage 12 does nothing here. Any other damage disturbs the
// display.
void ASPlayerControllerDamageHud::ClientDamageHudEffect(INT DamageType)
{
    ASHud *Hud = (ASHud *)myHUD;
    if (!Hud)
        return;
    switch (DamageType) {
    case 7:
        if (Goggle->CurrentMode == REN_Vision37)
            Goggle->eventSwitchMode(1.0f);
        else if (Goggle->CurrentMode == REN_Vision38)
            Goggle->eventSwitchMode(2.0f);
        Hud->SetHudProjection(1, 5, 10);
        break;
    case 8:
        if (Goggle->CurrentMode == REN_Vision36
            || Goggle->CurrentMode == REN_Vision37
            || Goggle->CurrentMode == REN_Vision38)
            return;
        bCaptureRemanence = 1;
        if (XLevel->Engine->Audio)
            XLevel->Engine->Audio->PlaySound(this, 1, Snd_FlashBangSiffle, Location, 1.0f, 100.0f,
                                             1.0f, 0, 0, 0, -1);
        Hud->AddVisualSfx(6, 1.0f, 0.0f, 8.0f, 1, 0.0f, 0.0f, 0);
        break;
    case 12:
        break;
    default:
        if (Pawn) {
            Hud->SetHudPerturbationLength(1.5f);
            if (Pawn->IsA(ASPawnAttaque::StaticClass()))
                Hud->AddVisualSfx(4, 120.0f, 0.0f, 0.5f, 1, 0.0f, 0.0f, 0);
        }
        break;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_DamageHud(ASPlayerControllerDamageHud **Players, INT DamageType)
{
    Players[0]->ClientDamageHudEffect(DamageType);
    Players[1]->ClientDamageHudEffect(8);
}
