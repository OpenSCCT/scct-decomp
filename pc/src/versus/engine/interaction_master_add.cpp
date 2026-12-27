// interaction_master_add.cpp -- UInteractionMaster::eventAddInteraction

#include "interactions.h"

struct FInteractionMaster_AddInteraction_Parms {
    FName PackageName;
    FName InteractionName;
    UPlayer *AttachTo;
    UInteraction *ReturnValue;

    FInteractionMaster_AddInteraction_Parms() {}
};

// UInteractionMaster::eventAddInteraction: runs the script event of this name. Retail kept it out
// of line.
__declspec(noinline) UInteraction *UInteractionMaster::eventAddInteraction(FName PackageName,
    FName InteractionName, UPlayer *AttachTo)
{
    FInteractionMaster_AddInteraction_Parms Parms;
    Parms.PackageName = PackageName;
    Parms.InteractionName = InteractionName;
    Parms.ReturnValue = 0;
    Parms.AttachTo = AttachTo;
    ProcessEvent(FindFunctionChecked(NAME_AddInteraction), &Parms);
    return Parms.ReturnValue;
}

// Scaffolding for the link, not part of the unit.
UInteraction *Driver_ee1c0(UInteractionMaster *Master, FName PackageName, FName InteractionName,
    UPlayer *AttachTo)
{
    return Master->eventAddInteraction(PackageName, InteractionName, AttachTo);
}
