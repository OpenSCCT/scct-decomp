// versus_system_destructor.cpp -- the USystem destructor
#include "versus_system_object.h"
#include "versus_memory_operators.h"

// USystem::~USystem
USystem::~USystem()
{
    ConditionalDestroy();
}
