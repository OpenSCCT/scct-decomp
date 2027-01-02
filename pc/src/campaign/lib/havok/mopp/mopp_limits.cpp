// mopp_limits.cpp -- hkMoppDefaultAssembler: which limits of the boxes get into the program
//
// The names in this file are invented.
#include "mopp_assembler.h"

// A distance in steps.
static inline int toSteps(hkReal factor, hkReal distance)
{
    return hkMathBits::truncateToInt(factor * distance);
}

// The smaller one of two numbers. The name is invented.
inline int hkMin(int a, int b)
{
    return a < b ? a : b;
}

// The flag as a byte, which the program compares with a constant.
inline bool hkIsEqual(const hkBool& a, bool b)
{
    return reinterpret_cast<const char&>(a) == b;
}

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

// The limits of a shape, wider by its tolerance.
void hkMoppDefaultAssembler::setTerminalLimits(hkMoppNode* node, hkMoppRoundedState& state)
{
    hkMoppAssemblerData& data = node->getAssemblerData();
    for (int i = 0; i < 3; ++i) {
        hkReal size = node->m_extents[i].m_max - node->m_extents[i].m_min;
        hkReal step = (1 << state.m_shift) / m_scale(3);
        hkReal tolerance = m_settings.unk_08;
        step = hkMax(step, tolerance);
        hkReal limit = m_settings.m_tolerance(i);
        if (size < limit) {
            step = hkMin(step, limit);
        }
        int extra = toSteps(m_scale(3), step);
        int high = state.m_extents[i].m_high;
        int low = state.m_extents[i].m_low;
        data.m_low[i] = low - extra;
        data.m_high[i] = high + extra + 1;
    }
}

// Lets a part of a node change the steps when that saves bits.
static __forceinline void chooseRescale(const hkMoppAssemblerData& data, hkMoppNode* child,
                                        int bits, int numBits, int& result)
{
    if (child) {
        hkMoppAssemblerData& childData = child->getAssemblerData();
        if (data.m_isNeeded) {
            if (!childData.m_isNeeded && bits < result) {
                childData.m_rescales = true;
            }
        } else {
            if (bits < numBits) {
                childData.m_rescales = true;
            }
        }
        if (!childData.m_rescales) {
            result = hkMin(result, bits);
        }
    }
}

// Chooses for each axis of a shape how its limits get into the program, and where the steps change.
// Returns how many bits the steps below the node need.
int hkMoppDefaultAssembler::findLimitKinds(hkMoppNode* node, const hkMoppState& parent,
                                           hkMoppState& state)
{
    int numBits = state.m_numBits;
    hkMoppAssemblerData& data = node->getAssemblerData();
    if (node->m_isTerminal) {
        hkReal best = m_settings.unk_08;
        for (int i = 0; i < 3; ++i) {
            if (!data.m_isNeeded) {
                data.m_limits[i] = hkMoppAssemblerData::LIMITS_SHORT;
            }
            hkReal tolerance = m_settings.m_tolerance(i);
            hkReal size = node->m_extents[i].m_max - node->m_extents[i].m_min;
            if (size < tolerance && tolerance < best) {
                if (toSteps(m_scale(3), tolerance) << 7 >= 1 << numBits) {
                    best = tolerance;
                } else if (!data.m_isNeeded) {
                    data.m_limits[i] = hkMoppAssemblerData::LIMITS_LONG;
                }
            }
        }
        int bits = countBits(toSteps(0.9f * m_scale(3), best)) + 6;
        if (bits > numBits) {
            return bits;
        }
        return numBits;
    }
    if (!data.m_isNeeded && state.m_depth < unk_18 && parent.m_shift - numBits + 8 > 2) {
        data.m_rescales = true;
    }
    if (hkIsEqual(data.m_rescales, true)) {
        hkMoppRescale rescale;
        findRescale(parent, state, rescale);
    }
    hkMoppInnerNode* inner = static_cast<hkMoppInnerNode*>(node);
    hkMoppNode* children[2];
    int bits[2];
    bits[0] = -1;
    bits[1] = -1;
    int minBits = 0x7fffffff;
    children[0] = inner->m_left;
    children[1] = inner->m_right;
    for (int i = 1; i >= 0; --i) {
        if (children[i]) {
            hkMoppState child(state, children[i], m_scale);
            bits[i] = findLimitKinds(children[i], state, child);
            minBits = hkMin(minBits, child.m_numBits);
        }
    }
    int result = hkMin(numBits + 2, minBits + 2);
    chooseRescale(data, children[0], bits[0], numBits, result);
    chooseRescale(data, children[1], bits[1], numBits, result);
    return result;
}
