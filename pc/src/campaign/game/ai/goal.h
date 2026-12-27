// goal.h -- UEGoal, one thing that a character wants to do, and UEGoalList, its goals in order of priority
#ifndef CAMPAIGN_GAME_AI_GOAL_H
#define CAMPAIGN_GAME_AI_GOAL_H

#include "../../actor/actor.h"
#include "../../object/object_enums.h"
#include "../event_names.h"

class ULevel;
class ALevelInfo;
class AActor;
class AEAIController;
class AEchelonLevelInfo;

// Echelon.EGoal: 0xd8 bytes
class UEGoal : public UObject {
public:
    BYTE eType;  // GoalType
    UEGoal *Next;
    FName GoalID;
    FName TransKey;
    BYTE Priority;
    FVector Location;
    FVector Focus;
    FVector FocusB;
    FVector FocusC;
    FVector Direction;
    AActor *Target;
    AActor *TargetB;
    FName Tag;
    FName TagB;
    FName TagC;
    FName TagD;
    FName TagE;
    FName TagF;
    FName Anim;
    FName AnimB;
    FLOAT fValue;
    FLOAT fValueB;
    FLOAT fValueC;
    FLOAT fValueD;
    FLOAT fValueE;
    FLOAT fValueF;
    INT Index;
    INT IndexB;
    INT IndexC;
    INT IndexD;
    DWORD bFlag : 1;
    DWORD bFlagA : 1;
    DWORD bFlagB : 1;
    DWORD bFlagC : 1;
    DWORD bFlagD : 1;
    DWORD bFlagE : 1;
    DWORD bFlagF : 1;
    DWORD bFlagG : 1;
    DWORD bFlagH : 1;
    DWORD bFlagI : 1;
    DWORD bFlagJ : 1;
    DWORD bFlagK : 1;
    DWORD bFlagL : 1;
    DWORD bFlagM : 1;
    DWORD bFlagN : 1;
    DWORD bFlagO : 1;
    DWORD bInitialized : 1;
    DWORD bDontReinitializeGoal : 1;
    DWORD bCompleted : 1;
    INT m_iIDNumber;
    FName FromScriptedPattern;
    BYTE MoveFlag;  // MoveFlags
    BYTE WaitFlag;  // MoveFlags
    BYTE Status;  // GoalStatus

    UEGoal() {}
    UEGoal(ULevel *L);
    // Whether a scripted pattern gave the goal. The name comes from the native that asks it.
    BYTE IsFromScriptedPattern() const
    {
        if (Priority > 0 && Priority < 10)
            return 1;
        return 0;
    }

    // The names of these three are invented.
    FString TypeToString();
    static FString MoveFlagToString(INT InMoveFlag);
    FString ToStringLong();

    // Events that the scripts define.
    void eventClear()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_Clear), 0);
    }

    DECLARE_LAZY_CLASS_IN(UEGoal, L"Echelon")

    virtual ~UEGoal() { ConditionalDestroy(); }
};

// Echelon.EGoalList: 0x3c bytes
class UEGoalList : public UObject {
public:
    UEGoal *pHead;
    FName NAME_DefaultReact;
    FName IDTransitionName;
    ALevelInfo *Level;
    AEAIController *m_pOwner;

    UEGoalList() {}
    UEGoalList(ULevel *L, AEAIController *pOwner);

    void ResetReactions();
    void ResetList(UBOOL bKeepReactions = 1, FName NameID = NAME_None, UBOOL bKeepLowerPriority = 0,
                   INT MinPriority = 10000000000.0);
    void Insert(UEGoal *G);
    void ReplaceDefaultGoal(UEGoal *G);
    void PopDefault();
    void Pop();
    FString ToStringLong();
    FString ToString();
    void GetDefaultGoalLocation(FVector &vLoc, const AEchelonLevelInfo *poLevelInfo) const;
    void AbsolutelyResetGoal(FName GoalID, GoalType eType, FName AnimName);
    void ResetScriptedPatternGoals(FName ScriptedPatternName);

    virtual ~UEGoalList() { ConditionalDestroy(); }

    void execReset(FFrame &Stack, void *const Result);
    void execPopDefault(FFrame &Stack, void *const Result);
    void execToStringLong(FFrame &Stack, void *const Result);
    void execToString(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    UEGoal *eventGetCurrent()
    {
        struct {
            UEGoal *ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetCurrent), &Parms);
        return Parms.ReturnValue;
    }

private:
    const UEGoal *GetDefaultGoal() const;
    void DisplayGoalList();
    void ResetAll();

public:
    DECLARE_LAZY_CLASS_IN(UEGoalList, L"Echelon")
};

#endif // CAMPAIGN_GAME_AI_GOAL_H
