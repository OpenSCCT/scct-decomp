// singleton_registry.h -- objects that exist once, are made at their first use and freed with the library
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SINGLETON_REGISTRY_H
#define CAMPAIGN_LIB_HAVOK_SINGLETON_REGISTRY_H

#include "hk_array.h"
#include "singleton.h"

// The base of an object that the start of the library makes, through a hkSingletonNode.
template<class T> class hkSingleton : public hkCountedObject {
public:
    static T* getInstance() { return s_instance; }
    // Puts another object in place of the one in use.
    static void replaceInstance(T* object)
    {
        if (s_instance) {
            s_instance->removeReference();
        }
        s_instance = object;
    }

    static T* s_instance;
};

// Knows the objects that were made at their first use, and frees them.
class hkSingletonRegistry : public hkSingleton<hkSingletonRegistry> {
public:
    struct Entry {
        hkCountedObject* m_object;
        void** m_instance;
    };

    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    virtual ~hkSingletonRegistry();

    void add(hkCountedObject* object, void** instance)
    {
        Entry entry;
        entry.m_object = object;
        entry.m_instance = instance;
        m_entries.pushBack(entry);
    }
    static void registerObject(hkCountedObject* object, void** instance);
    static hkCountedObject* create();

    hkArray<Entry> m_entries;
};

// The base of an object that is made at its first use.
template<class T> class hkLazySingleton : public hkCountedObject {
public:
    static T* getInstance()
    {
        if (!s_instance) {
            s_instance = new T;
            hkSingletonRegistry::registerObject(s_instance, (void**)&s_instance);
        }
        return s_instance;
    }

    static T* s_instance;
};

#endif // CAMPAIGN_LIB_HAVOK_SINGLETON_REGISTRY_H
