// game_info.cpp -- the destructors of the game's rules object and of its messages
#include "../../build.h"
#include "sgame_info.h"
#include "sgame_messages.h"
#include "../../core/memory_operators.h"
#include "../../object/object_destroy.h"

// ASGameInfo::~ASGameInfo
ASGameInfo::~ASGameInfo()
{
    ConditionalDestroy();
}

// ASGameMessages::~ASGameMessages
ASGameMessages::~ASGameMessages()
{
    ConditionalDestroy();
}
