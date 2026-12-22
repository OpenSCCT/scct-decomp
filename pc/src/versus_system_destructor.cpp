// versus_system_destructor.cpp -- the USystem destructor
#include "versus_system_object.h"

// USystem::~USystem
USystem::~USystem()
{
    ConditionalDestroy();
}
