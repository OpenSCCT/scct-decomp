// action_lists.cpp -- the actions a Magma handler runs for each event

#include "heap.h"
#include "children.h"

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
