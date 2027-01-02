// sweep_and_prune_positions.cpp -- the bits and positions that hkSweepAndPrune keeps when boxes come and go
//
// The names in this file are invented.
#include "sweep_and_prune.h"

typedef hkSweepAndPrune::Node Node;

// What each position of a node is compared with.
struct __declspec(align(16)) hkNodeLimits : public Node {
    hkNodeLimits() {}
};

// Changes a bit of a list of bits. An invented name.
void __fastcall hkFlipBit(int bit, unsigned int* bits)
{
    int index = bit >> 5;
    unsigned int mask = 1 << (bit & 31);
    bits[index] ^= mask;
}

// Sets a bit of a list of bits to zero. An invented name.
void __fastcall hkClearBit(int bit, unsigned int* bits)
{
    int index = bit >> 5;
    unsigned int mask = 1 << (bit & 31);
    bits[index] &= ~mask;
}

// Counts how many of two positions lie below a value. An invented name.
__forceinline int __fastcall hkCountBelow(int a, unsigned short value, int b)
{
    return ((a - value) >> 15 & 1) + ((b - value) >> 15 & 1);
}

// Moves the positions of all nodes past the two ends of a new one. An invented name.
void hkSweepAndPrune::updateAfterInsert(Node* nodes, int numNodes, const Node& node) const
{
    hkNodeLimits lower;
    hkNodeLimits upper;
    lower.m_minX = node.m_minX - 1;
    lower.m_maxX = node.m_minX - 1;
    lower.m_minY = node.m_minY - 1;
    lower.m_maxY = node.m_minY - 1;
    lower.m_minZ = node.m_minZ - 1;
    lower.m_maxZ = node.m_minZ - 1;
    upper.m_minX = node.m_maxX - 2;
    upper.m_maxX = node.m_maxX - 2;
    upper.m_minY = node.m_maxY - 2;
    upper.m_maxY = node.m_maxY - 2;
    upper.m_minZ = node.m_maxZ - 2;
    upper.m_maxZ = node.m_maxZ - 2;
    Node* end = nodes + numNodes;
    for (Node* other = nodes; other < end; ++other) {
        other->m_minX += hkCountBelow(lower.m_minX, other->m_minX, upper.m_minX);
        other->m_minY += hkCountBelow(lower.m_minY, other->m_minY, upper.m_minY);
        other->m_maxX += hkCountBelow(lower.m_maxX, other->m_maxX, upper.m_maxX);
        other->m_maxY += hkCountBelow(lower.m_maxY, other->m_maxY, upper.m_maxY);
        other->m_minZ += hkCountBelow(lower.m_minZ, other->m_minZ, upper.m_minZ);
        other->m_maxZ += hkCountBelow(lower.m_maxZ, other->m_maxZ, upper.m_maxZ);
    }
}

// Moves the positions of all nodes back after the two ends of a node are gone. An invented name.
void hkSweepAndPrune::updateAfterRemove(Node* nodes, int numNodes, const Node& node) const
{
    hkNodeLimits lower;
    hkNodeLimits upper;
    lower.m_minX = node.m_minX;
    lower.m_maxX = node.m_minX;
    lower.m_minY = node.m_minY;
    lower.m_maxY = node.m_minY;
    lower.m_minZ = node.m_minZ;
    lower.m_maxZ = node.m_minZ;
    upper.m_minX = node.m_maxX;
    upper.m_maxX = node.m_maxX;
    upper.m_minY = node.m_maxY;
    upper.m_maxY = node.m_maxY;
    upper.m_minZ = node.m_maxZ;
    upper.m_maxZ = node.m_maxZ;
    Node* end = nodes + numNodes;
    for (Node* other = nodes; other < end; ++other) {
        other->m_minX -= hkCountBelow(lower.m_minX, other->m_minX, upper.m_minX);
        other->m_maxX -= hkCountBelow(lower.m_maxX, other->m_maxX, upper.m_maxX);
        other->m_minY -= hkCountBelow(lower.m_minY, other->m_minY, upper.m_minY);
        other->m_maxY -= hkCountBelow(lower.m_maxY, other->m_maxY, upper.m_maxY);
        other->m_minZ -= hkCountBelow(lower.m_minZ, other->m_minZ, upper.m_minZ);
        other->m_maxZ -= hkCountBelow(lower.m_maxZ, other->m_maxZ, upper.m_maxZ);
    }
}
