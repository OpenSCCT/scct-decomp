// gameplay_coll.h -- AEGameplayColl
#ifndef CAMPAIGN_GAME_OBJECTS_GAMEPLAY_COLL_H
#define CAMPAIGN_GAME_OBJECTS_GAMEPLAY_COLL_H

#include "../../actor/actor.h"

// Engine.EGameplayColl: 0x2b4 bytes, 166 virtual functions
class AEGameplayColl : public AActor {
public:

    virtual ~AEGameplayColl() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEGameplayColl, L"Engine")
};

#endif // CAMPAIGN_GAME_OBJECTS_GAMEPLAY_COLL_H
