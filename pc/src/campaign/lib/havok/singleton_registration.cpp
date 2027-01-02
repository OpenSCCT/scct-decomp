// singleton_registration.cpp -- enters an object that was made at its first use
//
// The names in this file are invented.
#include "singleton_registry.h"

// Enters an object and the place where the pointer to it is kept.
void hkSingletonRegistry::registerObject(hkCountedObject* object, void** instance)
{
    getInstance()->add(object, instance);
}
