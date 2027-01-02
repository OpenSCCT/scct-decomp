// vector_functions.cpp -- short functions for vectors that the image has on their own beside their copies in the shapes
//
// The names are invented.
#include "box_bounds.h"

// VIEW: functions of hkVector4, to be joined with hk_math.h.
struct hkVectorFunctions : public hkVector4 {
    void setAllTo(hkReal value);
    void setAllTo(const hkReal* numbers, int index);
    int getLessOrEqualMask(const hkVector4& other) const;
    int getNegativeMask() const;
    hkReal getPlaneDistance(const hkVector4& point) const;
};

// Sets all four numbers to the same value.
void hkVectorFunctions::setAllTo(hkReal value)
{
    x = value;
    y = value;
    z = value;
    w = value;
}

// Sets all four numbers to one of a row of numbers.
void hkVectorFunctions::setAllTo(const hkReal* numbers, int index)
{
    hkReal value = numbers[index];
    x = value;
    y = value;
    z = value;
    w = value;
}

// A bit for each number that is not larger than its partner: 8 for x, 4 for y, 2 for z and 1 for w.
int hkVectorFunctions::getLessOrEqualMask(const hkVector4& other) const
{
    bool lessX = x <= other.x;
    bool lessY = y <= other.y;
    bool lessZ = z <= other.z;
    bool lessW = w <= other.w;
    return lessX * 8 | lessY * 4 | lessZ * 2 | lessW;
}

// A bit for each number below zero, in the same order.
int hkVectorFunctions::getNegativeMask() const
{
    bool lessX = x < 0.0f;
    bool lessY = y < 0.0f;
    bool lessZ = z < 0.0f;
    bool lessW = w < 0.0f;
    return lessX * 8 | lessY * 4 | lessZ * 2 | lessW;
}

// Returns how far a point lies outside of this plane. The last number of the plane is its distance from the origin.
hkReal hkVectorFunctions::getPlaneDistance(const hkVector4& point) const
{
    return dot3(point) + w;
}

#pragma inline_depth(0)
// Makes the compiler give out hkFlipSigns on its own. This function is not part of the image.
void hkKeepVectorFunctions(hkVector4& a, const hkVector4& b)
{
    hkFlipSigns(a, b);
}
#pragma inline_depth()
