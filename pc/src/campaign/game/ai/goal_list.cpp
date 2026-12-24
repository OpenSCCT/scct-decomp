// goal_list.cpp -- UEGoal and UEGoalList: the goals of a character, highest priority first
// The names of the UEGoalList methods, their parameters and the script functions come from the C++ block and
// the natives of Echelon.EGoalList in the retail packages.

#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../level/level.h"
#include "../../script/script_frame.h"
#include "../mission/echelon_level_info.h"
#include "../pawn/echelon_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "goal.h"

// UEGoal::UEGoal (0x323610) -- a new goal for a character: registers it with the level and numbers it.
// The meaning comes from its callers.
UEGoal::UEGoal(ULevel *L)
{
    L->GetLevelInfo()->AIObj.AddItem(this);
    m_iIDNumber = ((AEchelonLevelInfo *)L->GetLevelInfo())->LevelAIManager->GetNextGoalID();
}

// UEGoal::TypeToString (0x323660) -- the type and the name of the goal. The name is invented.
FString UEGoal::TypeToString()
{
    FString Text;
    switch (eType) {
    case GOAL_None:
        Text = L"GOAL_None";
        break;
    case GOAL_Wait:
        Text = L"GOAL_Wait";
        break;
    case GOAL_Patrol:
        Text = L"GOAL_Patrol";
        break;
    case GOAL_Follow:
        Text = L"GOAL_Follow";
        break;
    case GOAL_Anim:
        Text = L"GOAL_Anim";
        break;
    case GOAL_MoveTo:
        Text = L"GOAL_MoveTo";
        break;
    case GOAL_Shoot:
        Text = L"GOAL_Shoot";
        break;
    case GOAL_MoveAndShoot:
        Text = L"GOAL_MoveAndShoot";
        break;
    case GOAL_ThrowGrenade:
        Text = L"GOAL_ThrowGrenade";
        break;
    case GOAL_UseMachinery:
        Text = L"GOAL_UseMachinery";
        break;
    case GOAL_PlaceWallMine:
        Text = L"GOAL_PlaceWallMine";
        break;
    default:
        Text = L"[Unknown]";
        break;
    }
    Text += L" - ";
    Text += *GoalID;
    return Text;
}

// UEGoal::MoveFlagToString (0x3237d0) -- the name of a way to move. The name is invented.
FString UEGoal::MoveFlagToString(INT InMoveFlag)
{
    FString Text;
    switch (InMoveFlag) {
    case MOVE_NotSpecified:
        Text = L"MOVE_NotSpecified";
        break;
    case MOVE_StandWalk:
        Text = L"MOVE_StandWalk";
        break;
    case MOVE_StandJog:
        Text = L"MOVE_StandJog";
        break;
    case MOVE_CrouchWalk:
        Text = L"MOVE_CrouchWalk";
        break;
    case MOVE_CrouchJog:
        Text = L"MOVE_CrouchJog";
        break;
    default:
        Text = L"[Unknown]";
        break;
    }
    return Text;
}

// UEGoal::ToStringLong (0x3238b0) -- the goal with its targets, animations and ways to move, for one line of
// UEGoalList::ToStringLong. The name is invented.
FString UEGoal::ToStringLong()
{
    FString Text;
    Text = TypeToString();
    Text += L" - ";
    Text += L"Target : ";
    Text += Target ? Target->GetName() : L"None";
    Text += L" - ";
    Text += L"TargetB : ";
    Text += TargetB ? TargetB->GetName() : L"None";
    Text += L" - ";
    Text += L"Tag : ";
    Text += *Tag;
    Text += L" - ";
    Text += L"Anim : ";
    Text += *Anim;
    Text += L" - ";
    Text += L"AnimB : ";
    Text += *AnimB;
    Text += L" - ";
    Text += L"MoveFlag : ";
    Text += MoveFlagToString(MoveFlag);
    Text += L" - ";
    Text += L"WaitFlag : ";
    Text += MoveFlagToString(WaitFlag);
    Text += L" - ";
    return Text;
}

// UEGoalList::ReplaceDefaultGoal (0x323cf0) -- puts G in the place of the last goal, the default one.
void UEGoalList::ReplaceDefaultGoal(UEGoal *G)
{
    if (!pHead)
        return;

    G->Priority = 0;
    G->Next = 0;

    UEGoal *Last = pHead;
    if (!pHead->Next) {
        pHead = G;
        Level->DeleteAIObj(Last);
    } else {
        UEGoal *Previous = pHead;
        while (Last->Next) {
            Previous = Last;
            Last = Last->Next;
        }
        UEGoal *Old = Previous->Next;
        Previous->Next = G;
        Level->DeleteAIObj(Old);
    }
}

// UEGoalList::GetDefaultGoal (0x323d80) -- the first goal of priority 0, or null. The name is the block's;
// which of the two accessors carries it follows from GetDefaultGoalLocation, where this loop is inlined.
const UEGoal *UEGoalList::GetDefaultGoal() const
{
    for (UEGoal *Goal = pHead; Goal; Goal = Goal->Next)
        if (!Goal->Priority)
            return Goal;
    return 0;
}

// UEGoalList::DisplayGoalList (0x323da0) -- walks the list; what it showed is gone from the retail build.
void UEGoalList::DisplayGoalList()
{
    for (UEGoal *Goal = pHead; Goal; Goal = Goal->Next)
        ;
}

// UEGoalList::PopDefault -- removes the default goal when it is the only one left.
inline void UEGoalList::PopDefault()
{
    if (!pHead->Next) {
        Level->DeleteAIObj(pHead);
        pHead = 0;
    }
}

// UEGoalList::execPopDefault (0x323fc0) -- script native 1326.
void UEGoalList::execPopDefault(FFrame &Stack, void *const Result)
{
    P_FINISH;
    PopDefault();
}

// UEGoalList::Insert (0x324010) -- adds a goal before the first one of the same or a lower priority, but
// behind the unfinished transition goal.
void UEGoalList::Insert(UEGoal *G)
{
    if (!pHead) {
        pHead = G;
        return;
    }
    UEGoal *Previous = pHead;
    for (UEGoal *Goal = pHead; Goal; Goal = Goal->Next) {
        UBOOL bCanPrecede = Goal->GoalID != IDTransitionName || !Goal->bInitialized;
        if (G->Priority >= Goal->Priority && bCanPrecede) {
            if (Goal == pHead) {
                G->Next = pHead;
                pHead = G;
            } else {
                G->Next = Goal;
                Previous->Next = G;
            }
            return;
        }
        Previous = Goal;
    }
}

// UEGoalList::Pop (0x3240a0) -- removes the first goal unless it is the only one.
void UEGoalList::Pop()
{
    if (!pHead || !pHead->Next)
        return;

    UEGoal *Old = pHead;
    pHead = pHead->Next;
    if (!pHead->bDontReinitializeGoal
        || (pHead->eType == GOAL_Patrol && (pHead->Direction - m_pOwner->EPawn->Location).Size() > 5.0f)) {
        pHead->bInitialized = 0;
        m_pOwner->ClearGoalActor();
    }
    pHead->bDontReinitializeGoal = 0;
    Level->DeleteAIObj(Old);
}

// UEGoalList::GetDefaultGoalLocation (0x324150) -- where the default goal is: the place it waits at, or the
// next point of its patrol.
void UEGoalList::GetDefaultGoalLocation(FVector &vLoc, const AEchelonLevelInfo *poLevelInfo) const
{
    vLoc = GDefaultVector;
    const UEGoal *Goal = GetDefaultGoal();
    if (Goal && poLevelInfo) {
        if (Goal->eType == GOAL_Wait) {
            vLoc = Goal->Location;
        } else if (Goal->eType == GOAL_Patrol) {
            const FsPatrol *Patrol = &poLevelInfo->Patrols(Goal->Index);
            if (Patrol) {
                UEPatrolInfo *Info = Patrol->Info(Goal->IndexB);
                if (Info)
                    vLoc = Info->Point->Location;
            }
        }
    }
}

// UEGoalList::UEGoalList (0x3242d0) -- the empty list of a character.
UEGoalList::UEGoalList(ULevel *L, AEAIController *pOwner)
{
    Level = L->GetLevelInfo();
    m_pOwner = pOwner;
}

// UEGoalList::ToStringLong (0x324450) -- every goal with its details, one line each.
FString UEGoalList::ToStringLong()
{
    FString Text;
    for (UEGoal *Goal = pHead; Goal; Goal = Goal->Next) {
        Text += Goal->ToStringLong();
        Text += FString(L"\n");
    }
    return Text;
}

// UEGoalList::ToString (0x324640) -- the types and names of all goals in one line.
FString UEGoalList::ToString()
{
    FString Text;
    for (UEGoal *Goal = pHead; Goal; Goal = Goal->Next) {
        Text += Goal->TypeToString();
        if (Goal->Next)
            Text += FString(L" + ");
    }
    return Text;
}

// UEGoalList::ResetAll (0x3248a0) -- removes every goal but the last.
void UEGoalList::ResetAll()
{
    TArray<UEGoal *> Removed;
    UEGoal *Previous = pHead;
    UEGoal *Goal = pHead;
    while (Goal && Goal->Next) {
        Removed.AddItem(Goal);
        if (Goal == pHead) {
            pHead = Goal->Next;
        } else {
            Previous->Next = Goal->Next;
        }
        Goal = Goal->Next;
    }
    for (INT i = 0; i < Removed.Num(); i++)
        Level->DeleteAIObj(Removed(i));
}

// UEGoalList::ResetReactions (0x324990) -- removes the default reactions, but never the last goal.
void UEGoalList::ResetReactions()
{
    TArray<UEGoal *> Removed;
    UEGoal *Previous = pHead;
    UEGoal *Goal = pHead;
    while (Goal) {
        if (Goal->GoalID == NAME_DefaultReact && Goal->Next) {
            Removed.AddItem(Goal);
            if (Goal == pHead) {
                pHead = Goal->Next;
                Goal = pHead;
            } else {
                Previous->Next = Goal->Next;
                Goal = Goal->Next;
            }
        } else {
            Previous = Goal;
            Goal = Goal->Next;
        }
    }
    for (INT i = 0; i < Removed.Num(); i++)
        Level->DeleteAIObj(Removed(i));
}

// UEGoalList::ResetScriptedPatternGoals (0x324a70) -- removes the goals that a scripted pattern gave.
void UEGoalList::ResetScriptedPatternGoals(FName ScriptedPatternName)
{
    TArray<UEGoal *> Removed;
    UEGoal *Goal = pHead;
    if (Goal) {
        UEGoal *OldHead = pHead;
        UEGoal *Previous = pHead;
        while (Goal) {
            if (Goal->FromScriptedPattern == ScriptedPatternName) {
                FName TransitionID(L"IDTransition");
                if (Goal->GoalID != TransitionID) {
                    Removed.AddItem(Goal);
                    if (Goal == pHead)
                        pHead = Goal->Next;
                    else
                        Previous->Next = Goal->Next;
                    Goal = pHead;
                    Previous = pHead;
                    continue;
                }
            }
            Previous = Goal;
            Goal = Goal->Next;
        }
        if (OldHead != pHead) {
            pHead->bInitialized = 0;
            m_pOwner->ClearGoalActor();
        }
    }
    for (INT i = 0; i < Removed.Num(); i++)
        Level->DeleteAIObj(Removed(i));
}

// UEGoalList::ResetList (0x324bb0) -- removes goals by name and priority, but never the last goal, a
// transition or a reaction above priority 30.
void UEGoalList::ResetList(UBOOL bKeepReactions, FName NameID, UBOOL bKeepLowerPriority, INT MinPriority)
{
    TArray<UEGoal *> Removed;
    UEGoal *Goal = pHead;
    if (Goal) {
        UEGoal *OldHead = pHead;
        UEGoal *Previous = pHead;
        while (Goal) {
            if ((!bKeepLowerPriority || Goal->Priority >= MinPriority)
                && (NameID == NAME_None || Goal->GoalID == NameID)
                && (!bKeepReactions || Goal->GoalID != NAME_DefaultReact)
                && Goal->Next && Goal->GoalID != IDTransitionName
                && (Goal->Priority <= 30 || Goal->GoalID != NAME_DefaultReact)) {
                Removed.AddItem(Goal);
                if (Goal == pHead) {
                    pHead = Goal->Next;
                } else {
                    Previous->Next = Goal->Next;
                }
                Previous = pHead;
                Goal = Previous;
            } else {
                Previous = Goal;
                Goal = Goal->Next;
                if (Previous == Goal)
                    break;
            }
        }
        if (OldHead != pHead) {
            pHead->bInitialized = 0;
            m_pOwner->ClearGoalActor();
        }
    }
    for (INT i = 0; i < Removed.Num(); i++)
        Level->DeleteAIObj(Removed(i));
}

// UEGoalList::AbsolutelyResetGoal (0x324ce0) -- removes the first goal of this name, type and animation.
void UEGoalList::AbsolutelyResetGoal(FName GoalID, GoalType eType, FName AnimName)
{
    TArray<UEGoal *> Removed;
    UEGoal *Goal = pHead;
    if (Goal) {
        UEGoal *OldHead = pHead;
        UEGoal *Previous = pHead;
        while (Goal) {
            if (Goal->Next && Goal->GoalID == GoalID && Goal->eType == eType && Goal->Anim == AnimName) {
                Removed.AddItem(Goal);
                if (Goal == pHead)
                    pHead = Goal->Next;
                else
                    Previous->Next = Goal->Next;
                break;
            }
            Previous = Goal;
            Goal = Goal->Next;
        }
        if (OldHead != pHead) {
            pHead->bInitialized = 0;
            m_pOwner->ClearGoalActor();
        }
    }
    for (INT i = 0; i < Removed.Num(); i++)
        Level->DeleteAIObj(Removed(i));
}

// UEGoalList::execToStringLong (0x324dd0) -- script native 2300.
void UEGoalList::execToStringLong(FFrame &Stack, void *const Result)
{
    P_FINISH;
    *(FString *)Result = ToStringLong();
}

// UEGoalList::execToString (0x324e70) -- script native 2327.
void UEGoalList::execToString(FFrame &Stack, void *const Result)
{
    P_FINISH;
    *(FString *)Result = ToString();
}

// UEGoalList::execReset (0x324f10) -- script native 1325.
void UEGoalList::execReset(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bResetAll);
    P_FINISH;
    if (bResetAll)
        ResetAll();
    else
        ResetList(0);
}
