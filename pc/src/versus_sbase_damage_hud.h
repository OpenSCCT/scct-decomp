// versus_sbase_damage_hud.h -- the damage effect a player controller shows on its own screen
#ifndef VERSUS_SBASE_DAMAGE_HUD_H
#define VERSUS_SBASE_DAMAGE_HUD_H

#include "versus_sbase_effect_projectiles.h"

// SBase.SGoggle: 0x33c bytes
class ASGoggle : public AActor {
public:
    void eventSwitchMode(FLOAT NewMode);

    ASPlayerController *SPC;
    class ASMotionTrackingVision *MotionTrackingVision;
    FString EMFOn;
    FString EMFOff;
    FString MTOn;
    FString MTOff;
    INT CurrentMode;
    INT SaveMode;
    BITFIELD bTorcheOn : 1;
    BITFIELD bNoThermalAvailable : 1;
};
typedef char SizeOfASGoggle[sizeof(ASGoggle) == 0x33c ? 1 : -1];

// FAKEMATCH: the original is ASPlayerController itself, whose shared layout does not declare this
// method, 0x1b0990. The script native ClientDamageHudEffect calls it and gives it its name here.
class ASPlayerControllerDamageHud : public ASPlayerController {
public:
    void ClientDamageHudEffect(INT DamageType);
};

#endif
