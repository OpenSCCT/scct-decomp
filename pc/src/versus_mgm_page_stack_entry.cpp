// versus_mgm_page_stack_entry.cpp -- one open page of the Magma library

#include "versus_mgm_menu_system.h"

MgmPageStackEntry::MgmPageStackEntry(MgmPage *InPage, bool bInTopLevel, signed char InPriority)
    : Page(InPage), bTopLevel(bInTopLevel), Priority(InPriority)
{
}
