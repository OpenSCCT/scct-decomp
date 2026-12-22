// versus_trigger_group_arrays.cpp -- the arrays of nested arrays of SMagicEvent and SLift
//
// Each element of SMagicEvent.Groups and SLift.DoorsAndSwitches owns arrays, so removing an
// element destroys them first.
#include "versus_member_array_types.h"

struct FSuperEvent { BYTE unk_0[0xc]; };

struct FEventGroup {
    TArray<FSuperEvent> EventGroup;
    BYTE unk_c[0x18 - 0xc];
};

struct FDoorsAndSwitchesForOneKey {
    TArray<class AMover *> Doors;
    TArray<class ASInterrupteur *> Switches;
};

// Scaffolding for the link, not part of the unit.
void Driver_Destroy(TArray<FEventGroup> *Groups, TArray<FDoorsAndSwitchesForOneKey> *Doors,
    TArray<FElement_18> *Records)
{
    Groups->~TArray();
    Doors->~TArray();
    Records->~TArray();
}
