// foregrip_attach.h -- AEForegripAttach
#ifndef CAMPAIGN_GAME_OBJECTS_FOREGRIP_ATTACH_H
#define CAMPAIGN_GAME_OBJECTS_FOREGRIP_ATTACH_H

#include "weapon_attachment.h"

// Echelon.EForegripAttach: 0x41c bytes, 184 virtual functions
class AEForegripAttach : public AEWeaponAttachment {
public:

    virtual ~AEForegripAttach() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void AltFire();
    virtual UBOOL AdjustAccuracy(FLOAT &base, FLOAT &movementMod, FLOAT &returnMod);

    DECLARE_LAZY_CLASS_IN(AEForegripAttach, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_FOREGRIP_ATTACH_H
