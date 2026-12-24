// hull_angles.cpp -- how far a plane turns round an edge until it meets the points of a hull
#include "hull_angles.h"
#include "quick_sort.h"

// hkGetHullAngle: how far a plane with this normal turns round the line until it meets the point: 0
// to 8 for a full turn. The name is invented.
hkReal hkGetHullAngle(const hkHullTolerances& tolerances, const hkVector4& point,
                      const hkVector4& normal,
                      const hkVector4& from, const hkVector4& to)
{
    hkVector4 direction;
    direction.setSub(point, from);
    direction.normalize3();
    hkReal height = direction.x * normal.x;
    height += direction.y * normal.y;
    height += direction.z * normal.z;
    height = -height;
    hkVector4 line;
    line.setSub(from, to);
    hkVector4 across;
    across.setCross(line, normal);
    across.normalize3();
    hkReal side = across.dot3(direction);
    if (side * side + height * height < tolerances.unk_08) {
        return HK_HULL_NO_ANGLE;
    }

    hkReal tolerance = tolerances.unk_30;
    hkReal size = hkMath::fabs(height);
    hkReal angle;
    if (size < 1e-6f && hkMath::fabs(side) < 1e-7f) {
        angle = side < 0.0f ? 4.0f : 0.0f;
    } else if (hkMath::fabs(side) < size) {
        angle = 2.0f - side / height;
        angle += height < -1e-6f ? 4.0f : 0.0f;
    } else {
        angle = height / side;
        if (side < -0.999999f && size < 1e-6f) {
            angle = 4.0f;
        } else {
            angle += side < -1e-6f ? 4.0f : 0.0f;
        }
        if (hkMath::fabs(angle) < tolerance) {
            angle = 0.0f;
        } else {
            angle += side > 1e-6f && size < 1e-7f ? 8.0f : 0.0f;
        }
    }
    if (angle < -tolerance) {
        angle += 8.0f;
    }
    if (angle > 8.0f) {
        angle = 0.0f;
    }
    return angle;
}

// FAKEMATCH: hkVector4::normalize3. The compiler adds the three squares in another order here.
static __forceinline void normalizeSummed(hkVector4& v)
{
    hkReal lengthSquared = v.y * v.y;
    lengthSquared += v.z * v.z;
    lengthSquared += v.x * v.x;
    v.setMul(lengthSquared != 0.0f ? 1.0f / (hkReal)sqrt(lengthSquared) : 0.0f);
}

// hkSortEqualHullAngles: when several edges come first with the same angle, orders them by a turn
// in the plane itself and keeps the first one. The name is invented.
void hkSortEqualHullAngles(const hkHullTolerances& tolerances, const hkHullTopology& topology,
                           const hkVector4& plane,
                           const hkHullEdge* edge, const hkVector4& from, const hkVector4& to,
                           hkArray<hkHullEdgeAngle>& angles)
{
    const hkVector4* points = topology.m_points;
    hkReal tolerance = tolerances.unk_0c;
    if (angles.getSize() > 1 && angles[1].m_angle - angles[0].m_angle < tolerance) {
        hkInlineArray<hkHullEdgeAngle, 64> equal;
        hkReal first = angles[0].m_angle;
        for (int i = 0; i < angles.getSize(); ++i) {
            const hkHullEdgeAngle& angle = angles[i];
            if (angle.m_angle - first > tolerance) {
                break;
            }
            equal.pushBack(angle);
        }

        const hkVector4* corner = &points[edge->m_vertex];
        hkVector4 normal = plane;
        hkVector4 line;
        line.setSub(from, to);
        if (first < tolerance || first > 8.0f - tolerance) {
            normal.setCross(normal, line);
            normal.normalize3();
        } else if (hkMath::fabs(first - 4.0f) < tolerance) {
            normal.setCross(line, normal);
            normalizeSummed(normal);
        }
        line.setCross(normal, line);
        line.setAdd3(*corner, line);
        hkVector4 start;
        if (corner == &from) {
            start = line;
        } else {
            start = *corner;
        }
        hkVector4 end;
        if (corner == &from) {
            end = *corner;
        } else {
            end = line;
        }
        for (int j = 0; j < equal.getSize(); ++j) {
            equal[j].m_angle = hkGetHullAngle(tolerances, points[equal[j].m_edge->m_vertex], normal,
                                              start, end);
        }
        hkQuickSort(equal.begin(), equal.getSize(), hkIsHullAngleBefore);
        angles[0] = equal[0];
        angles[0].m_angle = first;
        angles.setSize(1);
    }
}


// hkFindHullAngles: the angles of all edges round the end of an edge, the nearest one first. The
// name is invented.
void hkFindHullAngles(const hkHullTolerances& tolerances, const hkHullTopology& topology,
                      const hkVector4& plane,
                      hkUint16 oppositeVertex, const hkHullEdge* start, const hkVector4& from,
                          const hkVector4& to,
                      hkArray<hkHullEdgeAngle>& angles)
{
    if (topology.m_edges.getSize() == 1) {
        return;
    }
    const hkHullEdge* edges = topology.m_edges.begin();
    const hkVector4* points = topology.m_points;
    const hkHullEdge* first = &edges[start->m_mirror];
    const hkHullEdge* edge = first;
    do {
        hkReal angle;
        if (edge->m_vertex == oppositeVertex) {
            angle = 4.0f;
        } else {
            angle = hkGetHullAngle(tolerances, points[edge->m_vertex], plane, from, to);
        }
        hkHullEdgeAngle& found = *angles.expandBy(1);
        found.m_edge = const_cast<hkHullEdge*>(edge);
        found.m_angle = angle;
        edge = &edges[edges[edge->m_next].m_mirror];
    } while (edge != first);
    hkQuickSort(angles.begin(), angles.getSize(), hkIsHullAngleBefore);
    hkSortEqualHullAngles(tolerances, topology, plane, start, from, to, angles);
}
