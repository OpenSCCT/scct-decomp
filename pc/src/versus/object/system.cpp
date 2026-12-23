// system.cpp -- the USystem destructor
#include "system_object.h"
#include "../core/memory_operators.h"
#include "object_destroy.h"

// USystem::~USystem
USystem::~USystem()
{
    ConditionalDestroy();
}
