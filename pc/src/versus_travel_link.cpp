// versus_travel_link.cpp -- link context for the travelling code: the script function lookup it
// calls out of line. The unit for that lookup is versus-object-find-function. Not a unit.
#include "versus_travel.h"

// FAKEMATCH: the original is UObject::FindFunctionChecked (0x16830), which searches the fields of
// the state and the class itself.
UFunction *UTravelNotify::FindFunctionChecked(FName InName, UBOOL bGlobal)
{
    return FindFunction(InName, bGlobal);
}
