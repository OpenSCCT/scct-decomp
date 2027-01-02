// mopp_assembler.cpp -- hkMoppDefaultAssembler: what it notes down about the nodes of a tree of
// boxes
//
// The names in this file are invented.
#include "mopp_assembler.h"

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

// The same as a member.
int hkMoppDefaultAssembler::getNumBits(unsigned int value) const
{
    return countBits(value);
}

// Gives the parts of a node back to their owner.
void hkMoppDefaultAssembler::releaseChildren(hkMoppNode* node)
{
    hkMoppInnerNode* inner = static_cast<hkMoppInnerNode*>(node);
    if (!inner->m_isTerminal) {
        m_owner->release(inner->m_left);
        m_owner->release(inner->m_right);
        inner->m_left = 0;
        inner->m_right = 0;
    }
}

// By how many bits the steps have to become smaller for a part of a node.
int hkMoppDefaultAssembler::getRescaleShift(const hkMoppState& parent,
                                            const hkMoppState& state) const
{
    return parent.m_shift - state.m_numBits + 8;
}

// Whether smaller steps are worth an instruction of their own.
hkBool hkMoppDefaultAssembler::needsRescale(const hkMoppNode* node, const hkMoppState& parent,
                                            const hkMoppState& state) const
{
    if (parent.m_shift - state.m_numBits + 8 > 2) {
        return true;
    }
    return false;
}

// Notes that the program of a node and of all above it is needed.
void hkMoppDefaultAssembler::markNeeded(hkMoppNode* node)
{
    while (node && !node->getAssemblerData().m_isNeeded) {
        node->getAssemblerData().m_isNeeded = true;
        node = node->m_parent;
    }
}

// Takes the upper limit of an axis away. The fourth and later directions have none.
void hkMoppDefaultAssembler::clearHigh(hkMoppNode* node, int axis, const hkMoppState& state)
{
    if (axis <= 2) {
        node->getAssemblerData().m_high[axis] = 0x7fffffff;
    }
}

// Takes the lower limit of an axis away.
void hkMoppDefaultAssembler::clearLow(hkMoppNode* node, int axis, const hkMoppState& state)
{
    if (axis <= 2) {
        node->getAssemblerData().m_low[axis] = 0;
    }
}

// Whether the program of a node can be written now.
hkBool hkMoppDefaultAssembler::mayAssemble(const hkMoppNode* node, const hkMoppState& state) const
{
    if (node->m_numPrimitives < 22) {
        return true;
    }
    if (state.m_depth > m_maxDepth) {
        return true;
    }
    return false;
}

// Whether smaller steps are possible for a part of a node, and which.
void hkMoppDefaultAssembler::findRescale(const hkMoppState& parent, hkMoppState& state,
                                         hkMoppRescale& rescale)
{
    int shift = parent.m_shift - state.m_numBits + 8;
    rescale.m_isUsed = false;
    if (shift > 0) {
        if (shift >= 4) {
            shift = 4;
        }
    again:
        state.m_shift = parent.m_shift - shift;
        for (int i = 0; i < 3; ++i) {
            int offset = parent.m_offsets[i];
            int step = (state.m_extents[i].m_low - offset) >> parent.m_shift;
            state.m_offsets[i] = (step << parent.m_shift) + offset;
            rescale.m_offsets[i] = step;
            if ((state.m_extents[i].m_high - state.m_offsets[i]) >> state.m_shift >= 0xff) {
                --shift;
                goto again;
            }
        }
        rescale.m_shift = shift;
        rescale.m_isUsed = true;
    } else {
        state.m_shift = parent.m_shift;
        state.m_offsets[0] = parent.m_offsets[0];
        state.m_offsets[1] = parent.m_offsets[1];
        state.m_offsets[2] = parent.m_offsets[2];
    }
}

// The corner of the whole box and how many steps a unit has.
void hkMoppDefaultAssembler::findScale(const hkMoppNode* root, hkVector4& scale) const
{
    scale.set(root->m_extents[0].m_min, root->m_extents[1].m_min, root->m_extents[2].m_min);
    hkReal size = 0.0f;
    for (int i = 0; i < 3; ++i) {
        size = hkMax(size, root->m_extents[i].m_max - root->m_extents[i].m_min);
    }
    scale(3) = 65536.0f * (254.0f / size);
}

// Takes over the settings.
void hkMoppDefaultAssembler::setSettings(const hkMoppAssemblerSettings& settings)
{
    m_settings = settings;
}
