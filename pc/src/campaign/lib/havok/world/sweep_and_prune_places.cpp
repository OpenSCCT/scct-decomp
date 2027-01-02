// sweep_and_prune_places.cpp -- how hkSweepAndPrune turns places in the world into numbers
//
// The names in this file are invented.
#include "sweep_and_prune.h"

// The bits of four numbers.
struct hkNumberBits {
    unsigned int m_x;
    unsigned int m_y;
    unsigned int m_z;
    unsigned int m_w;
};

// Finds the first end from first on that is not less than a value. An invented name.
hkSweepAndPrune::EndPoint* hkSweepAndPrune::Axis::findPosition(EndPoint* first, EndPoint* last, unsigned short value)
{
    while (last - first > 16) {
        EndPoint* middle = first + ((last - first) >> 1);
        if (middle->m_value < value) {
            first = middle;
        } else {
            last = middle;
        }
    }
    while (first->m_value < value) {
        ++first;
    }
    return first;
}

// Moves the borders of the world. An invented name.
void hkSweepAndPrune::moveWorld(const hkVector4& offset, hkVector4& actualOffset, hkArray<unsigned int>& objects)
{
    hkVector4 back;
    back.setNeg4(offset);
    hkVector4 moved;
    shift(back, moved, objects);
    m_offsetLow.add(moved);
    hkVector4 half;
    half.set(1.0f / m_scale.x, 1.0f / m_scale.y, 1.0f / m_scale.z);
    m_offsetHigh.setAdd(m_offsetLow, half);
    actualOffset.setNeg4(moved);
}

// Turns a place in the world into numbers. An invented name.
__forceinline void hkSweepAndPrune::convertVector(unsigned short* out, const hkVector4& offset, const hkVector4& v,
    const hkVector4& scale, const hkVector4& low, const hkVector4& high)
{
    hkVector4 place;
    place.setAdd(offset, v);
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

// Turns a point into numbers. An invented name.
void hkSweepAndPrune::convertPoint(const hkVector4& point, int* out) const
{
    hkVector4 low;
    low.setAll(0.0f);
    hkVector4 high;
    high.setAll(65531.0f);
    __declspec(align(16)) unsigned short place[4];
    convertVector(place, m_offsetLow, point, m_scale, low, high);
    out[0] = place[0];
    out[1] = place[1];
    out[2] = place[2];
    out[3] = place[3];
}
