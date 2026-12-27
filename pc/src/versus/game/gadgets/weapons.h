// weapons.h -- the weapons of both teams
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// UpdateLaser, GetDamage.
#ifndef VERSUS_GAME_GADGETS_WEAPONS_H
#define VERSUS_GAME_GADGETS_WEAPONS_H

#include "../../actor/inventory.h"
#include "../../core/string_no_init.h"

class AController;
class ASBasePawn;
class ASLaserBeam;
class ASWeaponDefenseDummy;

// SBase.SWeapon, 0x37c bytes
class ASWeapon : public AInventory {
public:
    virtual ~ASWeapon();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT Ammo;
    INT MaxAmmo;
    INT PercentDamageRefillable;
    INT BaseDamage;
    INT BaseMomentum;
    INT ShootingRange;
    INT WeaponJump;
    BYTE MyDamageType;
    USound *FireSingleShotSound;
    USound *ReloadSound;
    USound *EmptySound;
    USound *BulletSound;
    AController *Controller;
    FLOAT MaxDispersion;
    FLOAT MinDispersion;
    FLOAT DispersionActuelle;
    ASBasePawn *SBPawn;
};

// SBase.SWeaponAttaque, 0x3b0 bytes
class ASWeaponAttaque : public ASWeapon {
public:
    virtual ~ASWeaponAttaque();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void UpdateLaser();

    // Events: each calls the script function of its name.
    void eventEventServerSound(USound *MySound, BYTE Slot, INT Radius);

    // Functions that scripts call.
    void execTickSWeaponAttaque(FFrame &Stack, void *const Result);

    FLOAT ReloadTime;
    FLOAT RateOfFire;
    FLOAT LastShot;
    FVector FirstPersonRelativeOffset;
    INT OldWeaponLoaded;
    INT MuzzleCount;
    INT MyMuzzleCount;
    BITFIELD bLaserOn : 1;
    BITFIELD bLaserShouldBeOn : 1;
    AProjector *LaserProjector;
    ASLaserBeam *LaserBeam;
    USound *SndLaserOn;
};

// SBase.SWeaponDefense, 0x438 bytes
class ASWeaponDefense : public ASWeapon {
public:
    virtual ~ASWeaponDefense();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventEventLocalMessage(const FString &Message, FLOAT Time, BYTE prio);

    // Functions that scripts call.
    void execGetAccuracy(FFrame &Stack, void *const Result);
    void execNativeTickSWeaponDefense(FFrame &Stack, void *const Result);

    FName PreviousState;
    FName AFirstShooSt;
    FName AFirstReloSt;
    FName AFirstReloGrenSt;
    FRotator AccurateRotation;
    FVector FirstPersonRelativeOffset;
    ASWeaponDefenseDummy *Dummy;
    UClass *DummyClass;
    UClass *MuzzleGeneriqueClass;
    UClass *MuzzleCanonClass;
    UClass *MuzzleDouilleClass;
    USound *SwitchROFSound;
    FStringNoInit TextEmpty;
    FStringNoInit TextReload;
    FStringNoInit TextReloading;
    FLOAT RateOfFire;
    FLOAT PourcBTSingle;
    FLOAT PourcBTBurst;
    FLOAT PourcBTFullAuto;
    FLOAT TimeAccReset;
    FLOAT ValeurReculVer;
    FLOAT ValeurReculHor;
    FLOAT CMax;
    FLOAT CoefCaC;
    FLOAT CoefMed;
    FLOAT CoefMin;
    FLOAT DistCac;
    FLOAT DistMed;
    FLOAT DistLoin;
    INT BulletsToFire;
    INT BulletInARow;
    INT oldBulletInARow;
    INT ClipAmmo;
    INT ClipMaxAmmo;
    INT MinimumAmmoFlashReticule;
    BYTE ROFMode;
    BYTE PreviousROFMode;
    BITFIELD bDrawWeapon : 1;
    BITFIELD bDrawReticule : 1;
    BITFIELD bCanSnipe : 1;
    FLOAT GetAccuracy();
};

// SBase.SWeaponDefense_Shotgun, 0x444 bytes
class ASWeaponDefense_Shotgun : public ASWeaponDefense {
public:
    virtual ~ASWeaponDefense_Shotgun();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DWORD GetDamage(FLOAT Distance);

    // Functions that scripts call.
    void execTraceFire(FFrame &Stack, void *const Result);

    FLOAT DemiAngleDispersion;
    FLOAT DemiAngleDispersion_Coeff;
    BYTE iNbAmmoToReload;
    FVector GetMuzzleLocation();                      // name invented
};

// SBase.SWeaponDefense_Uzi, 0x43c bytes
class ASWeaponDefense_Uzi : public ASWeaponDefense {
public:
    virtual ~ASWeaponDefense_Uzi();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FName AFirstShootStLoop;
};

// SBase.SWeaponDefenseDummy, 0x318 bytes
class ASWeaponDefenseDummy : public AActor {
public:
    virtual ~ASWeaponDefenseDummy();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT MuzzleCount;
    INT MyMuzzleCount;
    FVector MuzzleLoc;
    UClass *MuzzleClass;
    FName MuzzleBone;
    INT iState;
};

// SBase.SWeaponDefenseDummy_Shotgun, 0x324 bytes
class ASWeaponDefenseDummy_Shotgun : public ASWeaponDefenseDummy {
public:
    virtual ~ASWeaponDefenseDummy_Shotgun();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT MinProjDistance;
    INT MaxProjDistance;
    INT LocalMinDistanceCheck;
};

// SBase.SWeaponDefenseDummy_Uzi, 0x318 bytes
class ASWeaponDefenseDummy_Uzi : public ASWeaponDefenseDummy {
public:
    virtual ~ASWeaponDefenseDummy_Uzi();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#endif
