// bark_manager.h -- UEBarkManager, who says what when
#ifndef CAMPAIGN_GAME_AI_BARK_MANAGER_H
#define CAMPAIGN_GAME_AI_BARK_MANAGER_H

#include "../../object/object.h"

struct FBarkEvent;
class AEchelonLevelInfo;
class AEPawn;
class ALevelInfo;
class USound;

// Echelon.EBarkManager.MemberBark: 0x10 bytes
struct FMemberBark {
    USound *SingleBark;
    TArray<USound *> BarkSteps;
};

// Echelon.EBarkManager.BarkRequest: 0x4c bytes
struct FBarkRequest {
    AEPawn *Members[2];
    BYTE EventID;  // AIEventType
    INT CurrentStep;
    FLOAT TimeStamp;
    INT GenericType;
    BYTE BarkChoice;  // EBarkChoice
    INT Bingo;
    DWORD bLocalized : 1;
    DWORD bRepetition : 1;
    DWORD bNotifyEnding : 1;
    DWORD bMultipleSteps : 1;
    INT StressStep;
    INT Variation;
    FMemberBark Barks[2];
};

// Echelon.EBarkManager.UsedBarkInfo: 0x14 bytes
struct FUsedBarkInfo {
    BYTE EventID;  // AIEventType
    FLOAT NextValidTime;
    AEPawn *Members[2];
    BYTE BarkType;  // EBarkChoice
};

// Echelon.EBarkManager: 0x68 bytes
class UEBarkManager : public UObject {
public:
    TArrayNoInit<FUsedBarkInfo> RecentBarks;
    TArrayNoInit<FBarkRequest> CurrentRequestList;
    TArrayNoInit<FBarkRequest> PendingRequests;
    FLOAT LastRepetition;
    TArrayNoInit<INT> BarkTypeMemory;
    FLOAT PendingRequestTimer;
    FLOAT CurrentRequestTimer;
    ALevelInfo *Level;

    virtual ~UEBarkManager() { ConditionalDestroy(); }

    void SendBarkRequest(AEPawn *poPawn, AIEventType EventID, UBOOL bNotifyEnding = 0,
        UBOOL bAddToMemory = 0, AEPawn *poPartner = 0, EBarkChoice BarkType = BaC_NONE,
        INT StressStep = 0);
    void ProcessRequestList(FLOAT DeltaTime);
    UBOOL Tick(FLOAT DeltaTime);
    static UBOOL CanCommunicate(AEPawn *poPawn);
    void ProcessPendingRequests();
    UBOOL FindNearPawn(FBarkRequest *poRequest, AEPawn *poPawn, AEPawn **ppoPossiblyNearPawn);
    FBarkEvent *GetBarkEvent(AIEventType EventID);
    static void NotifyPattern(AEPawn *poPawn);
    UBOOL BarkIsInLists(AEPawn *P, AIEventType _EventID);
    UBOOL FillBarkRequest(FBarkRequest *poRequest, AEPawn *poPawn, AIEventType EventID,
        UBOOL bNotifyEnding, AEPawn *poPartner, EBarkChoice eBarkChoice, INT StressStep) const;
    UBOOL CheckBarkValidity(FBarkRequest *poRequest);
    UBOOL CheckAndAddToPendingRequests(FBarkRequest *poRequest);
    UBOOL CheckAgainstCurrReqList(INT iPendingRequestIndex);
    UBOOL IsInCurrentRequestList(AEPawn *poPawn);
    UBOOL HandleNotifies(FBarkRequest *poRequest);
    UBOOL TransferToCurrentRequests(FBarkRequest *poRequest, INT &iIndex);
    void AssignBarkSet(FBarkRequest *poRequest, FBarkEvent *poEvent);
    void AssignBarks(FBarkRequest *poRequest, FBarkEvent *poEvent);
    UBOOL SelectBark(FBarkRequest *poRequest, FLOAT &fIntervalTime);
    UBOOL ProcessLocalisedAndRepetition(FBarkRequest *poRequest, INT &CurrentMember,
        AEchelonLevelInfo *LInfo);
    UBOOL HandleSingleStep(FBarkRequest *poRequest, FBarkEvent *poEvent, INT &iCurrentIndex);
    UBOOL HandleMultiStep(FBarkRequest *poRequest, FBarkEvent *poEvent, INT &iCurrentIndex,
        INT &StepStatus, INT &CurrentMember, INT &OtherMember, AEPawn **ppoRemainingPawn);
    UBOOL HandleCompletionAndFailure(FBarkRequest *poRequest, INT StepStatus, INT &iCurrentIndex);

    void execSendBarkRequest(FFrame &Stack, void *const Result);
    void execClearBarkRequestLists(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x31e870
    UBOOL IsBarkInList(AEPawn *EPawn, AIEventType EventID);

    DECLARE_LAZY_CLASS_IN(UEBarkManager, L"Echelon")
};

#endif // CAMPAIGN_GAME_AI_BARK_MANAGER_H
