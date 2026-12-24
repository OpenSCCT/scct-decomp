// singleton_registry.cpp -- frees the objects of the library that were made at their first use
//
// The names in this file are invented.
#include "singleton_registry.h"

hkSingletonRegistry* hkSingleton<hkSingletonRegistry>::s_instance;

// Enters an object and the place where the pointer to it is kept.
void hkSingletonRegistry::registerObject(hkCountedObject* object, void** instance)
{
    getInstance()->add(object, instance);
}

// Destructor: frees the objects.
hkSingletonRegistry::~hkSingletonRegistry()
{
    for (int i = 0; i < m_entries.getSize(); i++) {
        delete m_entries[i].m_object;
        *m_entries[i].m_instance = 0;
    }
}

// Makes the registry.
hkCountedObject* hkSingletonRegistry::create()
{
    return new hkSingletonRegistry;
}

static hkSingletonNode registryNode(
    hkSingletonRegistry::create, (hkCountedObject**)&hkSingletonRegistry::s_instance); // 0x111cf4c0
