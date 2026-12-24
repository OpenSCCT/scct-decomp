// exit_interaction.h -- AEExitInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_EXIT_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_EXIT_INTERACTION_H

#include "interact_object.h"

// Echelon.EExitInteraction: 0x2c8 bytes, 175 virtual functions
class AEExitInteraction : public AEInteractObject {
public:

    virtual ~AEExitInteraction() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEExitInteraction, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_EXIT_INTERACTION_H
