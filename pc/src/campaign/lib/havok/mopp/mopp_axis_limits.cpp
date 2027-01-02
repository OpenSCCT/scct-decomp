// mopp_axis_limits.cpp -- hkMoppDefaultAssembler: hands the limits of the parts of a node up to the
// node
//
// The names in this file are invented.
#include "mopp_assembler.h"

// The smaller one of two numbers.
inline int hkMin(int a, int b)
{
    return a < b ? a : b;
}

// The flag as a byte, which the program compares with a constant.
inline bool hkIsEqual(const hkBool& a, bool b)
{
    return reinterpret_cast<const char&>(a) == b;
}

// The same as in mopp_state.cpp. It stands inside its caller here.
inline void hkMoppState::setIds(const hkMoppNode* node)
{
    m_idRange = node->m_maxId - node->m_minId;
    m_numProperties = node->m_numProperties;
    for (int i = 0; i < node->m_numProperties; ++i) {
        m_propertyOffsets[i] = node->m_minProperties[i];
        m_propertyRanges[i] = node->m_maxProperties[i] - node->m_minProperties[i];
    }
}

// The same as in mopp_assembler.cpp. Both stand inside their caller here.
inline void hkMoppDefaultAssembler::clearHigh(hkMoppNode* node, int axis, const hkMoppState& state)
{
    if (axis <= 2) {
        node->getAssemblerData().m_high[axis] = 0x7fffffff;
    }
}

inline void hkMoppDefaultAssembler::clearLow(hkMoppNode* node, int axis, const hkMoppState& state)
{
    if (axis <= 2) {
        node->getAssemblerData().m_low[axis] = 0;
    }
}

// Works out the limits of all nodes. A limit that both parts would test alike moves up to the node.
void hkMoppDefaultAssembler::findLimits(hkMoppNode* node, const hkMoppState& parent,
                                        hkMoppRoundedState& state)
{
    hkMoppAssemblerData* data = &node->getAssemblerData();
    if (data->m_isAssembled) {
        return;
    }
    if (node->m_isTerminal) {
        state.round();
        setTerminalLimits(node, state);
        return;
    }
    if (hkIsEqual(data->m_rescales, true)) {
        hkMoppRescale rescale;
        findRescale(parent, state, rescale);
    }
    state.round();
    hkMoppInnerNode* inner = static_cast<hkMoppInnerNode*>(node);
    int direction = getDirectionCode(inner->m_direction);
    {
        int high;
        int low;
        findCut(inner, state, high, low);
    }
    hkMoppNode* children[2];
    hkMoppNode* right = inner->m_right;
    children[0] = right;
    children[1] = inner->m_left;
    for (int i = 0; i < 3; ++i) {
        // Retail does not use the result.
        hkMathBits::truncateToInt(m_scale(3) * m_settings.unk_04);
        data->m_low[i] = 0;
        data->m_high[i] = 0x7fffffff;
    }
    for (int j = 0; j < 2; ++j) {
        hkMoppNode* child = children[j];
        hkMoppAssemblerData* childData = &child->getAssemblerData();
        if (child) {
            hkMoppRoundedState childState(state, children[j], m_scale);
            findLimits(child, state, childState);
            if (child == right) {
                clearLow(child, direction, childState);
            } else {
                clearHigh(child, direction, childState);
            }
            for (int k = 0; k < 3; ++k) {
                int kind = childData->m_limits[k];
                if (kind == hkMoppAssemblerData::LIMITS_SHORT) {
                    if (childData->m_low[k] <= state.m_low[k]
                        && childData->m_high[k] >= state.m_high[k]) {
                        data->m_limits[k] = hkMax(hkMoppAssemblerData::LIMITS_SHORT,
                                                  data->m_limits[k]);
                        childData->m_limits[k] = hkMoppAssemblerData::LIMITS_NONE;
                    }
                } else if (kind == hkMoppAssemblerData::LIMITS_LONG) {
                    if (childData->m_low[k] <= state.m_extents[k].m_low
                        && childData->m_high[k] >= state.m_extents[k].m_high) {
                        data->m_limits[k] = hkMoppAssemblerData::LIMITS_LONG;
                        childData->m_limits[k] = hkMoppAssemblerData::LIMITS_NONE;
                    }
                }
                if (childData->m_limits[k] == hkMoppAssemblerData::LIMITS_NONE) {
                    data->m_low[k] = hkMax(data->m_low[k], childData->m_low[k]);
                    data->m_high[k] = hkMin(data->m_high[k], childData->m_high[k]);
                }
            }
        }
    }
}
