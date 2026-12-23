// versus_mgm_action_lists.cpp -- the actions a Magma handler runs for each event

#include "versus_mgm_heap.h"
#include "versus_mgm_children.h"

// MgmActionHandler::GetNumActions
INT MgmActionHandler::GetNumActions(INT Event) const
{
    return Actions[Event].size();
}

// MgmActionHandler::GetAction
MgmAction *MgmActionHandler::GetAction(INT Index, INT Event) const
{
    MgmActionVector::const_iterator It = Actions[Event].begin();
    It += Index;
    return *It;
}

// MgmPopPageAction::MgmPopPageAction
MgmPopPageAction::MgmPopPageAction()
    : MaxPriority(0)
{
}
