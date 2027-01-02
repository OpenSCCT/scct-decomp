// linear_parametric_curve.cpp -- hkLinearParametricCurve, a path of straight pieces
#include "linear_parametric_curve.h"

// Returns the class description of the curve.
const hkClass* hkLinearParametricCurve::getClass() const
{
    return &hkLinearParametricCurveClass;
}

// Whether the end of the path leads to its start.
hkBool hkLinearParametricCurve::isClosedLoop() const
{
    return m_closedLoop;
}

// The path starts at 0.
hkReal hkLinearParametricCurve::getStart() const
{
    return 0.0f;
}

// The path ends at the number of its pieces.
hkReal hkLinearParametricCurve::getEnd() const
{
    return (hkReal)(m_points.getSize() - 1);
}

// Fills the construction record of the curve.
void hkLinearParametricCurve::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_closedLoop = m_closedLoop;
    cinfo.m_smoothingFactor = m_smoothingFactor;
    int numPoints = m_points.getSize();
    cinfo.m_points.setSize(numPoints);
    for (int i = 0; i < numPoints; i++) {
        cinfo.m_points[i] = m_points[i];
    }
}

// The point at t.
void hkLinearParametricCurve::getPoint(hkReal t, hkVector4& point) const
{
    int i = t < 0.0f ? 0 : hkTruncateToInt(t);
    int next = i + 1;
    if (next < m_points.getSize()) {
        hkReal fraction = t - (hkReal)i;
        point.setInterpolated(m_points[i], m_points[next], fraction);
    } else {
        point = m_points[i];
    }
}

// A direction at right angles to the path and to the y axis. Where the path follows that axis, the x axis takes its
// place.
void hkLinearParametricCurve::getBinormal(hkReal t, hkVector4& binormal) const
{
    hkVector4 tangent;
    getTangent(t, tangent);
    hkVector4 axis;
    axis.set(0.0f, 1.0f, 0.0f);
    if (tangent.dot3(axis) < 0.98f) {
        binormal.setCross(tangent, axis);
    } else {
        axis.set(1.0f, 0.0f, 0.0f);
        binormal.setCross(tangent, axis);
    }
    binormal.normalize3();
}

// Adds a point to the end of the path.
void hkLinearParametricCurve::addPoint(const hkVector4& point)
{
    m_points.pushBack(point);
    if (m_points.getSize() == 1) {
        m_distances.pushBack(0.0f);
    } else {
        hkVector4 last = m_points[m_points.getSize() - 2];
        hkVector4 step;
        step.setSub(point, last);
        hkReal length = step.length3();
        hkReal before = m_distances[m_distances.getSize() - 1];
        m_distances.pushBack(before + length);
    }
}

// Takes the values of a construction record.
void hkLinearParametricCurve::updateFromCinfo(const Cinfo& cinfo)
{
    m_closedLoop = cinfo.m_closedLoop;
    m_smoothingFactor = cinfo.m_smoothingFactor;
    m_points.clear();
    m_distances.clear();
    int numPoints = cinfo.m_points.getSize();
    m_points.reserveDoubling(numPoints);
    m_distances.reserveDoubling(numPoints);
    for (int i = 0; i < numPoints; i++) {
        addPoint(cinfo.m_points[i]);
    }
}

// Hands out the points of the path.
void hkLinearParametricCurve::getPoints(hkArray<hkVector4>& points) const
{
    points = m_points;
}

// A path with the values of an empty construction record.
hkLinearParametricCurve::hkLinearParametricCurve()
{
    Cinfo cinfo;
    updateFromCinfo(cinfo);
}

// A path with the values of a construction record.
hkLinearParametricCurve::hkLinearParametricCurve(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}
