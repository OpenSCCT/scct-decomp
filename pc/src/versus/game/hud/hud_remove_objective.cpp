// hud_remove_objective.cpp -- SBase.SHud RemoveObjective script native
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/output_device.h"
#include "../../object/object.h"
#include "../../core/containers.h"
#include "../../core/array_find.h"
#include "../../core/array_remove.h"
#include "shud.h"
#include "../../script/frame.h"

enum { INDEX_NONE = -1 };

#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASHud::execRemoveObjective
// guess: the parameter and the array elements are object references; the image shows only
// four-byte values compared for equality.
void ASHud::execRemoveObjective(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(ASObjectiveTrigger, Objective);
    P_FINISH;
    INT Index = ObjectivesList.FindItemIndex(Objective);
    if (Index != INDEX_NONE)
        ObjectivesList.Remove(Index);
}
