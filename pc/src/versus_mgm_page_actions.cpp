// versus_mgm_page_actions.cpp -- what the page actions of the Magma library do

#include "versus_mgm_globals.h"

void MgmPushPageAction::Execute()
{
    if (Link.Area) {
        GMgmMenuSystem->Pages.PushPage((MgmPage *)Link.Area, bTopLevel, Priority);
        SelectDefaultWidget((MgmPage *)Link.Area);
    }
}

void MgmPopPageAction::Execute()
{
    GMgmMenuSystem->Pages.PopPage(false, MaxPriority);
}
