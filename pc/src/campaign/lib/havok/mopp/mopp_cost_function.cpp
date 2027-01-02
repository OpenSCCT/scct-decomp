// mopp_cost_function.cpp -- hkMoppDefaultCostFunction: what a cut costs in all
//
// The names in this file are invented.
#include "mopp_cost_function.h"

// Retail has these inline functions once each, apart from their callers.
hkReal (hkMoppDefaultCostFunction::*hkMoppGetOverlapCost)(const hkMoppCut&)
    = &hkMoppDefaultCostFunction::getOverlapCost;
hkReal (hkMoppDefaultCostFunction::*hkMoppGetWidthCost)(const hkMoppCut&)
    = &hkMoppDefaultCostFunction::getWidthCost;
hkReal (hkMoppDefaultCostFunction::*hkMoppGetIdCost)(const hkMoppCut&)
    = &hkMoppDefaultCostFunction::getIdCost;
void (hkMoppDefaultCostFunction::*hkMoppSetCostSettings)(const hkMoppCostSettings&)
    = &hkMoppDefaultCostFunction::setSettings;

// Takes a copy of the weights.
hkMoppDefaultCostFunction::hkMoppDefaultCostFunction(const hkMoppCostSettings& settings)
    : m_settings(0)
{
    m_settings = settings;
}

// What a cut along a direction costs more than one along an axis.
hkReal hkMoppDefaultCostFunction::getDirectionCost(const hkMoppCut& cut)
{
    return cut.m_direction->m_cost;
}

// What a cut costs at least, whatever its left part is.
hkReal hkMoppDefaultCostFunction::getRightCost(const hkMoppCut& cut)
{
    hkMoppCosts costs;
    costs.m_rightBalance = getRightBalanceCost(cut);
    costs.unk_08 = getDirectionCost(cut);
    costs.unk_20 = getIdCost(cut);
    return costs.m_rightBalance + costs.unk_08 + costs.unk_20;
}

// What the left part adds to that.
hkReal hkMoppDefaultCostFunction::getLeftCost(const hkMoppCut& cut)
{
    hkMoppCosts costs;
    costs.m_leftBalance = getLeftBalanceCost(cut);
    costs.m_numbers = getNumberCost(cut);
    costs.m_overlap = getOverlapCost(cut);
    costs.m_width = getWidthCost(cut);
    return costs.m_overlap + costs.m_width + costs.m_numbers + costs.m_leftBalance;
}

// Notes the single costs in a node.
void hkMoppDefaultCostFunction::getCosts(const hkMoppCut& cut, hkMoppCosts& costs)
{
    costs.m_rightBalance = getRightBalanceCost(cut);
    costs.m_leftBalance = getLeftBalanceCost(cut);
    costs.m_numbers = getNumberCost(cut);
    costs.m_overlap = getOverlapCost(cut);
    costs.m_width = getWidthCost(cut);
    costs.m_min = cut.m_min;
    costs.m_max = cut.m_max;
}
