// objective_interaction.h -- AEObjectiveInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_OBJECTIVE_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_OBJECTIVE_INTERACTION_H

#include "interact_object.h"

class AController;

// Echelon.EObjectiveInteraction: 0x2d0 bytes, 175 virtual functions
class AEObjectiveInteraction : public AEInteractObject {
public:
    FName PatternID;
    FName JumpLabel;

    virtual ~AEObjectiveInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostInteract(AController *instigator);

    DECLARE_LAZY_CLASS_IN(AEObjectiveInteraction, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_OBJECTIVE_INTERACTION_H
