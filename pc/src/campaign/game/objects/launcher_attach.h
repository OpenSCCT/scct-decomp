// launcher_attach.h -- AELauncherAttach
#ifndef CAMPAIGN_GAME_OBJECTS_LAUNCHER_ATTACH_H
#define CAMPAIGN_GAME_OBJECTS_LAUNCHER_ATTACH_H

#include "weapon_attachment.h"

class AESecondaryAmmo;
class USound;

// Echelon.ELauncherAttach: 0x434 bytes, 184 virtual functions
class AELauncherAttach : public AEWeaponAttachment {
public:
    AESecondaryAmmo *SecondaryAmmo;
    DWORD bReady : 1;
    USound *SoundReload[3];
    BYTE ReloadStep;  // eReloadStep

    virtual ~AELauncherAttach() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void AltFire();
    virtual void StepReload(eReloadStep eStep);

    DECLARE_LAZY_CLASS_IN(AELauncherAttach, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_LAUNCHER_ATTACH_H
