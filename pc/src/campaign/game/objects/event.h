// event.h -- AEvent
#ifndef CAMPAIGN_GAME_OBJECTS_EVENT_H
#define CAMPAIGN_GAME_OBJECTS_EVENT_H

#include "gameplay_object.h"

class AEGameplayObject;
class AStaticMeshActor;

enum EVentHeight {
    VENT_Low,
    VENT_Med,
    VENT_High,
};

// EchelonIngredient.Event: 0x430 bytes, 180 virtual functions
class AEvent : public AEGameplayObject {
public:
    BYTE EntranceHeight;  // EVentHeight
    FStringNoInit InteractText;
    FStringNoInit InteractOutText;
    FStringNoInit InteractOutBackText;
    DWORD NoGetIn : 1;
    AStaticMeshActor *LinkedDynOccluder;
    AEGameplayObject *LinkedEVent;

    virtual ~AEvent() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();

    DECLARE_LAZY_CLASS_IN(AEvent, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_EVENT_H
