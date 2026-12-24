// global_interaction_manager.h -- UGlobalInteractionManager, which starts and ends interactions for every player
#ifndef CAMPAIGN_GAME_INTERACTIONS_GLOBAL_INTERACTION_MANAGER_H
#define CAMPAIGN_GAME_INTERACTIONS_GLOBAL_INTERACTION_MANAGER_H

#include "interact_object.h"
#include "interaction_manager.h"

// Engine.GlobalInteractionManager. Its members are still open.
class UGlobalInteractionManager : public UObject {
public:
    void InitInteract(UEInteractionManager *Manager, AEInteractObject *Object);         // 0x9ea60
    void PostInteract(UEInteractionManager *Manager, AEInteractObject *Object);         // 0x9ddb0
};

#endif // CAMPAIGN_GAME_INTERACTIONS_GLOBAL_INTERACTION_MANAGER_H
