// shotgun_attach.h -- AEShotgunAttach
#ifndef CAMPAIGN_GAME_OBJECTS_SHOTGUN_ATTACH_H
#define CAMPAIGN_GAME_OBJECTS_SHOTGUN_ATTACH_H

#include "weapon_attachment.h"

class AEMuzzleFlash;
class USound;

// Echelon.EShotgunAttach: 0x44c bytes, 184 virtual functions
class AEShotgunAttach : public AEWeaponAttachment {
public:
    FstAmmoPool AmmoPool;
    INT NbFrags;
    INT SpreadDegree;
    INT SpreadDistance;
    USound *SoundReload[3];
    AEMuzzleFlash *MuzzleFlash;
    BYTE ReloadStep;  // eReloadStep

    virtual ~AEShotgunAttach() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void AltFire();
    virtual void StepReload(eReloadStep eStep);

    DECLARE_LAZY_CLASS_IN(AEShotgunAttach, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_SHOTGUN_ATTACH_H
