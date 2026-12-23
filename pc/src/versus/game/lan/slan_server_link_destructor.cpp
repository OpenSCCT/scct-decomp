// slan_server_link_destructor.cpp -- the SLANServerLink destructor of the Versus executable
#include "../../build.h"
#include "slan_server_link.h"
#include "../../core/memory_operators.h"
#include "../../object/object_destroy.h"

// ASLANServerLink::~ASLANServerLink
ASLANServerLink::~ASLANServerLink()
{
    ConditionalDestroy();
}
