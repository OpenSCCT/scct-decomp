// coop_share_equipment.h -- AECoopShareEquipment
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_SHARE_EQUIPMENT_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_SHARE_EQUIPMENT_H

#include "coop_interact_object.h"

class AController;
class AEInventoryItem;
class APlayerController;

// Echelon.ECoopShareEquipment: 0x2ec bytes, 176 virtual functions
class AECoopShareEquipment : public AECoopInteractObject {
public:
    AEInventoryItem *ItemToShare;

    virtual ~AECoopShareEquipment() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual UBOOL IsValidCoopInteraction();

    AEInventoryItem *GetItemToShare();

    DECLARE_LAZY_CLASS_IN(AECoopShareEquipment, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_SHARE_EQUIPMENT_H
