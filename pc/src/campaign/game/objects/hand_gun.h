// hand_gun.h -- AEHandGun
#ifndef CAMPAIGN_GAME_OBJECTS_HAND_GUN_H
#define CAMPAIGN_GAME_OBJECTS_HAND_GUN_H

#include "one_handed_weapon.h"

class AEGameplayObject;
class AEWeaponAttachment;
class UMaterial;
class UStaticMesh;

// Echelon.EHandGun: 0x57c bytes, 191 virtual functions
class AEHandGun : public AEOneHandedWeapon {
public:
    AEWeaponAttachment *Slider;
    UStaticMesh *SliderMesh;
    AEWeaponAttachment *LightGlow;
    UStaticMesh *LightGlowMesh;
    UMaterial *LightGlowGreen;
    DWORD bOCPMode : 1;
    FLOAT fBatteryLife;
    FLOAT fOCPChargeTime;
    FLOAT fOCPDistance;
    AEWeaponAttachment *Jammer;
    UStaticMesh *JammerMesh;
    AEGameplayObject *JammerTarget;
    FLOAT fJamChargeTime;
    FLOAT fJamDistance;
    FLOAT fJamUseTime;
    DWORD bJamming : 1;

    virtual ~AEHandGun() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void AltFireWeapon();
    virtual void TransitionCallback(const ePawnTransition &eTransition, const UBOOL &bStart);

    void ProcessTarget(UBOOL bTraceTarget, UBOOL bJustPressed = 0);

    DECLARE_LAZY_CLASS_IN(AEHandGun, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_HAND_GUN_H
