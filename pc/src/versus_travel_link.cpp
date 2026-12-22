// versus_travel_link.cpp -- link context for the travelling code: the script function lookup it
// calls out of line. The unit for that lookup is versus-object-find-function. Not a unit.
#include "versus_travel.h"

UFunction *UTravelNotify::FindFunctionChecked(FName InName, UBOOL bGlobal)
{
    return FindFunction(InName, bGlobal);
}
