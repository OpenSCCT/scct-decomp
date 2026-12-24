// interaction_master_more.cpp -- UInteractionMaster::eventAddInteraction
//
// Script event thunk.

#include "../core/name.h"
#include "../object/object.h"

class UFunction;

class UInteractionMaster : public UObject
{
public:
    __declspec(noinline) DWORD eventAddInteraction(FLOAT A, FLOAT B, DWORD C);
};

DWORD UInteractionMaster::eventAddInteraction(FLOAT A, FLOAT B, DWORD C)
{
    struct
    {
        FLOAT A;
        FLOAT B;
        DWORD C;
        DWORD ReturnValue;
    } Parms;
    Parms.A = A;
    Parms.B = B;
    Parms.ReturnValue = 0;
    Parms.C = C;
    ProcessEvent(FindFunctionChecked(NAME_AddInteraction), &Parms);
    return Parms.ReturnValue;
}

// Scaffolding for the link, not part of the units.
DWORD Driver_ee1c0(UInteractionMaster *P, FLOAT A, FLOAT B, DWORD C) { return P->eventAddInteraction(A, B, C); }
