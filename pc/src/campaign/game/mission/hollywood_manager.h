// hollywood_manager.h -- UEHollywoodManager
#ifndef CAMPAIGN_GAME_MISSION_HOLLYWOOD_MANAGER_H
#define CAMPAIGN_GAME_MISSION_HOLLYWOOD_MANAGER_H

#include "../../object/object.h"

class AEAIController;
class AEGameplayObject;
class ALevelInfo;

// Echelon.EHollywoodManager.HOLLYWOOD_OBJECT_INFO: 0x8 bytes
struct FHOLLYWOOD_OBJECT_INFO {
    AEGameplayObject *Object;
    FLOAT fScore;
};

// Echelon.EHollywoodManager.HOLLYWOOD_ACTOR_INFO: 0x10 bytes
struct FHOLLYWOOD_ACTOR_INFO {
    AEAIController *User;
    TArray<INT> CurrentlyReachableProps;
};

// Echelon.EHollywoodManager: 0x4c bytes, 24 virtual functions
class UEHollywoodManager : public UObject {
public:
    TArrayNoInit<FHOLLYWOOD_ACTOR_INFO> HollywoodActorList;
    TArrayNoInit<FHOLLYWOOD_OBJECT_INFO> HollywoodPropList;
    ALevelInfo *LevelRef;
    INT iActorUpdateIndex;
    INT iObjectUpdateIndex;

    UEHollywoodManager();
    virtual ~UEHollywoodManager() { ConditionalDestroy(); }

    UBOOL SubscribeActor(AEAIController *poHWActor);
    UBOOL UnsubscribeActor(const AEAIController *poHWActor);
    UBOOL SubscribeProp(AEGameplayObject *poHWProp);
    UBOOL UnsubscribeProp(const AEGameplayObject *poHWProp);
    UBOOL FindPropToShoot(const AEAIController *poShooter, const AEGameplayObject **ppoPropToShoot,
        FVector *poDirection, FLOAT *pfHollywoodScore);
    UBOOL Update();
    UBOOL FindActor(const AEAIController *poHWActor, FHOLLYWOOD_ACTOR_INFO **ppoHWActorInfo);
    UBOOL UpdateObjectScore(FHOLLYWOOD_OBJECT_INFO *poHWObject);
    UBOOL UpdateOneActorObjectCouple();
    UBOOL AddActorObjectCouple(INT iActorIndex, INT iObjectIndex);
    UBOOL RemoveActorObjectCouple(INT iActorIndex, INT iObjectIndex);
    UBOOL CheckIndexes();
    UBOOL ShowDebug() const;
    UBOOL AreActorAndObjectSameOrConnectedZones() const;
    UBOOL CheckConeAndTrace() const;
    UBOOL ObjectIsInActorsCone(INT iObjectIndex, const AEAIController &roActor) const;
    static INT __cdecl HollywoodPropCompare(const INT *piHollywoodPropA,
        const INT *piHollywoodPropB);

    DECLARE_LAZY_CLASS_IN(UEHollywoodManager, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_HOLLYWOOD_MANAGER_H
