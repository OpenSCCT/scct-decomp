// box_bounds.h -- helpers for boxes: signs, comparisons and the bounds of a turned box
//
// The names are invented.
//
// VIEW: parts of hkVector4, to be joined with hk_math.h.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_BOX_BOUNDS_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_BOX_BOUNDS_H

#include "../aabb.h"

// The box along the axes of the world around a turned box with a margin.
void hkGetBoxBounds(const hkTransform& transform, const hkVector4& halfExtents, hkReal margin, hkAabb& aabb); // 0x5095f0
// The same for a box whose middle lies elsewhere.
void hkGetBoxBounds(const hkTransform& transform, const hkVector4& halfExtents, const hkVector4& center, hkReal margin,
                    hkAabb& aabb); // 0x50adf0

// The box around vertices that lie some bytes apart.
void hkFindVertexBounds(const hkReal* vertices, int numVertices, int stride, hkAabb& aabb); // 0x53bea0

// Flips the sign of each number whose partner is negative.
__forceinline void hkFlipSigns(hkVector4& vector, const hkVector4& signs)
{
    *reinterpret_cast<unsigned int*>(&vector.x) ^= *reinterpret_cast<const unsigned int*>(&signs.x) & 0x80000000;
    *reinterpret_cast<unsigned int*>(&vector.y) ^= *reinterpret_cast<const unsigned int*>(&signs.y) & 0x80000000;
    *reinterpret_cast<unsigned int*>(&vector.z) ^= *reinterpret_cast<const unsigned int*>(&signs.z) & 0x80000000;
    *reinterpret_cast<unsigned int*>(&vector.w) ^= *reinterpret_cast<const unsigned int*>(&signs.w) & 0x80000000;
}

// A bit for each number below zero: 8 for x, 4 for y, 2 for z and 1 for w.
__forceinline int hkGetNegativeMask(const hkVector4& vector)
{
    bool lessX = vector.x < 0.0f;
    bool lessY = vector.y < 0.0f;
    bool lessZ = vector.z < 0.0f;
    bool lessW = vector.w < 0.0f;
    return lessX * 8 | lessY * 4 | lessZ * 2 | lessW;
}

// A bit for each number that is not larger than its partner, in the same order.
__forceinline int hkGetLessOrEqualMask(const hkVector4& vector, const hkVector4& other)
{
    bool lessX = vector.x <= other.x;
    bool lessY = vector.y <= other.y;
    bool lessZ = vector.z <= other.z;
    bool lessW = vector.w <= other.w;
    return lessX * 8 | lessY * 4 | lessZ * 2 | lessW;
}

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_BOX_BOUNDS_H
