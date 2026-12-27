// mgm_screen_listener_users.cpp -- scaffolding for the link, not part of any unit
//
// Compiled without /GL: a call from ordinary code keeps the constructor's ordinary calling convention, as in retail.
#include "mgm_close_screen_handler.h"

MgmCloseScreenHandler *MakeCloseScreenHandler()
{
    return new MgmCloseScreenHandler;
}
