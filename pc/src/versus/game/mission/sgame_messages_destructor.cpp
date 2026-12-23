// sgame_messages_destructor.cpp -- the SGameMessages destructor of the Versus executable
#include "../../build.h"
#include "sgame_messages.h"
#include "../../core/memory_operators.h"
#include "../../object/object_destroy.h"

// ASGameMessages::~ASGameMessages
ASGameMessages::~ASGameMessages()
{
    ConditionalDestroy();
}
