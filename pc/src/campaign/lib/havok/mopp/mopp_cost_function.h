// mopp_cost_function.h -- hkMoppDefaultCostFunction, which tells how good a cut of a box is
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_MOPP_COST_FUNCTION_H
#define CAMPAIGN_LIB_HAVOK_MOPP_MOPP_COST_FUNCTION_H

#include "mopp_splitter.h"

// How much the single reasons weigh. A size above the last number counts like it.
struct hkMoppCostSettings {
    explicit hkMoppCostSettings(int level); // 0x511430

    hkReal m_overlap;
    hkReal m_width;
    hkReal m_numbers;
    hkReal m_balance;
    hkReal m_ids;
    hkReal m_maxSize;
};

class hkMoppDefaultCostFunction : public hkMoppCostFunction {
public:
    explicit hkMoppDefaultCostFunction(const hkMoppCostSettings& settings); // 0x5404f0

    virtual hkReal getRightCost(const hkMoppCut& cut);              // 0x540570
    virtual hkReal getLeftCost(const hkMoppCut& cut);               // 0x5405d0
    virtual hkReal getDirectionCost(const hkMoppCut& cut);          // 0x540330
    virtual void getCosts(const hkMoppCut& cut, hkMoppCosts& costs); // 0x540620

    // For the shapes that are in both parts. 0x540280
    hkReal getOverlapCost(const hkMoppCut& cut)
    {
        return cut.m_numOverlapping * cut.m_invNumPrimitives * m_settings.m_overlap * 5.0f;
    }
    // For the length that both parts cover. 0x5402a0
    hkReal getWidthCost(const hkMoppCut& cut)
    {
        return (cut.m_leftMax - cut.m_rightMin) * cut.m_invSize * m_settings.m_width;
    }
    // Less than nothing where the numbers of the shapes lie close together. 0x5402c0
    hkReal getIdCost(const hkMoppCut& cut)
    {
        int numIds = cut.m_maxId - cut.m_minId;
        if (numIds < 16) {
            return m_settings.m_ids * -0.03f;
        }
        return 0.0f;
    }
    void setSettings(const hkMoppCostSettings& settings) { m_settings = settings; } // 0x5402f0
    // For parts with different numbers of shapes, and for parts of different lengths.
    hkReal getNumberCost(const hkMoppCut& cut);       // 0x540370
    hkReal getRightBalanceCost(const hkMoppCut& cut); // 0x5403d0
    hkReal getLeftBalanceCost(const hkMoppCut& cut);  // 0x540460

    hkMoppCostSettings m_settings;
};

#endif // CAMPAIGN_LIB_HAVOK_MOPP_MOPP_COST_FUNCTION_H
