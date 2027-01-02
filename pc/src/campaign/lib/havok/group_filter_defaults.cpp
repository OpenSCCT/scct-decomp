// group_filter_defaults.cpp -- the default values of the group filter
//
// The names of the functions are invented.
#include "collision_filters.h"
#include "cinfo_functions.h"
#include "text_string.h"

// No group collides with another at first.
extern const unsigned int hkNoGroupCollisions[32]; // 0x1114e9c0

// Constructor: no group collides.
hkGroupCollisionFilter::Cinfo::Cinfo()
{
    m_noGroupCollisionEnabled = true;
    hkString::copyMemory(m_collisionGroups, hkNoGroupCollisions, sizeof(m_collisionGroups));
}

template void hkCinfoFunctionsOf<hkGroupCollisionFilter>::initCinfoFunc(void* cinfo);
