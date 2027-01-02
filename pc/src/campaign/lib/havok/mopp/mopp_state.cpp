// mopp_state.cpp -- hkMoppState, where the program of a tree of boxes stands when it comes to a
// node
//
// The names in this file are invented.
#include "mopp_assembler.h"

hkMoppDirection hkMoppDirections[13];

// How many bits a number has.
static inline int countBits(unsigned int value)
{
    int numBits = 0;
    while (value != 0) {
        value >>= 1;
        ++numBits;
    }
    return numBits;
}

// A distance from a corner in whole steps.
static inline int toSteps(hkReal distance, hkReal factor)
{
    return hkMathBits::truncateToInt(hkMathBits::floor(distance * factor));
}

// The numbers and the properties of the shapes below a node.
void hkMoppState::setIds(const hkMoppNode* node)
{
    m_idRange = node->m_maxId - node->m_minId;
    m_numProperties = node->m_numProperties;
    for (int i = 0; i < node->m_numProperties; ++i) {
        m_propertyOffsets[i] = node->m_minProperties[i];
        m_propertyRanges[i] = node->m_maxProperties[i] - node->m_minProperties[i];
    }
}

// The box of a node in whole steps.
void hkMoppState::setExtents(const hkMoppNode* node, const hkVector4& scale)
{
    int maxSize = 0;
    for (int i = 0; i < 3; ++i) {
        m_extents[i].m_low = toSteps(node->m_extents[i].m_min - scale(i), scale(3));
        m_extents[i].m_high = toSteps(node->m_extents[i].m_max - scale(i), scale(3)) + 1;
        maxSize = hkMax(maxSize, m_extents[i].m_high - m_extents[i].m_low);
    }
}

// The longest side of the box.
int hkMoppState::getMaxExtent() const
{
    int size = m_extents[0].m_high - m_extents[0].m_low;
    size = hkMax(size, m_extents[1].m_high - m_extents[1].m_low);
    return hkMax(size, m_extents[2].m_high - m_extents[2].m_low);
}

// How many bits the longest side needs, with some room.
void hkMoppState::findNumBits()
{
    int size = m_extents[0].m_high - m_extents[0].m_low;
    size = hkMax(size, m_extents[1].m_high - m_extents[1].m_low);
    size = hkMax(size, m_extents[2].m_high - m_extents[2].m_low);
    int step = 1 << (countBits(size) - 4);
    int numBits = -1;
    for (int i = 0; i < 3; ++i) {
        numBits = hkMax(countBits(size + step), numBits);
    }
    if (numBits > 24) {
        numBits = 24;
    }
    m_numBits = numBits;
}

// Makes the four kinds of states. Retail has the constructors as functions of their own.
void hkMakeMoppStates(hkMoppState* states, hkMoppRoundedState* rounded, const hkMoppNode* node,
                      const hkVector4& scale)
{
    states[0] = hkMoppState(node, scale);
    states[1] = hkMoppState(states[0], node, scale);
    rounded[0] = hkMoppRoundedState(node, scale);
    rounded[1] = hkMoppRoundedState(states[0], node, scale);
}
