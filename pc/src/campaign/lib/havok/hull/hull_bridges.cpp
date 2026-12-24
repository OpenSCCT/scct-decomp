// hull_bridges.cpp -- the lines that join two hulls beside each other
#include "hull_bridges.h"

// hkGetHullSeamNormal: the direction across the line between two points, level with one of the
// axes. The name is invented.
void hkGetHullSeamNormal(const hkVector4& a, const hkVector4& b, hkVector4& normal)
{
    if (a.x == b.x && a.y == b.y) {
        normal.set(0.0f, -1.0f, 0.0f, 0.0f);
        return;
    }
    hkVector4 line;
    line.setSub(a, b);
    line.normalize3();
    hkVector4 axis;
    axis.set(0.0f, 1.0f, 0.0f, 0.0f);
    normal.setCross(line, axis);
    if (normal.lengthSquared3() < HK_REAL_EPSILON) {
        axis.set(0.0f, 0.0f, 1.0f, 0.0f);
        normal.setCross(line, axis);
    }
    normal.normalize3();
}

// hkFindFirstHullBridge: starts with any two edges and moves on to points in front of the plane
// until there are none. The name is invented.
void hkFindFirstHullBridge(const hkHullTopology& first, const hkHullTopology& second,
                           hkHullBridge& bridge,
                           hkVector4& normal)
{
    const hkVector4* points = first.m_points;
    bridge.m_first = const_cast<hkHullEdge*>(first.m_edges.begin());
    bridge.m_second = const_cast<hkHullEdge*>(second.m_edges.begin());
    bridge.m_next = 0;
    bridge.m_angle = 0.0f;
    bridge.m_turn = -1;
    const hkVector4* a = &points[bridge.m_first->m_vertex];
    const hkVector4* b = &points[bridge.m_second->m_vertex];
    hkGetHullSeamNormal(*a, *b, normal);
    int numTries = (first.m_edges.getSize() + second.m_edges.getSize()) * 2;
    for (int i = 0; i < numTries; ++i) {
        hkBool isChanged = false;
        int j;
        for (j = first.m_edges.getSize() - 1; j >= 0; --j) {
            const hkHullEdge* edge = &first.m_edges[j];
            const hkVector4* point = &points[edge->m_vertex];
            hkVector4 difference;
            difference.setSub(*point, *a);
            hkReal distance = difference.z * normal.z;
            distance += difference.x * normal.x;
            distance += difference.y * normal.y;
            if (distance > 1e-08f) {
                bridge.m_first = const_cast<hkHullEdge*>(edge);
                a = point;
                hkGetHullSeamNormal(*a, *b, normal);
                isChanged = true;
            }
        }
        for (j = second.m_edges.getSize() - 1; j >= 0; --j) {
            const hkHullEdge* edge = &second.m_edges[j];
            const hkVector4* point = &points[edge->m_vertex];
            hkVector4 difference;
            difference.setSub(*point, *b);
            hkReal distance = difference.z * normal.z;
            distance += difference.x * normal.x;
            distance += difference.y * normal.y;
            if (distance > 1e-08f) {
                bridge.m_second = const_cast<hkHullEdge*>(edge);
                b = point;
                hkGetHullSeamNormal(*a, *b, normal);
                isChanged = true;
            }
        }
        if (!isChanged) {
            break;
        }
        hkGetHullSeamNormal(*a, *b, normal);
    }
}

// Adds a bridge, or replaces the one between the same points if it has a smaller angle.
static __forceinline void addBridge(hkArray<hkHullBridge>& bridges, const hkHullBridge& added)
{
    for (int i = 0; i < bridges.getSize(); ++i) {
        const hkHullBridge& bridge = bridges[i];
        if (bridge.m_first->m_vertex == added.m_first->m_vertex
            && bridge.m_second->m_vertex == added.m_second->m_vertex
                && bridge.m_turn == added.m_turn) {
            hkHullBridge& found = bridges[i];
            if (found.m_angle < added.m_angle) {
                found = added;
            }
            return;
        }
    }
    bridges.pushBack(added);
}

// hkAddHullBridges: the bridges that follow a bridge: one for each edge that the plane meets first.
// The name is invented.
void hkAddHullBridges(const hkReal& tolerance, hkHullBridge& from,
                      const hkArray<hkHullEdgeAngle>& firstAngles,
                      const hkArray<hkHullEdgeAngle>& secondAngles, hkArray<hkHullBridge>& bridges)
{
    hkReal smallest;
    if (firstAngles.getSize() == 0) {
        smallest = secondAngles[0].m_angle;
    } else if (secondAngles.getSize() == 0) {
        smallest = firstAngles[0].m_angle;
    } else {
        hkReal secondAngle = secondAngles[0].m_angle;
        hkReal firstAngle = firstAngles[0].m_angle;
        smallest = firstAngle < secondAngle ? firstAngle : secondAngle;
    }
    hkHullEdge* second = from.m_second;
    for (int i = 0; i < firstAngles.getSize(); ++i) {
        hkReal angle = firstAngles[i].m_angle - smallest;
        if (angle > tolerance) {
            break;
        }
        hkHullBridge bridge;
        bridge.m_first = firstAngles[i].m_edge;
        bridge.m_second = second;
        bridge.m_next = &from;
        bridge.m_turn = from.m_first->m_vertex;
        bridge.m_angle = angle + from.m_angle;
        addBridge(bridges, bridge);
    }
    hkHullEdge* first = from.m_first;
    for (int j = 0; j < secondAngles.getSize(); ++j) {
        hkReal angle = secondAngles[j].m_angle - smallest;
        if (angle > tolerance) {
            break;
        }
        hkHullBridge bridge;
        bridge.m_first = first;
        bridge.m_second = secondAngles[j].m_edge;
        bridge.m_next = &from;
        bridge.m_turn = from.m_second->m_vertex;
        bridge.m_angle = angle + from.m_angle;
        addBridge(bridges, bridge);
    }
}
