// changed_actor_manager.h -- AEChangedActorManager
#ifndef CAMPAIGN_GAME_OBJECTS_CHANGED_ACTOR_MANAGER_H
#define CAMPAIGN_GAME_OBJECTS_CHANGED_ACTOR_MANAGER_H

#include "../../actor/actor.h"

class AActor;
// Echelon.EChangedActorManager.UserInfo: 0x18 bytes
struct FUserInfo {
    AActor *User;
    INT iScanType;
    DWORD bTestLuminosity : 1;
    TArray<AActor *> ValidTo;
};

// Echelon.EChangedActorManager: 0x37c bytes, 166 virtual functions
class AEChangedActorManager : public AActor {
public:
    INT CurrentStep;
    INT SingleLineCheckCount;
    INT PointLuminosityCount;
    INT PointLuminositySaved;
    DWORD bAlreadyRenderDebug : 1;
    FLOAT fProcessTime;
    FEAIEvent tmpAEAIEvent;
    TArrayNoInit<FUserInfo> UserList;
    INT iScanFlags;
    DWORD bGoToNexActor : 1;
    AActor *CurrentProcessedActor;
    DWORD bProcessingChangedActor : 1;

    virtual ~AEChangedActorManager() { ConditionalDestroy(); }

    void Subscribe(AActor *pActor, eScannedActorType ScanType, UBOOL bTestLuminosity);
    void UnSubscribe(AActor *pActor);
    void ProcessChangedActor();
    UBOOL IsInChangedActorList(AActor *poToCheck);
    INT UpdateProcessVars(eScannedActorType ScanType) const;
    UBOOL FindNextProcessActor(AActor **ppActor, UBOOL bProcessingChangedActor);
    void AddToAcknowledgeList(AActor *CurrentUser, AActor *ChangedActor);
    void RemoveFromAcknowledgeList(AActor *CurrentUser, AActor *ChangedActor);
    void RemoveFromAllUsersAcknowledgeList(AActor *exChangedActor, AActor *ExcepThisUser = 0);
    void SyncAcknowledgedList(AActor *NPC_One, AActor *NPC_Two);
    void CheckAcknowledgeList(AActor *CurrentUser);

    // Functions that scripts call.
    void execCheckAcknowledgeList(FFrame &Stack, void *const Result);
    void execSyncAcknowledgedList(FFrame &Stack, void *const Result);
    void execRemoveFromAllUsersAcknowledgeList(FFrame &Stack, void *const Result);
    void execRemoveFromAcknowledgeList(FFrame &Stack, void *const Result);
    void execAddToAcknowledgeList(FFrame &Stack, void *const Result);
    void execInit(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEChangedActorManager, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_CHANGED_ACTOR_MANAGER_H
