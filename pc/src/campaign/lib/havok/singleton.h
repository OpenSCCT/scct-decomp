// singleton.h -- the list of objects that exist once and are made by the start of the library. Invented names.
//
// The library's texts hkVector4Zero_SINGLETON and hkFakeRigidBodyDeactivator_SINGLETON name two of these objects.
#ifndef CAMPAIGN_LIB_HAVOK_SINGLETON_H
#define CAMPAIGN_LIB_HAVOK_SINGLETON_H

#include "havok_base.h"

// One entry of the list: how the object is made and where the pointer to it is kept.
class hkSingletonNode {
public:
    typedef hkCountedObject* (*CreateFunction)();

    hkSingletonNode(CreateFunction create, hkCountedObject** instance);

    CreateFunction m_create;
    hkSingletonNode* m_next;
    hkCountedObject** m_instance;
};

// 0x1131b450: the first entry.
extern hkSingletonNode* hkSingletonList;

#endif // CAMPAIGN_LIB_HAVOK_SINGLETON_H
