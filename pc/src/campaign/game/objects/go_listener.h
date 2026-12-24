// go_listener.h -- AEGOListener
#ifndef CAMPAIGN_GAME_OBJECTS_GO_LISTENER_H
#define CAMPAIGN_GAME_OBJECTS_GO_LISTENER_H

#include "../../actor/actor.h"

class AEGameplayObject;

enum eListenerMomentumSource {
    GLMS_Real,
    GLMS_Actor,
};

// Echelon.EGOListener: 0x2cc bytes, 166 virtual functions
class AEGOListener : public AActor {
public:
    FName LinkedObjectsTag;
    TArrayNoInit<AEGameplayObject *> LinkedObjects;
    BYTE UseMomentumFrom;  // eListenerMomentumSource
    FLOAT MomentumThreshold;

    virtual ~AEGOListener() { ConditionalDestroy(); }

    // Functions that scripts call.
    void execPropagateDamage(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEGOListener, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_GO_LISTENER_H
