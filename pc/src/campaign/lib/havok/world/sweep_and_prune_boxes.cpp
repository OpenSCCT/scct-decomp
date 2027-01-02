// sweep_and_prune_boxes.cpp -- how hkSweepAndPrune turns a box into numbers
//
// The names in this file are invented.
#include "../block_allocation.h"
#include "sweep_and_prune.h"

// The bits of four numbers.
struct hkNumberBits {
    unsigned int m_x;
    unsigned int m_y;
    unsigned int m_z;
    unsigned int m_w;
};

// FAKEMATCH: hkSweepAndPrune::convertVector (0x6f38f0), which adds its two vectors in one order
static __forceinline void hkConvertCorner(unsigned short* out, const hkVector4& a, const hkVector4& b,
    const hkVector4& scale, const hkVector4& low, const hkVector4& high)
{
    hkVector4 place;
    place.x = b.x + a.x;
    place.y = a.y + b.y;
    place.z = a.z + b.z;
    place.w = a.w + b.w;
    place.mul4(scale);
    place.setMin(place, high);
    place.setMax(place, low);
    // From 65536 on the last seven bits of a number stand behind the point.
    place.x += 65536.0f;
    place.y += 65536.0f;
    place.z += 65536.0f;
    place.w += 65536.0f;
    hkNumberBits numbers = reinterpret_cast<const hkNumberBits&>(place);
    out[0] = (unsigned short)(numbers.m_x >> 7);
    out[1] = (unsigned short)(numbers.m_y >> 7);
    out[2] = (unsigned short)(numbers.m_z >> 7);
    out[3] = (unsigned short)(numbers.m_w >> 7);
}

// Turns a box into numbers: even ones for its lower end and odd ones for its upper end. An invented name.
void hkSweepAndPrune::convertAabb(const hkAabb& aabb, Interval& out) const
{
    hkVector4 low;
    low.setAll(0.0f);
    hkVector4 high;
    high.setAll(65532.0f);
    unsigned short from[4];
    unsigned short to[4];
    hkConvertCorner(from, m_offsetLow, aabb.m_min, m_scale, low, high);
    hkConvertCorner(to, aabb.m_max, m_offsetHigh, m_scale, low, high);
    out.m_min[0] = from[0] & 0xfffe;
    out.m_min[1] = from[1] & 0xfffe;
    out.m_min[2] = from[2] & 0xfffe;
    out.m_max[0] = to[0] | 1;
    out.m_max[1] = to[1] | 1;
    out.m_max[2] = to[2] | 1;
}

// The block for the nodes or other elements of 16 bytes.
template hkSweepAndPrune::Node* hkAllocate<hkSweepAndPrune::Node>(int numElements, int use);
