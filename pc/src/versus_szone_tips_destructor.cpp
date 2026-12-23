// versus_szone_tips_destructor.cpp -- the SZoneTips destructor of the Versus executable
#include "versus_build.h"
#include "versus_szone_tips.h"
#include "versus_memory_operators.h"

// ASZoneTips::~ASZoneTips
ASZoneTips::~ASZoneTips()
{
    ConditionalDestroy();
}
