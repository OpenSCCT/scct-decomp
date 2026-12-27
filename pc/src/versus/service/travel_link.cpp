// travel_link.cpp -- link context for the ticks of the travelling code and for what the launcher
// receives: the script function lookup they call out of line. The unit for that lookup is
// versus-object-find-function. Not a unit.
#include "../engine/travel.h"

// FAKEMATCH: the original is UObject::FindFunctionChecked (0x16830), which searches the fields of
// the state and the class itself.
UFunction *ULANErrorHandler::FindFunctionChecked(FName InName, UBOOL bGlobal)
{
    return FindFunction(InName, bGlobal);
}
