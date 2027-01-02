// coop_teammate_shoulders.h -- AECoopTeammateShoulders
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_TEAMMATE_SHOULDERS_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_TEAMMATE_SHOULDERS_H

#include "coop_interact_object.h"

class APlayerController;

// Echelon.ECoopTeammateShoulders: 0x2f4 bytes, 176 virtual functions
class AECoopTeammateShoulders : public AECoopInteractObject {
public:
    TArrayNoInit<FIEPCInfo> Instigators;

    virtual ~AECoopTeammateShoulders() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);

    DECLARE_LAZY_CLASS_IN(AECoopTeammateShoulders, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_TEAMMATE_SHOULDERS_H
