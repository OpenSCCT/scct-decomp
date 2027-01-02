// hull_topology.h -- how the edges of a convex hull hang together
//
// The library prints an edge as "Edge %i: next:%i mirror:%i vertex:%i"; the other names in this
// file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HULL_TOPOLOGY_H
#define CAMPAIGN_LIB_HAVOK_HULL_TOPOLOGY_H

#include "../hk_inline_array.h"
#include "../hk_math.h"

typedef unsigned short hkUint16;

// One side of an edge between two faces.
struct hkHullEdge {
    hkHullEdge() {}
    hkHullEdge(int vertex, int mirror, int next)
        : m_vertex((hkUint16)vertex), m_mirror((hkUint16)mirror), m_next((hkUint16)next)
    {
    }

    hkUint16 m_vertex; // where it starts
    hkUint16 m_mirror; // the same edge of the other face
    hkUint16 m_next;   // the next edge of the same face
    hkUint16 m_mark;
};

class hkHullTopology {
public:
    hkHullTopology();

    void initPoint(int a);
    void initEdge(int a, int b);
    void initTriangle(int a, int b, int c);
    hkBool isOk();

    const hkVector4* m_points;
    hkInlineArray<hkHullEdge, 128> m_edges;

private:
    void markConnected(hkHullEdge* start);
};

// The numbers of the corners of a face.
struct hkHullTriangle {
    void set(int a, int b, int c)
    {
        m_a = a;
        m_b = b;
        m_c = c;
    }

    int m_a;
    int m_b;
    int m_c;
};

// A finished hull.
struct hkHullGeometry {
    hkArray<hkVector4> m_points;
    hkArray<hkHullTriangle> m_triangles;
};

void hkPrintHullEdges(const hkHullTopology& topology);
void hkPrintHullNextEdges(const hkHullTopology& topology);
void hkGetHullTriangles(const hkHullTopology& topology, hkHullGeometry& geometry);

#endif // CAMPAIGN_LIB_HAVOK_HULL_TOPOLOGY_H
