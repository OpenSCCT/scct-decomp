// szone_tips_destructor.cpp -- the SZoneTips destructor of the Versus executable
#include "../../build.h"
#include "szone_tips.h"
#include "../../core/memory_operators.h"
#include "../../object/object_destroy.h"

// ASZoneTips::~ASZoneTips
ASZoneTips::~ASZoneTips()
{
    ConditionalDestroy();
}
