// page_stack_entry.cpp -- one open page of the Magma library

#include "../menus/mgm_menu_system.h"

// MgmPageStackEntry::MgmPageStackEntry
MgmPageStackEntry::MgmPageStackEntry(MgmPage *InPage, bool bInTopLevel, signed char InPriority)
    : Page(InPage), bTopLevel(bInTopLevel), Priority(InPriority)
{
}
