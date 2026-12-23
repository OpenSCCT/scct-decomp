// interaction_event_parms.h -- what a caller passes to an event of SBase that it calls itself
#ifndef VERSUS_GAME_OBJECTS_INTERACTION_EVENT_PARMS_H
#define VERSUS_GAME_OBJECTS_INTERACTION_EVENT_PARMS_H

#include "../../../unreal_types.h"

class AActor;

// SBase.SInteractObject.SetFocus
struct ASInteractObject_eventSetFocus_Parms {
    UBOOL Activate;
};

// SBase.SFlag.CheckDropZone
struct ASFlag_eventCheckDropZone_Parms {
    AActor *A;
    UBOOL ReturnValue;
};

#endif
