// mopp_splitter.cpp -- hkMoppSplitter: the search for the cut of a box and the sorting of its shapes
//
// The names in this file are invented.
#include "../sort.h"
#include "mopp_splitter.h"

int (hkMoppSplitter::*hkMoppSplitterGetSides)(const hkMoppInnerNode*, const hkMoppPrimitive*) const
    = &hkMoppSplitter::getSides;

// Looks at the cuts whose right part begins with one shape, and keeps the best one in the node.
// Afterwards the shape joins the open ones.
void hkMoppSplitter::tryCuts(int index, hkMoppInnerNode* node, int& best, hkMoppCut& cut,
                             const hkMoppPrimitives& primitives)
{
    hkMoppCostFunction* costFunction = m_costFunction;
    int range = m_settings->m_searchRange;
    int isLimited = m_settings->m_isSearchLimited;
    hkReal rightCost = costFunction->getRightCost(cut);
    hkReal bestCost = 1.0e7f;
    int first = 0;
    int i = 0;
    int half = range >> 1;
    if (m_open->getSize() == 0) {
        if (!m_open->getLast()) {
            goto end;
        }
        cut.m_leftMax = m_open->getLast()->m_max;
        goto evaluate;
    } else {
        if (rightCost > node->m_cost) {
            goto end;
        }
        if (isLimited > 0) {
            i = hkMin(best + half, m_open->getSize());
            first = best - half;
            if (first < 0) {
                first = 0;
            }
        } else {
            i = m_open->getSize();
        }
        for (--i; i >= first; --i) {
            cut.m_leftMax = m_open->get(i)->m_max;
        evaluate:
            cut.m_numOverlapping = i;
            cut.m_numRight = primitives.m_numPrimitives - index + i;
            hkReal cost = costFunction->getLeftCost(cut) + rightCost;
            if (cost < bestCost) {
                bestCost = cost;
                best = i;
                if (cost < node->m_cost) {
                    node->m_cost = cost;
                    node->m_direction = cut.m_direction;
                    node->m_rightMin = cut.m_rightMin;
                    node->m_leftMax = cut.m_leftMax;
                    int newFirst = i - half;
                    if (newFirst < first) {
                        first = newFirst;
                        if (first < 0) {
                            first = 0;
                        }
                    }
                    costFunction->getCosts(cut, node->m_costs);
                }
            }
        }
        best--;
    }
end:
    m_open->insert(&primitives.m_primitives[index]);
}

// Looks for the best cut along a direction. The shapes are sorted along it, and the right part begins
// with each one of them in turn.
void hkMoppSplitter::findCut(hkMoppInnerNode* node, const hkMoppDirection* direction,
                             const hkMoppPrimitives& primitives, const hkMoppRange& range,
                             int depth)
{
    hkMoppCut cut;
    int best = 0;
    int maxNumOpen = primitives.m_numFree;
    cut.m_depth = depth;
    cut.m_numLevels = m_numLevels;
    cut.m_min = range.m_min;
    cut.m_max = range.m_max;
    cut.m_direction = direction;
    cut.m_numPrimitives = primitives.m_numPrimitives;
    cut.m_invNumPrimitives = 1.0f / primitives.m_numPrimitives;
    cut.m_minId = primitives.m_primitives->m_id;
    cut.m_maxId = primitives.m_primitives->m_id;
    hkReal size = range.m_max - range.m_min;
    if (size < 0.001f) {
        cut.m_invSize = 1.0f;
    } else {
        cut.m_invSize = 1.0f / size;
    }
    maxNumOpen = hkMin(maxNumOpen, m_settings->m_maxNumOpen);
    for (int i = 0; i < primitives.m_numPrimitives; ++i) {
        const hkMoppPrimitive* primitive = &primitives.m_primitives[i];
        cut.m_index = i;
        cut.m_rightMin = primitive->m_min;
        cut.m_minId = hkMin(cut.m_minId, primitive->m_id);
        cut.m_maxId = hkMax(cut.m_maxId, primitive->m_id);
        m_open->removeBelow(cut.m_rightMin);
        m_open->shrink(maxNumOpen);
        tryCuts(i, node, best, cut, primitives);
    }
    m_open->clear();
}

// Notes the range of the numbers of the shapes and that of their properties.
void hkMoppSplitter::setIds(const hkMoppPrimitives& primitives, hkMoppNode* node)
{
    const hkMoppPrimitive* primitive = primitives.m_primitives;
    unsigned int minId = primitive->m_id;
    unsigned int maxId = primitive->m_id;
    node->m_numProperties = 0;
    for (int k = 0; k < hkMoppNode::MAX_PROPERTIES; ++k) {
        node->m_maxProperties[k] = 0;
        node->m_minProperties[k] = 0xffffffff;
    }
    for (int i = primitives.m_numPrimitives - 1; i >= 0; --i) {
        unsigned int id = primitive->m_id;
        if (id > maxId) {
            maxId = id;
        }
        if (id < minId) {
            minId = id;
        }
        unsigned int properties[hkMoppNode::MAX_PROPERTIES];
        int numProperties = m_source->getProperties(primitive, properties);
        if (numProperties > node->m_numProperties) {
            node->m_numProperties = numProperties;
        }
        for (int j = 0; j < numProperties; ++j) {
            unsigned int property = properties[j];
            if (property < node->m_minProperties[j]) {
                node->m_minProperties[j] = property;
            }
            if (property > node->m_maxProperties[j]) {
                node->m_maxProperties[j] = property;
            }
        }
        ++primitive;
    }
    node->m_numPrimitives = primitives.m_numPrimitives;
    node->m_minId = minId;
    node->m_maxId = maxId;
}

// What an axis costs that is shorter than the longest one, without its weight.
static inline hkReal getCubeCost(hkReal part)
{
    hkReal cost = part * part * part;
    cost *= 16.0f;
    return cost;
}

// The same from two lengths.
hkReal hkGetMoppLengthCost(hkReal longest, hkReal length)
{
    hkReal part = (longest - length) / longest;
    return part * part * part * 16.0f;
}

// Sorts the axes by the length of the parent's box, the longest one first. The axis that the parent
// is cut along counts as shorter.
void hkMoppSplitter::orderAxes(const hkMoppInnerNode* parent, int* order, hkReal* costs) const
{
    if (parent) {
        hkReal best = 0.0f;
        int axis = 0;
        hkReal sizes[3];
        for (int i = 0; i < 3; ++i) {
            sizes[i] = parent->m_extents[i].m_max - parent->m_extents[i].m_min;
            if (parent->m_direction == &m_directions[i]) {
                sizes[i] *= 0.66f;
            }
            if (sizes[i] > best) {
                axis = i;
                best = sizes[i];
            }
        }
        int next = (axis + 1) % 3;
        int last = (axis + 2) % 3;
        order[0] = axis;
        costs[0] = 0.0f;
        if (sizes[next] < sizes[last]) {
            hkReal inv = 1.0f / best;
            hkReal part = (best - sizes[last]) * inv;
            order[1] = last;
            costs[1] = 0.05f * getCubeCost(part);
            order[2] = next;
            part = (best - sizes[next]) * inv;
            costs[2] = 0.05f * getCubeCost(part);
        } else {
            hkReal inv = 1.0f / best;
            hkReal part = (best - sizes[next]) * inv;
            order[1] = next;
            costs[1] = 0.05f * getCubeCost(part);
            order[2] = last;
            part = (best - sizes[last]) * inv;
            costs[2] = 0.05f * getCubeCost(part);
        }
    } else {
        order[0] = 0;
        order[1] = 1;
        order[2] = 2;
        costs[0] = 0.0f;
        costs[1] = 0.0f;
        costs[2] = 0.0f;
    }
}

// Puts a shape where it belongs. A shape on both sides is clipped, and there is a part of it on
// each side from then on.
void hkMoppSplitter::sortPrimitive(int sides, const hkMoppInnerNode* node, int depth, int& numFree,
                                   int& numClipped, hkMoppPrimitive*& next,
                                   hkMoppPrimitive*& leftEnd, hkMoppPrimitive*& rightStart,
                                   hkMoppPrimitive*& bothStart)
{
    switch (sides) {
    case SIDE_LEFT:
        ++next;
        break;
    case SIDE_RIGHT:
        --rightStart;
        --leftEnd;
        if (next != rightStart) {
            hkMoppPrimitive last = *leftEnd;
            *rightStart = *next;
            *next = last;
        }
        break;
    case SIDE_LEFT | SIDE_RIGHT: {
        --numFree;
        ++numClipped;
        --rightStart;
        hkReal distance = (node->m_leftMax + node->m_rightMin) * 0.5f;
        const hkVector4& normal = node->m_direction->m_normal;
        m_source->clip(next, &normal, distance, depth, rightStart);
        hkVector4 opposite;
        opposite(0) = -normal(0);
        opposite(1) = -normal(1);
        opposite(2) = -normal(2);
        opposite(3) = -normal(3);
        m_source->clip(next, &opposite, -distance, depth, next);
        ++next;
        break;
    }
    case 0: {
        --rightStart;
        --bothStart;
        --leftEnd;
        hkMoppPrimitive first = *next;
        hkMoppPrimitive last = *leftEnd;
        *rightStart = *bothStart;
        *bothStart = first;
        if (next != leftEnd) {
            *next = last;
        }
        break;
    }
    }
}

// Shares out the shapes that can go to either side of a cut, along the longest one of the other
// axes. Each one goes to the side with fewer shapes, and the side that got the last one counts as
// smaller.
void hkMoppSplitter::shareBoth(hkMoppPrimitive*& leftStart, hkMoppPrimitive*& leftEnd,
                               hkMoppPrimitive*& rightStart, hkMoppPrimitive*& rightEnd,
                               hkMoppPrimitive*& bothStart, hkMoppPrimitive*& bothEnd,
                               const hkMoppInnerNode* node)
{
    int axis = 0;
    hkReal longest = 0.0f;
    for (int i = 0; i < 3; ++i) {
        if (node->m_direction->m_index != i) {
            hkReal length = node->m_extents[i].m_max - node->m_extents[i].m_min;
            if (length > longest) {
                longest = length;
                axis = i;
            }
        }
    }
    {
    hkMoppRange range;
    int numBoth = bothEnd - bothStart;
    m_source->project(&m_directions[axis], bothStart, numBoth, &range.m_min,
                      &range.m_max);
    hkSort(bothStart, numBoth); }
    bool isLeft = leftEnd - leftStart < rightEnd - rightStart;
    while (bothStart < bothEnd) {
        int numLeft = leftEnd - leftStart;
        int numRight = rightEnd - rightStart;
        if (isLeft) {
            numRight *= 4;
        } else {
            numLeft *= 4;
        }
        if (numLeft < numRight) {
            hkMoppPrimitive last = bothEnd[-1];
            bothEnd[-1] = *bothStart;
            hkMoppPrimitive right = *rightStart;
            *leftEnd = last;
            *bothStart = right;
            ++leftEnd;
            ++rightStart;
            ++bothStart;
            ++rightEnd;
            isLeft = true;
        } else {
            ++rightEnd;
            ++bothStart;
            isLeft = false;
        }
    }
}

// Parts the shapes of a node in two and shares the free places out in the same way.
void hkMoppSplitter::split(const hkMoppPrimitives& primitives, const hkMoppInnerNode* node, int depth,
                           hkMoppPrimitives& left, hkMoppPrimitives& right)
{
    int numFree = primitives.m_numFree;
    int numClipped = 0;
    hkMoppPrimitive* leftStart = primitives.m_primitives;
    hkMoppPrimitive* leftEnd = primitives.m_primitives + primitives.m_numPrimitives;
    hkMoppPrimitive* rightStart
        = primitives.m_primitives + (primitives.m_numPrimitives + primitives.m_numFree);
    hkMoppPrimitive* bothStart = rightStart;
    hkMoppPrimitive* bothEnd = rightStart;
    hkMoppPrimitive* next = primitives.m_primitives;
    while (next < leftEnd) {
        sortPrimitive(getSides(node, next), node, depth, numFree, numClipped, next, leftEnd,
                      rightStart, bothStart);
    }
    hkMoppPrimitive* rightEnd = bothStart;
    shareBoth(leftStart, leftEnd, rightStart, rightEnd, bothStart, bothEnd, node);

    left.m_numPrimitives = leftEnd - leftStart;
    left.m_numFree = hkMathBits::truncateToInt(static_cast<hkReal>(left.m_numPrimitives) * numFree
                                               / primitives.m_numPrimitives);
    const hkMoppPrimitive* from = rightStart;
    const hkMoppPrimitive* end = rightEnd;
    right.m_numPrimitives = end - from;
    right.m_numFree = numFree - left.m_numFree;
    left.m_primitives = leftStart;
    right.m_primitives = leftEnd + left.m_numFree;
    if (right.m_numFree != 0) {
        hkMoppPrimitive* to = right.m_primitives;
        for (; from < end; ++from, ++to) {
            *to = *from;
        }
    }
}
