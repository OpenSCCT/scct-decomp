// ai_manager_script_functions.cpp -- the functions of AEAIManager, UEBarkManager and UEEmotion that scripts call
// Their names, numbers and parameters come from the retail script packages. A method that a native calls has
// the name of the native.

#include "../../actor/level_infos.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../objects/changed_actor_manager.h"
#include "../objects/texture_manager.h"
#include "../pawn/echelon_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "bark_manager.h"
#include "emotion.h"


// AEAIManager::GetFinalApproachNPC (0x2d87e0) -- the method behind the script function
AEPawn *AEAIManager::GetFinalApproachNPC(APawn *Enemy)
{
    for (INT i = 0; i < 2; i++) {
        if (Enemies[i].EnemyPawn == Enemy)
            return Enemies[i].FinalApproachNPC;
    }
    return 0;
}

// AEAIManager::execSubscribeToChangedActorManager (0x2d9500) -- script native 1577.
void AEAIManager::execSubscribeToChangedActorManager(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, User);
    P_GET_BYTE_OPTX(Type, 1);
    P_GET_UBOOL_OPTX(bTestLuminosity, 1);
    P_FINISH;

    ChangedActorManager->Subscribe(User, (eScannedActorType)Type, bTestLuminosity);
}

// AEAIManager::execRemoveFromAllUsersAcknowledgeList (0x2d9610) -- script native 3459.
void AEAIManager::execRemoveFromAllUsersAcknowledgeList(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, exChangedActor);
    P_FINISH;

    ChangedActorManager->RemoveFromAllUsersAcknowledgeList(exChangedActor);
}

// AEAIManager::execSetEnemy (0x2d9740) -- script native 1810.
void AEAIManager::execSetEnemy(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEPawn, EnemyPawn);
    P_FINISH;

    if (EnemyPawn) {
        for (INT i = 0; i < 2; i++) {
            if (!Enemies[i].EnemyPawn) {
                Enemies[i].EnemyPawn = EnemyPawn;
                Enemies[i].NPCLastKnownLocation = GDefaultVector;
                Enemies[i].NPCLastKnownTimeUpdate = 0.0f;
                break;
            }
        }
        for (AController *Controller = Level->ControllerList; Controller; Controller = Controller->nextController) {
            if (!Controller->bIsPlayer) {
                ((AEAIController *)Controller)->AddEnemy(EnemyPawn);
                Controller->Enemy = EnemyPawn;
            }
        }
    }
}

// AEAIManager::execGetFinalApproachNPC (0x2da1c0) -- script native 1811.
void AEAIManager::execGetFinalApproachNPC(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(APawn, Enemy);
    P_FINISH;

    *(AEPawn **)Result = GetFinalApproachNPC(Enemy);
}

// AEAIManager::execGetNPCLastKnownLoc (0x2da250) -- script native 1812.
void AEAIManager::execGetNPCLastKnownLoc(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(APawn, Enemy);
    P_FINISH;

    *(FVector *)Result = GetNPCLastKnownLoc(Enemy);
}

// AEAIManager::execAIEventCallBack (0x2e0320) -- script native 1400.
void AEAIManager::execAIEventCallBack(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEAIController, Instigator);
    P_GET_STRUCT(FEAIEvent, Event);
    P_FINISH;

    AIEventCallBack(Instigator, Event);
}

// UEBarkManager::execClearBarkRequestLists (0x31f780) -- script native 3505.
void UEBarkManager::execClearBarkRequestLists(FFrame &Stack, void *const Result)
{
    P_FINISH;

    INT i;
    TArrayNoInit<FBarkRequest> &Pending = PendingRequests;
    for (i = 0; i < PendingRequests.Num(); i++)
        PendingRequests(i).~FBarkRequest();
    Pending.ArrayNum = 0;
    for (i = 0; i < CurrentRequestList.Num(); i++)
        CurrentRequestList(i).~FBarkRequest();
    CurrentRequestList.ArrayNum = 0;
}

// UEBarkManager::execSendBarkRequest (0x320040) -- script native 1575.
void UEBarkManager::execSendBarkRequest(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEPawn, Instigator);
    P_GET_BYTE(EventID);
    P_GET_UBOOL(bNotifyEnding);
    P_GET_OBJECT(AEPawn, Partner);
    P_GET_BYTE(EBarkChoice);
    P_GET_INT(StressStep);
    P_FINISH;

    SendBarkRequest(Instigator, (AIEventType)EventID, bNotifyEnding, 0, Partner, (enum EBarkChoice)EBarkChoice, StressStep);
}

// Where a mood stands on the stack, or -1
inline INT UEEmotion::GetMoodIndexOnStack(INT in_Emotionindex)
{
    for (INT i = 0; i < m_EmotionsStackTimeStamp.Num(); i++) {
        if (m_EmotionsStack(i) == in_Emotionindex)
            return i;
    }
    return -1;
}

// UEEmotion::execRandomizeSameMood (0x321c70) -- script native 1238.
void UEEmotion::execRandomizeSameMood(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(inEmotionIndex);
    P_FINISH;

    INT Index = GetMoodIndexOnStack(inEmotionIndex);
    if (Index >= 0)
        m_EmotionsStackRnd(Index) = CalculateRandFacialForMood(inEmotionIndex);
}

// UEEmotion::execGetRemainingTime (0x321db0) -- script native 1237.
void UEEmotion::execGetRemainingTime(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(inEmotionIndex);
    P_FINISH;

    INT Index = GetMoodIndexOnStack(inEmotionIndex);
    if (Index < 0) {
        *(FLOAT *)Result = -1.0f;
        return;
    }
    FLOAT &Duration = m_EmotionDuration(m_EmotionsStack(Index));
    if (Duration < 0.0f) {
        *(FLOAT *)Result = -1.0f;
        return;
    }
    *(FLOAT *)Result = Duration - m_EmotionsStackTimeStamp(Index);
}

// UEEmotion::execIsFacialPlaying (0x322060) -- script native 1235.
void UEEmotion::execIsFacialPlaying(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(inEmotionIndex);
    P_FINISH;

    *(DWORD *)Result = IsFacialPlaying(inEmotionIndex);
}

// UEEmotion::execUnSetMood (0x322750) -- script native 1230.
void UEEmotion::execUnSetMood(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(inEmotionIndex);
    P_FINISH;

    INT Index = GetMoodIndexOnStack(inEmotionIndex);
    if (Index >= 0)
        RemoveFromStack(Index, 1);
}

// UEEmotion::execSetMood (0x322ef0) -- script native 1197.
void UEEmotion::execSetMood(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(inEmotionIndex);
    P_GET_BYTE_OPTX(inEmotionStrength, 255);
    P_GET_FLOAT_OPTX(in_InFadeTime, 0.5f);
    P_GET_FLOAT_OPTX(in_InTime, 0.5f);
    P_GET_FLOAT_OPTX(in_InDuration, 2.0f);
    P_GET_UBOOL(RandomizeIfAlreadythere);
    P_FINISH;

    SetMood(inEmotionIndex, inEmotionStrength, in_InFadeTime, in_InTime, in_InDuration, RandomizeIfAlreadythere, NAME_None);
}
