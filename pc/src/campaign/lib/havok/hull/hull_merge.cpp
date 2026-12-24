// hull_merge.cpp -- how two hulls that lie side by side become one
#include "hull_merge.h"
#include "quick_sort.h"

// hkHullBridge::hasSameEnds: do both lines join the same points? The name is invented.
hkBool hkHullBridge::hasSameEnds(const hkHullBridge& other) const
{
    return m_first->m_vertex == other.m_first->m_vertex
        && m_second->m_vertex == other.m_second->m_vertex && m_turn == other.m_turn;
}

// hkIsHullAngleBefore: the order of edges by their angles. The name is invented.
hkBool hkIsHullAngleBefore(const hkHullEdgeAngle& a, const hkHullEdgeAngle& b)
{
    return a.m_angle < b.m_angle;
}

// hkIsHullBridgeBefore: the order of bridges by their angles. The name is invented.
hkBool hkIsHullBridgeBefore(const hkHullBridge& a, const hkHullBridge& b)
{
    return a.m_angle < b.m_angle;
}

// hkAppendKeptHullEdges: copies the edges that are kept or lie on the seam, and tells where each
// one went. The name is invented.
void hkAppendKeptHullEdges(const hkHullTopology& from, hkBool isFirst, hkHullTopology& to,
                           hkArray<hkUint16>& newIndices)
{
    newIndices.setSize(from.m_edges.getSize());
    int numOldEdges = to.m_edges.getSize();
    int i;
    for (i = 0; i < from.m_edges.getSize(); ++i) {
        const hkHullEdge& edge = from.m_edges[i];
        if (edge.m_mark == HK_HULL_KEPT || edge.m_mark == HK_HULL_SEAM) {
            newIndices[i] = (hkUint16)to.m_edges.getSize();
            to.m_edges.pushBack(edge);
        } else {
            newIndices[i] = 0xffff;
        }
    }
    for (i = numOldEdges; i < to.m_edges.getSize(); ++i) {
        hkHullEdge& edge = to.m_edges[i];
        edge.m_mirror = newIndices[edge.m_mirror];
        edge.m_next = newIndices[edge.m_next];
    }
}

// hkJoinHulls: the two halves become one hull along the seam. The name is invented.
void hkJoinHulls(hkHullTopology& first, hkHullTopology& second, hkArray<hkHullStep>& steps,
                 hkHullTopology& joined)
{
    joined.m_edges.clear();
    hkStackArray<hkUint16> firstIndices(first.m_edges.getSize());
    hkAppendKeptHullEdges(first, true, joined, firstIndices);
    hkStackArray<hkUint16> secondIndices(second.m_edges.getSize());
    hkAppendKeptHullEdges(second, false, joined, secondIndices);

    joined.m_edges.reserve(joined.m_edges.getSize() + 3 * steps.getSize());
    int i;
    for (i = 0; i < steps.getSize(); ++i) {
        hkHullStep& step = steps[i];
        step.m_firstVertex = step.m_first->m_vertex;
        step.m_firstEnd = first.m_edges[step.m_first->m_next].m_vertex;
        step.m_secondVertex = step.m_second->m_vertex;
        int secondMirror = &second.m_edges[step.m_second->m_mirror] - second.m_edges.begin();
        int newFirst = firstIndices[step.m_first - first.m_edges.begin()];
        step.m_first = newFirst == 0xffff ? 0 : &joined.m_edges[newFirst];
        int newSecond = secondIndices[secondMirror];
        step.m_second = newSecond == 0xffff ? 0 : &joined.m_edges[newSecond];
    }

    hkHullEdge* begin = joined.m_edges.begin();
    hkHullEdge* seam = 0;
    int seamIndex = 0xffff;
    int firstNew = joined.m_edges.getSize();
    hkHullStep* before = steps.begin();
    for (i = steps.getSize() - 1; i >= 0; --i) {
        hkHullStep* step = &steps[i];
        int thereIndex = joined.m_edges.getSize();
        hkHullEdge* there = joined.m_edges.expandByUnchecked(1);
        int backIndex = joined.m_edges.getSize();
        hkHullEdge* back = joined.m_edges.expandByUnchecked(1);
        if (step->m_first == before->m_first) {
            hkBool isOnSeam = step->m_second->m_mark == HK_HULL_SEAM;
            int outerIndex = isOnSeam ? step->m_second->m_mirror : joined.m_edges.getSize();
            hkHullEdge* outer = isOnSeam ? &begin[step->m_second->m_mirror]
                                         : joined.m_edges.expandByUnchecked(1);
            there->m_vertex = step->m_second->m_vertex;
            there->m_next = (hkUint16)backIndex;
            there->m_mirror = (hkUint16)seamIndex;
            if (seam != 0) {
                seam->m_mirror = (hkUint16)thereIndex;
            }
            outer->m_vertex = step->m_secondVertex;
            outer->m_next = (hkUint16)thereIndex;
            outer->m_mirror = (hkUint16)(step->m_second - begin);
            step->m_second->m_mirror = (hkUint16)outerIndex;
            back->m_vertex = step->m_firstVertex;
            back->m_next = (hkUint16)outerIndex;
        } else {
            hkBool isOnSeam = step->m_first->m_mark == HK_HULL_SEAM;
            int outerIndex = isOnSeam ? step->m_first->m_mirror : joined.m_edges.getSize();
            hkHullEdge* outer = isOnSeam ? &begin[step->m_first->m_mirror]
                                         : joined.m_edges.expandByUnchecked(1);
            there->m_vertex = step->m_secondVertex;
            there->m_next = (hkUint16)outerIndex;
            there->m_mirror = (hkUint16)seamIndex;
            if (seam != 0) {
                seam->m_mirror = (hkUint16)thereIndex;
            }
            outer->m_vertex = step->m_firstEnd;
            outer->m_next = (hkUint16)backIndex;
            outer->m_mirror = (hkUint16)(step->m_first - begin);
            step->m_first->m_mirror = (hkUint16)outerIndex;
            back->m_vertex = step->m_first->m_vertex;
            back->m_next = (hkUint16)thereIndex;
        }
        seam = back;
        seamIndex = backIndex;
        before = step;
    }
    seam->m_mirror = (hkUint16)firstNew;
    begin[firstNew].m_mirror = (hkUint16)seamIndex;
}

// hkFillHullFaces: gives the mark to every face that can be reached from start without crossing the
// seam. Returns false when it meets a face that has another mark. The name is invented.
hkBool hkFillHullFaces(hkHullTopology& topology, hkHullEdge* start, int mark)
{
    hkHullEdge* edges = topology.m_edges.begin();
    hkInlineArray<hkHullEdge*, 128> open;
    open.pushBack(start);
    do {
        hkHullEdge* first = open[open.getSize() - 1];
        open.popBack();
        hkHullEdge* edge = first;
        do {
            edge = &edges[edge->m_next];
            switch (edge->m_mark) {
            case HK_HULL_SEAM:
                if (mark == HK_HULL_DROPPED) {
                    continue;
                }
                break;
            case HK_HULL_KEPT:
            case HK_HULL_DROPPED:
                if (edge->m_mark != mark) {
                    return false;
                }
                break;
            }
            edge->m_mark = (hkUint16)mark;
        } while (edge != first);
        edge = first;
        do {
            edge = &edges[edge->m_next];
            hkHullEdge* mirror = &edges[edge->m_mirror];
            if (mirror->m_mark == HK_HULL_UNSEEN) {
                open.pushBack(mirror);
            }
        } while (edge != first);
    } while (open.getSize() != 0);
    return true;
}

// hkFindHullSteps: follows the bridges until they come back to where they started and the marks of
// both hulls agree. The name is invented.
void hkFindHullSteps(hkHullTopology& first, hkHullTopology& second, hkArray<hkHullBridge>& bridges,
                     hkArray<hkHullStep>& steps)
{
    for (int i = 0; i < bridges.getSize(); ++i) {
        steps.clear();
        hkHullBridge& start = bridges[i];
        hkHullStep& step = *steps.expandBy(1);
        step.m_first = start.m_first;
        step.m_second = start.m_second;
        for (hkHullBridge* bridge = start.m_next; bridge != 0; bridge = bridge->m_next) {
            if (*bridge == start) {
                hkBool isFirstOk = hkMarkHullFaces(first, second.m_edges.begin(), true, steps);
                hkBool isSecondOk = hkMarkHullFaces(second, first.m_edges.begin(), false, steps);
                if (isFirstOk && isSecondOk) {
                    return;
                }
            }
            hkHullStep& next = *steps.expandBy(1);
            next.m_first = bridge->m_first;
            next.m_second = bridge->m_second;
        }
    }
    steps.clear();
}

template void hkSwap(hkHullEdge*& a, hkHullEdge*& b);
template void hkSwap(int& a, int& b);
template void hkArray<hkHullBridge>::pushBack(const hkHullBridge& value);
template void hkArray<hkHullStep>::setSize(int numElements);
template hkArray<hkHullStep>::~hkArray();
template hkHullStep* hkArray<hkHullStep>::expandBy(int numElements);
template void hkArray<hkHullEdgeAngle>::copy(hkHullEdgeAngle* to, const hkHullEdgeAngle* from,
                                             int numElements);
template void hkArray<hkHullEdgeAngle>::pushBack(const hkHullEdgeAngle& value);
template void hkArray<hkHullEdgeAngle>::setSize(int numElements);
template hkHullEdgeAngle* hkArray<hkHullEdgeAngle>::expandBy(int numElements);
template hkArray<hkHullEdgeAngle>&
hkArray<hkHullEdgeAngle>::operator=(const hkArray<hkHullEdgeAngle>& other);
template class hkArray<hkUint16>;
template class hkArray<hkHullEdge*>;
template class hkInlineArray<hkHullBridge, 16>;
template class hkInlineArray<hkHullEdge*, 128>;
template hkInlineArray<hkHullBridge, 16>* hkAllocateStack(int numElements);
template void hkDeallocateStack(hkInlineArray<hkHullBridge, 16>* p, int numElements);
template hkUint16* hkAllocateStack(int numElements);
template void hkDeallocateStack(hkUint16* p, int numElements);
template void hkQuickSort(hkHullEdgeAngle* data, int numElements,
                          hkBool (*less)(const hkHullEdgeAngle&, const hkHullEdgeAngle&));
template void hkQuickSort(hkHullBridge* data, int numElements,
                          hkBool (*less)(const hkHullBridge&, const hkHullBridge&));
template void hkQuickSort(hkVector4* data, int numElements,
                          hkBool (*less)(const hkVector4&, const hkVector4&));
