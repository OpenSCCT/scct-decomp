// versus_sbase_gadget_charge_link.cpp -- the event that takes a charge, linked in as context
//
// Never a unit of its own. Retail has this function out of line at 0x1a3000, where it takes its
// arguments in registers, and its recorded source is versus_script_event_parameter_thunks.cpp.
#include "versus_sbase_launchers_layout.h"

struct ASGadget_eventDecCharge_Parms {
    BYTE NbCharge;
};

// FAKEMATCH: the original is ASGadget::eventDecCharge, 0x1a3000
__declspec(noinline) void ASGadget::eventDecCharge(BYTE NbCharge)
{
    ASGadget_eventDecCharge_Parms Parms;
    Parms.NbCharge = NbCharge;
    ProcessEvent(FindFunctionChecked(NAME_DecCharge, 0), &Parms, 0);
}

// Scaffolding for the link: further callers of the event, as in retail.
void Driver_GadgetCharge(ASGadget **G)
{
    G[0]->eventDecCharge(1);
    G[1]->eventDecCharge(2);
}
