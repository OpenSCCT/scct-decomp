// page_stack_state.cpp -- the open pages of the Magma library

#include "../menus/mgm_menu_system.h"

// MgmPageStack::MgmPageStack
MgmPageStack::MgmPageStack(bool bInPlayOnShow, bool bInActive)
    : TopLevelIndex(0), bActive(bInActive), bPlayOnShow(bInPlayOnShow)
{
}

// MgmPageStack::UpdateTopLevelIndex
void MgmPageStack::UpdateTopLevelIndex()
{
    TopLevelIndex = 0;
    for (INT i = Entries.size() - 1; i >= 0; --i) {
        if (Entries[i].bTopLevel) {
            TopLevelIndex = i;
            break;
        }
    }
}
