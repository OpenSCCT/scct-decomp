// weapon.h -- AEWeapon
#ifndef CAMPAIGN_GAME_OBJECTS_WEAPON_H
#define CAMPAIGN_GAME_OBJECTS_WEAPON_H

#include "inventory_item.h"
#include "../player/echelon_player_controller.h"
#include "../event_names.h"

class UClass;
class AActor;
class AEMuzzleFlash;
class AEWeaponAttachment;
class AEmitter;
class APawn;
class UMaterial;
class USound;
class UStaticMesh;

// Echelon.EWeapon.sBulletInfo: 0xc bytes
struct FsBulletInfo {
    BYTE DType;  // EDamageType
    INT Damage;
    INT Impulse;
};

// Echelon.EWeapon: 0x53c bytes, 191 virtual functions
class AEWeapon : public AEInventoryItem {
public:
    TArrayNoInit<FsBulletInfo> BulletInfos;
    FstAmmoPool AmmoPool;
    FLOAT RateOfFire;
    INT FireNoiseLevel;
    FVector LastHitLocation;
    USound *FireSingleShotSound;
    USound *FireAutomaticSound;
    USound *FireAutomaticEndSound;
    USound *ReloadSound;
    USound *EmptySound;
    USound *WhistleSound;
    USound *AltFireSound;
    USound *ClickSound;
    USound *BackupSound;
    UMaterial *BulletMaterial;
    BYTE eROFMode;  // eRateOfFireMode
    INT BulletsToFire;
    INT ShootingRange;
    AEMuzzleFlash *MuzzleFlash;
    FVector MuzzleOffset;
    UStaticMesh *MuzzleMesh;
    UClass *FireEffect;  // class<Engine.Emitter>
    AEmitter *FireEffectInstance;
    AEWeaponAttachment *Magazine;
    UStaticMesh *MagazineMesh;
    FVector MagazineOffset;
    DWORD InTargetingMode : 1;
    DWORD bUseAttachHandIK : 1;
    FName AttachTag;
    FName AttachTagSwitch;
    FName AttachAwayTag;
    FName AttachDATag;
    FName MagazineTag;
    FName MagazineTagSwitch;
    FVector AttachTransitionRelPos;
    FRotator AttachTransitionRelRot;
    FVector AttachHandIKRelPos;
    FRotator AttachHandIKRelRot;
    FLOAT RecoilStrength;
    FLOAT RecoilAngle;
    FLOAT RecoilStartAlpha;
    FLOAT RecoilFadeIn;
    FLOAT RecoilFadeOut;
    DWORD UseAccuracy : 1;
    FLOAT AccuracyMovementModifier;
    FLOAT AccuracyReturnModifier;
    FLOAT AccuracyBase;
    FLOAT AccuracyDesired;
    FLOAT Accuracy;
    FLOAT RealAccuracy;
    DWORD bJustFired : 1;
    DWORD bOnlyAuto : 1;
    DWORD bOnlySingle : 1;
    DWORD PlayEmptySound : 1;
    DWORD PlayClickSound : 1;

    virtual ~AEWeapon() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();

    // New virtual functions, with their slots.
    virtual FVector GetFireStart();  // 180
    virtual FVector GetFireEnd();  // 181
    virtual FVector GetFireDirection(const FVector &shotDir);  // 182
    virtual void AltFireWeapon();  // 183
    virtual void AltFireRecoil() {}  // 184
    virtual void AddAmmo(eBulletType bulletType, INT nbClip = 0, INT nbAmmo = 0);  // 185
    virtual void RemoveAmmo(eBulletType bulletType, INT nbClip = 0, INT nbAmmo = 0);  // 186
    virtual void DefaultAmmo(eBulletType bulletType);  // 187
    virtual void TransitionCallback(const ePawnTransition &eTransition,
        const UBOOL &bStart);  // 188
    virtual bool GetPrimaryAmmo(INT &iCurrentClipAmmo, INT &iTotalAmmo);  // 189
    virtual bool GetSecondaryAmmo(INT &iCurrentPackAmmo, INT &iTotalAmmo) { return false; }  // 190

    void RefreshMuzzleFlash();
    void SpawnWallHit(const AActor *hitActor, const FVector &hitLocation, const FVector &hitNormal,
        const FVector &hitDir, UMaterial *material, UBOOL bSlient = 0);
    void TraceOneShot(APawn *instigator, FVector endTrace, FVector startTrace,
        FsBulletInfo bulletInfo, INT recursionLevel);

    // Functions that scripts call.
    void execAddAmmo(FFrame &Stack, void *const Result);
    void execTransitionCallback(FFrame &Stack, void *const Result);
    void execFireWeapon(FFrame &Stack, void *const Result);
    void execAltFireWeapon(FFrame &Stack, void *const Result);
    void execReloadAmmo(FFrame &Stack, void *const Result);
    void execRefreshMuzzleFlash(FFrame &Stack, void *const Result);
    void execFireEffectsNecessary(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventFire()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_Fire), 0);
    }
    UBOOL eventIsROFModeAvailable(BYTE rof)
    {
        struct {
            BYTE rof;
            UBOOL ReturnValue;
        } Parms;
        Parms.rof = rof;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsROFModeAvailable), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventReloadAttach()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_ReloadAttach), &Parms);
        return Parms.ReturnValue;
    }
    void eventResetAttachment(AEWeaponAttachment *Attachment, FVector AttachmentOffset)
    {
        struct {
            AEWeaponAttachment *Attachment;
            FVector AttachmentOffset;
        } Parms;
        Parms.Attachment = Attachment;
        Parms.AttachmentOffset = AttachmentOffset;
        ProcessEvent(FindFunctionChecked(ECHELON_ResetAttachment), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEWeapon, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_WEAPON_H
