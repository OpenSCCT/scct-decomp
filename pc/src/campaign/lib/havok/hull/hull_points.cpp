// hull_points.cpp -- the points and planes from which the hull of a point set is built
#include "hull_points.h"

// hkIsHullPointBefore: the order of the points, by x, then y, then z. The name is invented.
hkBool hkIsHullPointBefore(const hkVector4& a, const hkVector4& b)
{
    if (a(0) < b(0)) {
        return true;
    } else {
        if (a(0) == b(0) && a(1) < b(1)) {
            return true;
        } else {
            if (a(0) == b(0) && a(1) == b(1) && a(2) < b(2)) {
                return true;
            } else {
                return false;
            }
        }
    }
}

// The size and the center of the smallest box round all points.
static __forceinline void getHullSize(const hkArray<hkVector4>& points, hkVector4& size,
                                      hkVector4& center)
{
    hkAabb box;
    hkGetHullBox(points, box);
    center.setAdd(box.m_max, box.m_min);
    for (int k = 0; k < 4; ++k) {
        center(k) *= 0.5f;
    }
    size.setSub(box.m_max, box.m_min);
}

// hkScaleHullPoints: moves the points into a box of size 1 round the origin. The name is invented.
void hkScaleHullPoints(hkArray<hkVector4>& points, hkVector4& size, hkVector4& center)
{
    getHullSize(points, size, center);
    hkRotation scale;
    scale.setDiagonal(size(0) > HK_REAL_EPSILON ? 1.0f / size(0) : 1.0f,
                      size(1) > HK_REAL_EPSILON ? 1.0f / size(1) : 1.0f,
                      size(2) > HK_REAL_EPSILON ? 1.0f / size(2) : 1.0f);
    for (int i = 0; i < points.getSize(); ++i) {
        hkVector4 moved;
        moved.setSub(points[i], center);
        hkRotation rows;
        rows.setRows(moved, hkZeroVector, hkZeroVector);
        rows.mul(scale);
        points[i].set(rows(0, 0), rows(0, 1), rows(0, 2));
    }
}

// The square of the distance between two points.
static __forceinline hkReal getHullDistanceSquared(const hkVector4& a, const hkVector4& b)
{
    hkVector4 difference;
    difference.setSub(a, b);
    return difference.lengthSquared3();
}

// hkRemoveNearHullPoints: drops every point that lies nearer than tolerance to one before it. The
// points are sorted by x. The name is invented.
void hkRemoveNearHullPoints(hkReal tolerance, hkArray<hkVector4>& points, int& numPoints)
{
    hkVector4* from = points.begin();
    hkVector4* to = points.begin();
    for (int i = points.getSize() - 1; i >= 0; --i) {
        for (hkVector4* kept = to - 1; kept >= points.begin(); --kept) {
            hkReal lowest = (*from)(0) - 0.01f;
            if ((*kept)(0) < lowest) {
                break;
            }
            if (getHullDistanceSquared(*kept, *from) < tolerance) {
                for (int left = i - 1; left >= 0
                     && getHullDistanceSquared(*kept, from[1]) < tolerance; --left) {
                    ++from;
                    --i;
                }
                goto next;
            }
        }
        *to++ = *from;
    next:
        ++from;
    }
    points.setSize(numPoints = to - points.begin());
}

// hkAddHullPlane: adds the plane that holds the line from b to c and stands upright on normal. The
// point inside lies behind it. The name is invented.
void hkAddHullPlane(const hkVector4& normal, const hkVector4& b, const hkVector4& c,
                    const hkVector4& inside,
                    hkArray<hkVector4>& planes)
{
    hkVector4& plane = *planes.expandBy(1);
    hkVector4 edge;
    edge.setSub(b, c);
    hkReal nx = normal(1) * edge(2) - normal(2) * edge(1);
    hkReal ny = normal(2) * edge(0) - normal(0) * edge(2);
    hkReal nz = normal(0) * edge(1) - normal(1) * edge(0);
    plane.set(nx, ny, nz);
    hkVector4 toInside;
    toInside.setSub(inside, c);
    if (plane.dot3(toInside) > 0.000001f) {
        plane.setNeg(plane);
    }
    if (plane.lengthSquared3() > 0.0001f) {
        plane.normalize3();
        hkReal distance = plane.y * b.y;
        distance += plane.x * b.x;
        distance += plane.z * b.z;
        plane(3) = -distance;
    } else {
        planes.setSize(planes.getSize() - 1);
    }
}

// hkRemoveUnusedHullPoints: keeps the points whose fourth number is zero. The name is invented.
void hkRemoveUnusedHullPoints(hkArray<hkVector4>& points)
{
    hkVector4* from = points.begin();
    hkVector4* to = points.begin();
    for (int i = points.getSize() - 1; i >= 0; --i) {
        if ((*from)(3) == 0.0f) {
            *to++ = *from;
        }
        ++from;
    }
    points.setSize(to - points.begin());
}
