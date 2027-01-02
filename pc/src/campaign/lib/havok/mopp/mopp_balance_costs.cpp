// mopp_balance_costs.cpp -- hkMoppDefaultCostFunction: what it costs when the parts are not alike
//
// The functions stand apart from their callers, which do not know which registers they leave alone.
// The names in this file are invented.
#include "mopp_cost_function.h"

// For parts with different numbers of shapes. Near the root only large differences count.
hkReal hkMoppDefaultCostFunction::getNumberCost(const hkMoppCut& cut)
{
    int difference = cut.m_index - cut.m_numRight;
    hkReal part = static_cast<hkReal>(fabs(static_cast<hkReal>(difference)))
        * cut.m_invNumPrimitives;
    if (cut.m_depth < cut.m_numLevels) {
        part = (part - 0.75f) * 6.0f;
        if (part < 0.0f) {
            return 0.0f;
        }
    } else {
        part = part * part;
    }
    part = part * part * part * part;
    return part * m_settings.m_numbers;
}

// For a right part that begins beyond the middle.
hkReal hkMoppDefaultCostFunction::getRightBalanceCost(const hkMoppCut& cut)
{
    hkReal middle = (cut.m_max + cut.m_min) * 0.5f;
    hkReal offset = cut.m_rightMin - middle;
    hkReal factor;
    if (cut.m_depth < cut.m_numLevels) {
        hkReal size = cut.m_max - cut.m_min;
        factor = 1.0f / (size + hkMin(m_settings.m_maxSize, size));
    } else {
        factor = cut.m_invSize;
    }
    offset *= factor;
    if (offset < 0.0f) {
        return 0.0f;
    }
    hkReal square = offset * offset;
    hkReal fourth = square * square;
    hkReal eighth = fourth * fourth;
    return (eighth * 1500.0f + fourth * 3.0f + square * 2.9f) * m_settings.m_balance;
}

// For a left part that ends before the middle.
hkReal hkMoppDefaultCostFunction::getLeftBalanceCost(const hkMoppCut& cut)
{
    hkReal middle = (cut.m_max + cut.m_min) * 0.5f;
    hkReal offset = cut.m_leftMax - middle;
    hkReal factor;
    if (cut.m_depth < cut.m_numLevels) {
        hkReal size = cut.m_max - cut.m_min;
        factor = 1.0f / (size + hkMin(m_settings.m_maxSize, size));
    } else {
        factor = cut.m_invSize;
    }
    offset *= factor;
    if (offset > 0.0f) {
        return 0.0f;
    }
    hkReal square = offset * offset;
    hkReal fourth = square * square;
    hkReal eighth = fourth * fourth;
    return (eighth * 1500.0f + fourth * 3.0f + square * 2.9f) * m_settings.m_balance;
}
