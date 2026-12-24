// mission_manager_methods.cpp -- UEMissionManager: script natives for objectives and statistics
#include "../../script/script_frame.h"
#include "../../actor/actor.h"
#include "mission_manager.h"

// UEMissionManager::execObjectiveRemove: script native. Ends an objective.
void UEMissionManager::execObjectiveRemove(FFrame &Stack, void *const Result)
{
    P_GET_STR(ID);
    P_GET_BYTE(Status);
    P_FINISH;

    ObjectiveRemove(ID, (ePSObjectiveStatus)Status);
}

// UEMissionManager::execAddStats: script native. Counts something that happened.
void UEMissionManager::execAddStats(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Action);
    P_GET_OBJECT(AActor, reference);
    P_FINISH;

    AddStats((eMMStatAction)Action, reference);
}

// UEMissionManager::execObjectiveAdd: script native. Adds an objective.
void UEMissionManager::execObjectiveAdd(FFrame &Stack, void *const Result)
{
    P_GET_STR(Package);
    P_GET_STR(section);
    P_GET_STR(Key);
    P_GET_STR(ID);
    P_GET_BYTE(Type);
    P_GET_INT(ratingpt);
    P_GET_BYTE(rule);
    P_GET_FLOAT(TimeLimit);
    P_GET_INT(ObjectivePriority);
    FString detailkey(L"");
    Stack.Step(Stack.Object, &detailkey);
    P_FINISH;

    ObjectiveAdd(Package, section, Key, ID, (ePSObjectiveType)Type, ratingpt, (ePSObjectiveRule)rule, TimeLimit,
                 ObjectivePriority, detailkey);
}

// UEMissionManager::execRetrieveEquipmentSetup: script native. Finds the equipment of a map.
void UEMissionManager::execRetrieveEquipmentSetup(FFrame &Stack, void *const Result)
{
    P_GET_STR(szMapName);
    P_FINISH;

    RetrieveEquipmentSetup(szMapName, (ELOADOUTTYPE)m_eLoadoutType);
}
