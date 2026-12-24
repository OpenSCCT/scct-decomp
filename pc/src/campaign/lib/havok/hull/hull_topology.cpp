// hull_topology.cpp -- hkHullTopology: the edges of a point, a line and a triangle, and the test of
// a whole hull
#include "hull_topology.h"
#include "../hk_error.h"
#include "../text_string.h"
#include "quick_sort.h"

template void hkQuickSort(int* data, int numElements);

// hkHullTopology::hkHullTopology: a hull without points. The name is invented.
hkHullTopology::hkHullTopology() : m_points(0)
{
    m_edges.setSize(0);
}

// hkHullTopology::initPoint: one point, whose only edge leads to itself. The name is invented.
void hkHullTopology::initPoint(int a)
{
    m_edges.clear();
    hkHullEdge edge(a, 0, 0);
    m_edges.pushBack(edge);
}

// hkHullTopology::initEdge: a line, whose two edges mirror each other. The name is invented.
void hkHullTopology::initEdge(int a, int b)
{
    m_edges.clear();
    hkHullEdge there(a, 1, 1);
    hkHullEdge back(b, 0, 0);
    m_edges.pushBack(there);
    m_edges.pushBack(back);
}

// hkPrintHullEdges: writes every edge to the stream for messages. The name is invented.
void hkPrintHullEdges(const hkHullTopology& topology)
{
    for (int i = 0; i < topology.m_edges.getSize(); ++i) {
        const hkHullEdge& edge = topology.m_edges[i];
        hkErrorHandler* handler = hkErrorHandlerInstance;
        handler->getStream()->printf("\tEdge %i: next:%i mirror:%i  vertex:%i\n", i, edge.m_next,
                                     edge.m_mirror, edge.m_vertex);
    }
}

// hkPrintHullNextEdges: writes the edge behind every edge into a text that nobody reads. The stack
// frame is laid out for a vector that nobody reads either. The name is invented.
void hkPrintHullNextEdges(const hkHullTopology& topology)
{
    char* text = static_cast<char*>(hkMemoryInstance->allocate(128, HK_USE_STRING));
    for (int i = 0; i < topology.m_edges.getSize(); ++i) {
        const hkHullEdge& edge = topology.m_edges[i];
        hkVector4 point = topology.m_points[edge.m_vertex];
        hkString::sprintf(text, "%d(%d)", i, edge.m_next);
    }
    hkMemoryInstance->deallocate(text);
}

// hkGetHullTriangles: the faces, each one from the edge with the lowest number. The name is
// invented.
void hkGetHullTriangles(const hkHullTopology& topology, hkHullGeometry& geometry)
{
    const hkHullEdge* edges = topology.m_edges.begin();
    for (int i = 0; i < topology.m_edges.getSize(); ++i) {
        hkHullEdge edge = topology.m_edges[i];
        int next = edge.m_next;
        if (i < next) {
            int last = edges[next].m_next;
            if (i < last) {
                hkHullTriangle triangle;
                triangle.m_a = edge.m_vertex;
                triangle.m_c = edges[next].m_vertex;
                triangle.m_b = edges[last].m_vertex;
                *geometry.m_triangles.expandBy(1) = triangle;
            }
        }
    }
}

// hkHullTopology::markConnected: marks every edge that can be reached from start. The name is
// invented.
void hkHullTopology::markConnected(hkHullEdge* start)
{
    hkHullEdge* edges = m_edges.begin();
    hkInlineArray<hkHullEdge*, 1024> open;
    open.pushBack(start);
    while (open.getSize() != 0) {
        hkHullEdge* first = open[open.getSize() - 1];
        open.popBack();
        hkHullEdge* edge = first;
        do {
            edge = &edges[edge->m_next];
            edge->m_mark = 1;
        } while (edge != first);
        edge = first;
        do {
            edge = &edges[edge->m_next];
            hkHullEdge* mirror = &edges[edge->m_mirror];
            if (mirror->m_mark == 0) {
                open.pushBack(mirror);
            }
        } while (edge != first);
    }
}

template void hkArray<hkHullEdge>::pushBack(const hkHullEdge& value);
template void hkArray<hkHullEdge>::reserve(int numElements);
template void hkArray<hkHullEdge>::setSize(int numElements);
template class hkInlineArray<hkHullEdge, 128>;
