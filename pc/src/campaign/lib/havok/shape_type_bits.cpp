// shape_type_bits.cpp -- as what the dispatcher may also treat a type of shape
//
// The names are invented.
#include "havok_base.h"

// VIEW: part of hkCollisionDispatcher, to be joined with collision_dispatcher.h
class hkCollisionDispatcher {
public:
    hkBool isAlsoType(int type, int otherType) const;

    unsigned char unk_00[0x10c];
    // One bit for each other type.
    int m_otherTypes[32];
};

// Whether a shape of a type also counts as one of another type.
hkBool hkCollisionDispatcher::isAlsoType(int type, int otherType) const
{
    return (m_otherTypes[type] & (1 << otherType)) != 0;
}
