// mopp_splitter_nodes.cpp -- hkMoppSplitter: the nodes of the tree and how their shapes are shared out
//
// The names in this file are invented.
#include "../sort.h"
#include "mopp_splitter.h"

hkMoppInnerNode* (hkMoppSplitter::*hkMoppSplitterCreateInner)() = &hkMoppSplitter::createInner;

// The boxes of a node, copied in one go.
struct hkMoppExtents {
    hkMoppRange m_ranges[3];
};

// Makes a builder, which gives its constructor.
hkMoppSplitter* hkMakeMoppSplitter()
{
    return new hkMoppSplitter;
}

// Takes a node for a single shape out of the list of free ones.
hkMoppNode* hkMoppSplitter::createTerminal(hkMoppNode* parent, const hkMoppPrimitives& primitives)
{
    hkMoppTerminalNode* node = m_freeTerminals.remove();
    node->clear();
    node->m_parent = parent;
    node->m_isTerminal = true;
    node->m_primitive = primitives.m_primitives;
    setIds(primitives, node);
    for (int i = 0; i < 3; ++i) {
        m_source->findExtent(&m_directions[i], primitives.m_primitives, primitives.m_numPrimitives,
                             &node->m_extents[i].m_min, &node->m_extents[i].m_max);
    }
    return node;
}

// Takes back a node that the assembler no longer needs.
void hkMoppSplitter::release(hkMoppNode* node)
{
    if (node) {
        if (node->m_isTerminal) {
            m_freeTerminals.add(static_cast<hkMoppTerminalNode*>(node));
        } else {
            m_freeInner.add(static_cast<hkMoppInnerNode*>(node));
        }
    }
}

// How many nodes can still be made.
int hkMoppSplitter::getNumFree()
{
    return m_freeTerminals.getNumNodes() + m_freeInner.getNumNodes();
}

// Makes the node for some shapes and everything below it. Cuts along the three axes are tried
// first, those along other directions only when they can be cheaper.
hkMoppNode* hkMoppSplitter::createNode(hkMoppInnerNode* parent, const hkMoppPrimitives& primitives,
                                       int isRight, int depth)
{
    if (primitives.m_numPrimitives == 1) {
        if (m_freeTerminals.getNumNodes() == 0) {
            m_assembler->assemble(m_root, this, NUM_RELEASED);
        }
        return createTerminal(parent, primitives);
    }
    if (m_freeInner.getNumNodes() == 0) {
        m_assembler->assemble(m_root, this, NUM_RELEASED);
    }
    hkMoppInnerNode* node = createInner();
    node->unk_f4 = primitives.m_numPrimitives;
    node->m_parent = parent;
    if (!parent) {
        m_root = node;
    } else {
        if (!isRight) {
            parent->m_left = node;
        } else {
            parent->m_right = node;
        }
        *reinterpret_cast<hkMoppExtents*>(node->m_extents)
            = *reinterpret_cast<const hkMoppExtents*>(parent->m_extents);
    }

    const hkMoppDirection* lastDirection = 0;
    {
        int order[3];
        hkReal costs[3];
        orderAxes(parent, order, costs);
        int i;
        for (i = 0; i < 3; ++i) {
            int axis = order[i];
            const hkMoppDirection* direction = &m_directions[axis];
            if (costs[i] + direction->m_cost > node->m_cost) {
                break;
            }
            hkMoppRange& range = node->m_extents[axis];
            m_source->project(direction, primitives.m_primitives, primitives.m_numPrimitives,
                              &range.m_min, &range.m_max);
            hkSort(primitives.m_primitives, primitives.m_numPrimitives);
            lastDirection = direction;
            findCut(node, direction, primitives, range, depth);
        }
        for (; i < 3; ++i) {
            int axis = order[i];
            hkMoppRange& range = node->m_extents[axis];
            m_source->findExtent(&m_directions[axis], primitives.m_primitives,
                                 primitives.m_numPrimitives, &range.m_min, &range.m_max);
        }
    }
    for (int i = 3; i < m_numDirections; ++i) {
        const hkMoppDirection* direction = &m_directions[i];
        if (direction->m_cost > node->m_cost) {
            break;
        }
        hkMoppRange range;
        m_source->project(direction, primitives.m_primitives, primitives.m_numPrimitives,
                          &range.m_min, &range.m_max);
        hkSort(primitives.m_primitives, primitives.m_numPrimitives);
        lastDirection = direction;
        findCut(node, direction, primitives, range, depth);
    }
    setIds(primitives, node);
    if (lastDirection != node->m_direction) {
        hkReal min;
        hkReal max;
        m_source->project(node->m_direction, primitives.m_primitives, primitives.m_numPrimitives,
                          &min, &max);
    }
    hkMoppPrimitives left;
    hkMoppPrimitives right;
    split(primitives, node, depth, left, right);
    node->m_right = createNode(node, right, 1, depth + 1);
    node->m_left = createNode(node, left, 0, depth + 1);
    return node;
}

// Builds the tree over all shapes of a collection. The assembler turns parts of it into a program
// whenever the nodes run out.
hkMoppNode* hkMoppSplitter::build(hkMoppPrimitiveSource* source, hkMoppCostFunction* costFunction,
                                  hkMoppAssembler* assembler,
                                  const hkMoppSplitterSettings& settings, hkMoppBuffers& buffers)
{
    m_settings = &settings;
    m_source = source;
    m_costFunction = costFunction;
    m_assembler = assembler;

    int numPrimitives = source->getNumPrimitives();
    hkMoppPrimitives primitives;
    primitives.m_numPrimitives = numPrimitives;
    primitives.m_numFree = settings.m_numFree;
    primitives.m_primitives = buffers.m_primitives;

    m_numLevels = 0;
    for (int n = primitives.m_numPrimitives; n != 0; n >>= 1) {
        ++m_numLevels;
    }
    m_freeInner.clear();
    hkMoppInnerNode* inner = buffers.m_innerNodes;
    for (int i = 0; i < MAX_NODES; ++i) {
        m_freeInner.add(inner++);
    }
    m_freeTerminals.clear();
    hkMoppTerminalNode* terminals = buffers.m_terminalNodes;
    for (int i = 0; i < MAX_NODES; ++i) {
        m_freeTerminals.add(terminals++);
    }
    m_numDirections = assembler->getNumDirections();
    m_directions = assembler->getDirections();

    hkMoppOpenList open(m_settings->m_maxNumOpen + 2);
    m_open = &open;
    hkMoppNode* root = createNode(0, primitives, 0, 0);
    m_open = 0;
    return root;
}
