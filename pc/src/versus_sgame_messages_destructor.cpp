// versus_sgame_messages_destructor.cpp -- the SGameMessages destructor of the Versus executable
#include "versus_build.h"
#include "versus_sgame_messages.h"

// ASGameMessages::~ASGameMessages
ASGameMessages::~ASGameMessages()
{
    ConditionalDestroy();
}
