// main_gun.h -- AEMainGun
#ifndef CAMPAIGN_GAME_OBJECTS_MAIN_GUN_H
#define CAMPAIGN_GAME_OBJECTS_MAIN_GUN_H

#include "two_handed_weapon.h"
#include "../player/echelon_player_controller.h"
#include "../event_names.h"

class UClass;
class AEScopeAttachment;
class AEForegripAttach;
class AELauncherAttach;
class AEReflexSightAttach;
class AEShotgunAttach;
class AESniperAttach;
class AEWeaponAttachment;
class UStaticMesh;

enum eMode {
    MODE_Standard,
    MODE_Launcher,
    MODE_Sniper,
    MODE_Shotgun,
    MODE_None,
};

// Echelon.EMainGun.sModeInfo: 0x8 bytes
struct FsModeInfo {
    UStaticMesh *ScopeMesh;
    UStaticMesh *GripMesh;
};

// Echelon.EMainGun: 0x574 bytes, 191 virtual functions
class AEMainGun : public AETwoHandedWeapon {
public:
    TArrayNoInit<FsModeInfo> ModeInfos;
    BYTE ActiveMode;  // eMode
    BYTE SecondaryMode;  // eMode
    BYTE SwitchingPart;  // eSwitchAttachPart
    AEWeaponAttachment *Scope;
    AEWeaponAttachment *Grip;
    AEWeaponAttachment *Stock;
    AEWeaponAttachment *ActiveAttach;
    AEWeaponAttachment *SecondaryAttach;
    AEReflexSightAttach *DefaultScope;
    AEForegripAttach *ForeGrip;
    AELauncherAttach *Launcher;
    AESniperAttach *Sniper;
    AEShotgunAttach *ShotGun;

    virtual ~AEMainGun() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual FVector GetFireEnd();
    virtual FVector GetFireDirection(const FVector &shotDir);
    virtual void AltFireWeapon();
    virtual void AltFireRecoil();
    virtual void AddAmmo(eBulletType bulletType, INT nbClip = 0, INT nbAmmo = 0);
    virtual void RemoveAmmo(eBulletType bulletType, INT nbClip = 0, INT nbAmmo = 0);
    virtual void DefaultAmmo(eBulletType bulletType);
    virtual void TransitionCallback(const ePawnTransition &eTransition, const UBOOL &bStart);
    virtual bool GetSecondaryAmmo(INT &iCurrentPackAmmo, INT &iTotalAmmo);

    void SetAccuracy();
    void ApplyAttach();
    AEWeaponAttachment *GiveAttach(UClass *c);
    void CreateAttachment(UBOOL bForegrip, UBOOL bLauncher, UBOOL bSniper, UBOOL bShotgun);
    void DestroyAttachment(UBOOL bForegrip, UBOOL bLauncher, UBOOL bSniper, UBOOL bShotgun);
    void SwitchAttachment();
    UBOOL SwitchPart(eSwitchAttachPart part);
    void SetStock(UBOOL bExtract);
    bool CanSwitchAttach();

    // Functions that scripts call.
    void execStepSwitch(FFrame &Stack, void *const Result);
    void execSwitchPart(FFrame &Stack, void *const Result);
    void execSwitchAttachment(FFrame &Stack, void *const Result);
    void execSetAccuracy(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    UBOOL eventIsInScopeMode(FRotator &ViewRotation)
    {
        struct {
            FRotator ViewRotation;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.ViewRotation = ViewRotation;
        ProcessEvent(FindFunctionChecked(ECHELON_IsInScopeMode), &Parms);
        ViewRotation = Parms.ViewRotation;
        return Parms.ReturnValue;
    }
    AEScopeAttachment *eventGetScope()
    {
        struct {
            AEScopeAttachment *ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetScope), &Parms);
        return Parms.ReturnValue;
    }
    FLOAT eventGetZoom()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetZoom), &Parms);
        return Parms.ReturnValue;
    }
    FLOAT eventGetCurrentZoomLevel()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetCurrentZoomLevel), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(AEMainGun, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_MAIN_GUN_H
