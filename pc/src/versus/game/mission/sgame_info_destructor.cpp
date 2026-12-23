// sgame_info_destructor.cpp -- ASGameInfo's destructor
#include "../../build.h"
#include "sgame_info.h"
#include "../../core/memory_operators.h"
#include "../../object/object_destroy.h"

// ASGameInfo::~ASGameInfo
ASGameInfo::~ASGameInfo()
{
    ConditionalDestroy();
}
