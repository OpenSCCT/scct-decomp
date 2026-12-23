// sgame_info_destructor.cpp -- the SGameInfo destructor of the Versus executable
#include "../../build.h"
#include "sgame_info.h"
#include "../../core/memory_operators.h"
#include "../../object/object_destroy.h"

// ASGameInfo::~ASGameInfo
ASGameInfo::~ASGameInfo()
{
    ConditionalDestroy();
}
