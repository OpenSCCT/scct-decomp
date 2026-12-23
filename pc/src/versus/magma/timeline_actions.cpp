// timeline_actions.cpp -- the Magma actions that stop and continue a linked area
//
// A menu file calls these actions Stop and Continue (name table 7 at VA 0x10c40008). Execute is
// the third slot of the vtables at 0x10bf0de4 and 0x10bf0dd4. Class and method names are
// invented.

#include "heap.h"
#include "contents.h"

// MgmStopAction::Execute
void MgmStopAction::Execute()
{
    if (Link.Area)
        Link.Area->SetPlaying(false);
}

// MgmContinueAction::Execute
void MgmContinueAction::Execute()
{
    if (Link.Area)
        Link.Area->SetPlaying(true);
}
