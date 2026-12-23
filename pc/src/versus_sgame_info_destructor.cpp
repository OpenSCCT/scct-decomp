// versus_sgame_info_destructor.cpp -- the SGameInfo destructor of the Versus executable
#include "versus_build.h"
#include "versus_sgame_info.h"
#include "versus_memory_operators.h"

// ASGameInfo::~ASGameInfo
ASGameInfo::~ASGameInfo()
{
    ConditionalDestroy();
}
