// dummy_actor.h -- AEDummyActor
#ifndef CAMPAIGN_GAME_OBJECTS_DUMMY_ACTOR_H
#define CAMPAIGN_GAME_OBJECTS_DUMMY_ACTOR_H

#include "../../actor/actor.h"
#include "../event_names.h"

class UPrimitive;
class AActor;
// Echelon.EDummyActor: 0x2b8 bytes, 166 virtual functions
class AEDummyActor : public AActor {
public:
    DWORD m_bActive : 1;

    virtual ~AEDummyActor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void NotifyBump(AActor *Other, INT Pill);
    virtual UPrimitive *ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit);

    // Events that the scripts define.
    void eventReserveLocation(FVector vPos, UBOOL bDontBlockPlayer)
    {
        struct {
            FVector vPos;
            UBOOL bDontBlockPlayer;
        } Parms;
        Parms.vPos = vPos;
        Parms.bDontBlockPlayer = bDontBlockPlayer;
        ProcessEvent(FindFunctionChecked(ECHELON_ReserveLocation), &Parms);
    }
    void eventClearLocation()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ClearLocation), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEDummyActor, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_DUMMY_ACTOR_H
