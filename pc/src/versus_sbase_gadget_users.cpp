// versus_sbase_gadget_users.cpp -- ordinary callers of what the gadgets call
//
// Never a unit of its own. Built without /GL, so these functions keep the calling conventions
// their classes declare, as in retail.
#include "versus_sbase_launchers_layout.h"

#pragma inline_depth(0)

void Users_Gadgets(UObject *Object, UClass *Class, USPersistentData *Data, INT *Numbers, FVector *V,
                   FRotator *R)
{
    Numbers[0] = Object->IsA(Class);
    Numbers[1] = Data->eventCurLevelIsTutorial(Numbers[2], Numbers[3]);
    V[0] = V[1] - V[2];
    V[3] = 2.0f * V[4];
    V[5] = R->Vector();
}
