// goal_list_reactions.cpp -- UEGoalList: removes the goals of a reaction
#include "../../actor/level_infos.h"
#include "../../level/level.h"
#include "goal.h"

// UEGoalList::ResetReactions (0x324990) -- removes the goals of the default reaction except the last
// goal of the list. The name comes from the C++ block of Echelon.EGoalList in the retail packages.
void UEGoalList::ResetReactions()
{
    TArray<UEGoal *> Removed;
    if (pHead) {
        UEGoal *Goal = pHead;
        UEGoal *Previous = pHead;
        while (Goal) {
            if (Goal->GoalID == NAME_DefaultReact && Goal->Next) {
                Removed.AddItem(Goal);
                UEGoal *Next = Goal->Next;
                if (Goal == pHead)
                    pHead = Next;
                else
                    Previous->Next = Next;
                Goal = Next;
            } else {
                Previous = Goal;
                Goal = Goal->Next;
            }
        }
    }
    for (INT i = 0; i < Removed.Num(); i++)
        Level->DeleteAIObj(Removed(i));
}
