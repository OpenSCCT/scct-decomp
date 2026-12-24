// cheat_manager.h -- UCheatManager
#ifndef CAMPAIGN_ACTOR_CHEAT_MANAGER_H
#define CAMPAIGN_ACTOR_CHEAT_MANAGER_H

#include "actor.h"

// Engine.CheatManager: 0x5c bytes, 24 virtual functions
class UCheatManager : public UObject {
public:
    DWORD   bGhost : 1;
    AActor *RadiiActorList[8];
    INT     iCurViewActor;
    DWORD   bInVisitorMode : 1;
    INT     idxVisitorActor;
    FLOAT   visitorTimeElapsed;

    virtual ~UCheatManager() { ConditionalDestroy(); }

    INT GetNumActors(AActor *Pawn);
    AActor *GetActorForIndex(AActor *Pawn, INT Index);

    void execGetNumActors(FFrame &Stack, void *const Result);
    void execGetActorForIndex(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(UCheatManager, L"Engine")
};

#endif // CAMPAIGN_ACTOR_CHEAT_MANAGER_H
