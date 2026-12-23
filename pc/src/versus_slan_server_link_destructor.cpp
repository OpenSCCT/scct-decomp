// versus_slan_server_link_destructor.cpp -- the SLANServerLink destructor of the Versus executable
#include "versus_build.h"
#include "versus_slan_server_link.h"
#include "versus_memory_operators.h"

// ASLANServerLink::~ASLANServerLink
ASLANServerLink::~ASLANServerLink()
{
    ConditionalDestroy();
}
