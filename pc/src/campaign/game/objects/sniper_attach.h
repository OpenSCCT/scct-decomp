// sniper_attach.h -- AESniperAttach
#ifndef CAMPAIGN_GAME_OBJECTS_SNIPER_ATTACH_H
#define CAMPAIGN_GAME_OBJECTS_SNIPER_ATTACH_H

#include "scope_attachment.h"

class AEMuzzleFlash;
class USound;

// Echelon.ESniperAttach: 0x478 bytes, 186 virtual functions
class AESniperAttach : public AEScopeAttachment {
public:
    FstAmmoPool AmmoPool;
    AEMuzzleFlash *MuzzleFlash;
    USound *SoundReload[3];
    BYTE ReloadStep;  // eReloadStep

    virtual ~AESniperAttach() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void AltFire();
    virtual void StepReload(eReloadStep eStep);

    DECLARE_LAZY_CLASS_IN(AESniperAttach, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_SNIPER_ATTACH_H
