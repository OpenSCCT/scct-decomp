// havok_points.cpp -- the memory of the points that the physics give to a hull
#include "../lib/havok/havok_base.h"

// A point of a hull. The name is invented.
class hkPoint {
public:
    void *operator new[](unsigned int Size);

    hkReal m_quad[4];
};

// hkPoint::operator new[]: memory from Havok's own store
void *hkPoint::operator new[](unsigned int Size)
{
    return hkMemoryInstance->allocate(Size, HK_USE_MATH);
}
