// weapon_attachment.h -- AEWeaponAttachment
#ifndef CAMPAIGN_GAME_OBJECTS_WEAPON_ATTACHMENT_H
#define CAMPAIGN_GAME_OBJECTS_WEAPON_ATTACHMENT_H

#include "gameplay_object.h"
#include "../player/echelon_player_controller.h"
#include "../event_names.h"

class AEScopeAttachment;
class AEWeapon;
class UStaticMesh;

// Echelon.EWeaponAttachment: 0x41c bytes, 184 virtual functions
class AEWeaponAttachment : public AEGameplayObject {
public:
    AEWeapon *Weapon;
    UStaticMesh *AttachMesh;
    FVector AttachOffset;
    FStringNoInit AttachName;

    virtual ~AEWeaponAttachment() { ConditionalDestroy(); }

    // New virtual functions, with their slots.
    virtual UBOOL GetFireEnd(FVector &fireEnd);  // 180
    virtual void AltFire();  // 181
    virtual void StepReload(eReloadStep eStep) {}  // 182
    virtual UBOOL AdjustAccuracy(FLOAT &base, FLOAT &movementMod, FLOAT &returnMod);  // 183

    // Functions that scripts call.
    void execStepReload(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventFireEffect()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_FireEffect), 0);
    }
    void eventAdjustScope(AEScopeAttachment *Scope)
    {
        struct {
            AEScopeAttachment *Scope;
        } Parms;
        Parms.Scope = Scope;
        ProcessEvent(FindFunctionChecked(ECHELON_AdjustScope), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEWeaponAttachment, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_WEAPON_ATTACHMENT_H
