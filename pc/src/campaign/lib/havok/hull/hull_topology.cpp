// hull_topology.cpp -- hkHullTopology: the edges of a point, a line and a triangle, and the test of
// a whole hull
#include "hull_topology.h"
#include "../hk_error.h"
#include "../text_string.h"
#include "quick_sort.h"

template void hkQuickSort(int* data, int numElements);

// hkHullTopology::hkHullTopology: a hull without points. The name is invented.
hkHullTopology::hkHullTopology()
{
    m_points = 0;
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

template class hkArray<hkHullEdge>;
template class hkInlineArray<hkHullEdge, 128>;
