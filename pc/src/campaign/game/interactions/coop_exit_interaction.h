// coop_exit_interaction.h -- AECoopExitInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_EXIT_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_EXIT_INTERACTION_H

#include "exit_interaction.h"

// Echelon.ECoopExitInteraction: 0x2cc bytes, 175 virtual functions
class AECoopExitInteraction : public AEExitInteraction {
public:
    FName JumpLabel;

    virtual ~AECoopExitInteraction() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AECoopExitInteraction, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_EXIT_INTERACTION_H
