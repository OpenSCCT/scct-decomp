// versus_mgm_action_handler_accept.cpp -- shows a Magma action handler to a visitor

#include "versus_mgm_contents.h"

// MgmActionHandler::Accept
void MgmActionHandler::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitActionHandler(*this);
}
