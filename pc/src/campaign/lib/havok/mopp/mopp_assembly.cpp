// mopp_assembly.cpp -- hkMoppDefaultAssembler: writes the program of a tree of boxes
//
// The names in this file are invented.
#include "mopp_assembler.h"

// The flag as a byte, which the program compares with a constant.
inline bool hkIsEqual(const hkBool& a, bool b)
{
    return reinterpret_cast<const char&>(a) == b;
}

// Writes the program of a node behind those of its parts. Returns its length, or -1 when it has to
// wait.
int hkMoppDefaultAssembler::assembleNode(hkMoppNode* node, const hkMoppState& parent,
                                         hkMoppState& state)
{
    hkMoppAssemblerData& data = node->getAssemblerData();
    if (data.m_isAssembled) {
        return 3;
    }
    if (state.m_depth <= m_maxDepth && !state.m_isChunk && state.m_depth % m_settings.unk_20 == 0) {
        int length = -1; state.m_isChunk = true;
        int maxDepth = m_maxDepth;
        while (!data.m_isAssembled) {
            int size = m_writer->getSize();
            hkMoppState chunkState = state;
            length = assembleNode(node, parent, chunkState);
            if (m_numNodes > m_maxNumNodes) {
                break;
            }
            if (size == m_writer->getSize()) {
                if (m_maxDepth < 0) {
                    break;
                }
                m_maxDepth -= m_settings.unk_20;
            }
        }
        m_maxDepth = maxDepth;
        state.m_isChunk = false;
        return length;
    }
    if (node->m_isTerminal) {
        markNeeded(node);
        if (node->m_numPrimitives >= 22 && state.m_depth <= m_maxDepth) {
            return -1;
        }
        m_numNodes++;
        int start = m_writer->getSize();
        addTerminal(static_cast<hkMoppTerminalNode*>(node), parent, state);
        addLimits(node, state);
        data.m_address = m_writer->getSize();
        int length = m_writer->getSize() - start;
        data.m_isAssembled = true;
        return length;
    }
    hkMoppInnerNode* inner = static_cast<hkMoppInnerNode*>(node);
    hkMoppRescale rescale;
    rescale.m_isUsed = false;
    if (hkIsEqual(data.m_rescales, true)) {
        findRescale(parent, state, rescale);
    }
    findIdOffset(node, parent, state);
    int direction = getDirectionCode(inner->m_direction);
    int low;
    int high;
    findCut(inner, state, high, low);
    int rightAddress = -1;
    int rightLength = -1;
    hkMoppNode* right = inner->m_right;
    if (right) {
        hkMoppState childState(state, right, m_scale);
        rightLength = assembleNode(right, state, childState);
        if (rightLength >= 0) {
            rightAddress = right->getAssemblerData().m_address;
            releaseChildren(right);
        }
    }
    int leftLength;
    int leftAddress;
    hkMoppNode* left = inner->m_left;
    if (left) {
        hkMoppState childState(state, left, m_scale);
        leftLength = assembleNode(left, state, childState);
        if (leftLength >= 0) {
            leftAddress = left->getAssemblerData().m_address;
            releaseChildren(left);
            if (rightLength >= 0 && mayAssemble(node, state)) {
                markNeeded(node);
                m_numNodes++;
                int start = m_writer->getSize();
                addCut(low, high, direction, leftAddress, rightAddress);
                int idOffset = state.m_idOffset - parent.m_idOffset;
                if (idOffset) {
                    addIdOffset(idOffset);
                }
                addProperties(node, parent, state);
                addLimits(node, state);
                if (rescale.m_isUsed) {
                    addRescale(rescale);
                }
                data.m_address = m_writer->getSize();
                data.m_isAssembled = true;
                return m_writer->getSize() - start + leftLength + rightLength;
            }
        }
    }
    return -1;
}

// Writes the whole program.
void hkMoppDefaultAssembler::assemble(hkMoppNode* root, hkMoppNodeOwner* owner, int maxNumNodes)
{
    m_owner = owner;
    m_maxNumNodes = maxNumNodes;
    m_numNodes = 0;
    findScale(root, m_scale);
    if (root) {
        m_maxDepth = 0;
        for (unsigned int id = root->m_maxId; id != 0; id >>= 1) {
            m_maxDepth++;
        }
        unk_18 = m_maxDepth >> 1;
        m_maxDepth = (m_maxDepth / m_settings.unk_20 + 2) * m_settings.unk_20 - 1;
        hkMoppState rootState(root, m_scale);
        {
            hkMoppState state(rootState, root, m_scale);
            findLimitKinds(root, rootState, state);
        }
        {
            hkMoppRoundedState parent(root, m_scale);
            hkMoppRoundedState state(parent, root, m_scale);
            findLimits(root, parent, state);
        }
        {
            hkMoppState state(rootState, root, m_scale);
            assembleNode(root, rootState, state);
        }
    }
}
