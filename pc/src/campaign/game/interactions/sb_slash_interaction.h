// sb_slash_interaction.h -- AESBSlashInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_SB_SLASH_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_SB_SLASH_INTERACTION_H

#include "interact_object.h"

class AActor;
class AESoftBodyActor;

// Echelon.ESBSlashInteraction: 0x2cc bytes, 175 virtual functions
class AESBSlashInteraction : public AEInteractObject {
public:
    AESoftBodyActor *ToBeSlashed;

    virtual ~AESBSlashInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);

    DECLARE_LAZY_CLASS_IN(AESBSlashInteraction, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_SB_SLASH_INTERACTION_H
