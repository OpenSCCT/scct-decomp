// mass_properties.cpp -- the volume, mass, centre of mass and inertia of simple bodies
//
// The names of the functions are invented.
#include "mass_properties.h"
#include "collision_dispatcher.h"
#include "hull/convex_hull.h"
#include "hull/hull_points.h"
#include "hull/hull_topology.h"
#include "rigid_body.h"
#include "shapes.h"
#include <float.h>

// A solid sphere.
int hkComputeSphereMassProperties(hkReal radius, hkReal mass, hkMassProperties& result)
{
    if (mass <= 0.0f) {
        return 1;
    }
    if (radius <= 0.0f) {
        return 1;
    }
    hkReal radiusSquared = radius * radius;
    hkReal inertia = mass * radiusSquared * 0.4f;
    result.m_inertia.setIdentity();
    result.m_inertia(0, 0) = inertia;
    result.m_inertia(1, 1) = inertia;
    result.m_inertia(2, 2) = inertia;
    result.m_centerOfMass.setZero();
    result.m_mass = mass;
    result.m_volume = radiusSquared * radius * 4.18879020f;
    return 0;
}

// A solid box.
int hkComputeBoxMassProperties(
    const hkVector4& halfExtents, hkReal mass, hkMassProperties& result)
{
    if (mass <= 0.0f) {
        return 1;
    }
    hkReal x = halfExtents(0);
    hkReal y = halfExtents(1);
    hkReal z = halfExtents(2);
    hkReal third = mass * (1.0f / 3.0f);
    result.m_inertia.setIdentity();
    result.m_inertia(0, 0) = (y * y + z * z) * third;
    result.m_inertia(1, 1) = (x * x + z * z) * third;
    result.m_inertia(2, 2) = (x * x + y * y) * third;
    result.m_centerOfMass.setZero();
    result.m_mass = mass;
    result.m_volume = y * x * z * 8.0f;
    return 0;
}

// Turns the inertia about the origin into the one about the centre of mass.
void hkShiftInertiaToCenter(const hkVector4& shift, hkReal mass, hkMatrix3& inertia)
{
    inertia(0, 0) -= (shift(1) * shift(1) + shift(2) * shift(2)) * mass;
    inertia(1, 1) -= (shift(0) * shift(0) + shift(2) * shift(2)) * mass;
    inertia(2, 2) -= (shift(0) * shift(0) + shift(1) * shift(1)) * mass;
    inertia(0, 1) = inertia(1, 0) += mass * shift(0) * shift(1);
    inertia(1, 2) = inertia(2, 1) += mass * shift(2) * shift(1);
    inertia(2, 0) = inertia(0, 2) += mass * shift(0) * shift(2);
}

// Turns the inertia about the centre of mass into the one about the origin.
void hkShiftInertiaFromCenter(const hkVector4& shift, hkReal mass, hkMatrix3& inertia)
{
    inertia(0, 0) += (shift(1) * shift(1) + shift(2) * shift(2)) * mass;
    inertia(1, 1) += (shift(0) * shift(0) + shift(2) * shift(2)) * mass;
    inertia(2, 2) += (shift(0) * shift(0) + shift(1) * shift(1)) * mass;
    inertia(0, 1) = inertia(1, 0) -= mass * shift(0) * shift(1);
    inertia(1, 2) = inertia(2, 1) -= mass * shift(2) * shift(1);
    inertia(2, 0) = inertia(0, 2) -= mass * shift(0) * shift(2);
}

// Multiplies the mass and the inertia by a number.
void hkScaleMass(hkReal scale, hkMassProperties& properties)
{
    properties.m_mass *= scale;
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
            properties.m_inertia(row, column) *= scale;
        }
    }
}

// The integrals over a closed surface of triangles, by the divergence theorem: first over the
// projection of a triangle on the plane of two axes (a and b), then over the triangle, then over
// the volume.
static int s_axisA;
static int s_axisB;
static int s_axisC;

static hkReal s_projection1;
static hkReal s_projectionA;
static hkReal s_projectionB;
static hkReal s_projectionAa;
static hkReal s_projectionAb;
static hkReal s_projectionBb;
static hkReal s_projectionAaa;
static hkReal s_projectionAab;
static hkReal s_projectionAbb;
static hkReal s_projectionBbb;

static hkReal s_faceA;
static hkReal s_faceB;
static hkReal s_faceC;
static hkReal s_faceAa;
static hkReal s_faceBb;
static hkReal s_faceCc;
static hkReal s_faceAaa;
static hkReal s_faceBbb;
static hkReal s_faceCcc;
static hkReal s_faceAab;
static hkReal s_faceBbc;
static hkReal s_faceCca;

static hkReal s_volume;
static hkReal s_firstMoments[3];
static hkReal s_secondMoments[3];
static hkReal s_products[3];

static inline hkReal square(hkReal x)
{
    return x * x;
}

static inline hkReal cube(hkReal x)
{
    return x * x * x;
}

// The integrals of 1, a, b, a*a and so on over the projection of a triangle.
static void computeProjectionIntegrals(const hkVector4* corners)
{
    s_projection1 = s_projectionA = s_projectionB = s_projectionAa = s_projectionAb
        = s_projectionBb = s_projectionAaa = s_projectionAab = s_projectionAbb = s_projectionBbb
        = 0.0f;
    for (int i = 0; i < 3; i++) {
        hkReal a0 = corners[i](s_axisA);
        hkReal b0 = corners[i](s_axisB);
        hkReal a1 = corners[(i + 1) % 3](s_axisA);
        hkReal b1 = corners[(i + 1) % 3](s_axisB);
        hkReal da = a1 - a0;
        hkReal db = b1 - b0;
        hkReal a0_2 = a0 * a0;
        hkReal a0_3 = a0_2 * a0;
        hkReal a0_4 = a0_3 * a0;
        hkReal b0_2 = b0 * b0;
        hkReal b0_3 = b0_2 * b0;
        hkReal b0_4 = b0_3 * b0;
        hkReal a1_2 = a1 * a1;
        hkReal a1_3 = a1_2 * a1;
        hkReal b1_2 = b1 * b1;
        hkReal b1_3 = b1_2 * b1;
        hkReal c1 = a1 + a0;
        hkReal ca = a1 * c1 + a0_2;
        hkReal caa = a1 * ca + a0_3;
        hkReal caaa = a1 * caa + a0_4;
        hkReal cb = b1 * (b1 + b0) + b0_2;
        hkReal cbb = b1 * cb + b0_3;
        hkReal cbbb = b1 * cbb + b0_4;
        hkReal cab = 3.0f * a1_2 + 2.0f * a1 * a0 + a0_2;
        hkReal kab = a1_2 + 2.0f * a1 * a0 + 3.0f * a0_2;
        hkReal caab = a0 * cab + 4.0f * a1_3;
        hkReal kaab = a1 * kab + 4.0f * a0_3;
        hkReal cabb = 4.0f * b1_3 + 3.0f * b1_2 * b0 + 2.0f * b1 * b0_2 + b0_3;
        hkReal kabb = b1_3 + 2.0f * b1_2 * b0 + 3.0f * b1 * b0_2 + 4.0f * b0_3;
        s_projection1 += db * c1;
        s_projectionA += db * ca;
        s_projectionAa += db * caa;
        s_projectionAaa += db * caaa;
        s_projectionB += da * cb;
        s_projectionBb += da * cbb;
        s_projectionBbb += da * cbbb;
        s_projectionAb += db * (b1 * cab + b0 * kab);
        s_projectionAab += db * (b1 * caab + b0 * kaab);
        s_projectionAbb += da * (a1 * cabb + a0 * kabb);
    }
    s_projection1 *= 1.0f / 2.0f;
    s_projectionA *= 1.0f / 6.0f;
    s_projectionAa *= 1.0f / 12.0f;
    s_projectionAaa *= 1.0f / 20.0f;
    s_projectionB *= -1.0f / 6.0f;
    s_projectionBb *= -1.0f / 12.0f;
    s_projectionBbb *= -1.0f / 20.0f;
    s_projectionAb *= 1.0f / 24.0f;
    s_projectionAab *= 1.0f / 60.0f;
    s_projectionAbb *= -1.0f / 60.0f;
}

// The integrals over a triangle.
static void computeFaceIntegrals(const hkVector4* corners, const hkVector4& normal)
{
    computeProjectionIntegrals(corners);
    hkReal w = -normal(0) * corners[0](0) - normal(1) * corners[0](1) - normal(2) * corners[0](2);
    hkReal k1 = 1.0f / normal(s_axisC);
    hkReal k2 = k1 * k1;
    hkReal k3 = k2 * k1;
    hkReal k4 = k3 * k1;
    s_faceA = k1 * s_projectionA;
    s_faceB = k1 * s_projectionB;
    s_faceC = -k2
        * (normal(s_axisA) * s_projectionA + normal(s_axisB) * s_projectionB + w * s_projection1);
    s_faceAa = k1 * s_projectionAa;
    s_faceBb = k1 * s_projectionBb;
    s_faceCc = k3
        * (square(normal(s_axisA)) * s_projectionAa
            + 2.0f * normal(s_axisA) * normal(s_axisB) * s_projectionAb
            + square(normal(s_axisB)) * s_projectionBb
            + w * (2.0f * (normal(s_axisA) * s_projectionA + normal(s_axisB) * s_projectionB)
                + w * s_projection1));
    s_faceAaa = k1 * s_projectionAaa;
    s_faceBbb = k1 * s_projectionBbb;
    s_faceCcc = -k4
        * (cube(normal(s_axisA)) * s_projectionAaa
            + 3.0f * square(normal(s_axisA)) * normal(s_axisB) * s_projectionAab
            + 3.0f * normal(s_axisA) * square(normal(s_axisB)) * s_projectionAbb
            + cube(normal(s_axisB)) * s_projectionBbb
            + 3.0f * w
                * (square(normal(s_axisA)) * s_projectionAa
                    + 2.0f * normal(s_axisA) * normal(s_axisB) * s_projectionAb
                    + square(normal(s_axisB)) * s_projectionBb)
            + w * w
                * (3.0f * (normal(s_axisA) * s_projectionA + normal(s_axisB) * s_projectionB)
                    + w * s_projection1));
    s_faceAab = k1 * s_projectionAab;
    s_faceBbc = -k2
        * (normal(s_axisA) * s_projectionAbb + normal(s_axisB) * s_projectionBbb
            + w * s_projectionBb);
    s_faceCca = k3
        * (square(normal(s_axisA)) * s_projectionAaa
            + 2.0f * normal(s_axisA) * normal(s_axisB) * s_projectionAab
            + square(normal(s_axisB)) * s_projectionAbb
            + w * (2.0f * (normal(s_axisA) * s_projectionAa + normal(s_axisB) * s_projectionAb)
                + w * s_projectionA));
}

// The centre of mass and the inertia about it, from the integrals over the volume.
static void computeInertia(
    hkReal mass, hkReal density, hkVector4& centerOfMass, hkMatrix3& inertia)
{
    centerOfMass(0) = s_firstMoments[0] / s_volume;
    centerOfMass(1) = s_firstMoments[1] / s_volume;
    centerOfMass(2) = s_firstMoments[2] / s_volume;
    inertia(0, 0) = density * (s_secondMoments[1] + s_secondMoments[2]);
    inertia(1, 1) = density * (s_secondMoments[2] + s_secondMoments[0]);
    inertia(2, 2) = density * (s_secondMoments[0] + s_secondMoments[1]);
    inertia(0, 1) = inertia(1, 0) = -(density * s_products[0]);
    inertia(1, 2) = inertia(2, 1) = -(density * s_products[1]);
    inertia(2, 0) = inertia(0, 2) = -(density * s_products[2]);
    hkVector4& r = centerOfMass;
    inertia(0, 0) -= (r(1) * r(1) + r(2) * r(2)) * mass;
    inertia(1, 1) -= mass * (r(2) * r(2) + r(0) * r(0));
    inertia(2, 2) -= mass * (r(1) * r(1) + r(0) * r(0));
    inertia(0, 1) = inertia(1, 0) += mass * r(0) * r(1);
    inertia(1, 2) = inertia(2, 1) += mass * r(1) * r(2);
    inertia(2, 0) = inertia(0, 2) += mass * r(2) * r(0);
}

// A sphere with a wall of a given thickness.
int hkComputeHollowSphereMassProperties(
    hkReal radius, hkReal mass, hkReal thickness, hkMassProperties& result)
{
    if (mass <= 0.0f) {
        return 1;
    }
    if (radius <= thickness) {
        return 1;
    }
    if (thickness <= 0.0f) {
        return 1;
    }
    hkReal innerRadius = radius - thickness;
    hkReal outerVolume = radius * radius * radius * 4.18879020f;
    hkReal innerVolume = innerRadius * innerRadius * innerRadius * 4.18879020f;
    hkMassProperties outer;
    hkMassProperties inner;
    hkComputeSphereMassProperties(radius, outerVolume, outer);
    hkComputeSphereMassProperties(innerRadius, innerVolume, inner);
    result.m_centerOfMass.setZero();
    result.m_inertia = outer.m_inertia;
    result.m_inertia.sub(inner.m_inertia);
    result.m_mass = outer.m_mass - inner.m_mass;
    result.m_volume = outer.m_volume - inner.m_volume;
    hkScaleMass(mass / (outerVolume - innerVolume), result);
    return 0;
}

// A box with walls of a given thickness.
int hkComputeHollowBoxMassProperties(
    const hkVector4& halfExtents, hkReal mass, hkReal thickness, hkMassProperties& result)
{
    if (mass <= 0.0f || !(halfExtents(0) > thickness) || !(halfExtents(1) > thickness)
        || !(halfExtents(2) > thickness) || thickness <= 0.0f) {
        return 1;
    }
    hkVector4 innerExtents(
        halfExtents(0) - thickness, halfExtents(1) - thickness, halfExtents(2) - thickness);
    hkReal outerVolume = halfExtents(0) * halfExtents(2) * halfExtents(1) * 8.0f;
    hkReal innerVolume = innerExtents(2) * innerExtents(1) * innerExtents(0) * 8.0f;
    hkMassProperties outer;
    hkMassProperties inner;
    hkComputeBoxMassProperties(halfExtents, outerVolume, outer);
    hkComputeBoxMassProperties(innerExtents, innerVolume, inner);
    result.m_centerOfMass.setZero();
    result.m_inertia = outer.m_inertia;
    result.m_inertia.sub(inner.m_inertia);
    result.m_mass = outer.m_mass - inner.m_mass;
    result.m_volume = outer.m_volume - inner.m_volume;
    hkScaleMass(mass / (outerVolume - innerVolume), result);
    return 0;
}

// The mass properties of several bodies together.
int hkCombineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result)
{
    hkVector4 center;
    center.setZero();
    hkReal mass = 0.0f;
    hkReal volume = 0.0f;
    for (int i = 0; i < elements.getSize(); i++) {
        hkVector4 position;
        position.setTransformedPoint(
            elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        center.addMul(elements[i].m_properties.m_mass, position);
        mass += elements[i].m_properties.m_mass;
        volume += elements[i].m_properties.m_volume;
    }
    if (mass <= 0.0f) {
        return 1;
    }
    center.setMul(1.0f / mass);
    result.m_centerOfMass = center;
    result.m_mass = mass;
    result.m_volume = volume;
    result.m_inertia.setZero();
    for (int j = 0; j < elements.getSize(); j++) {
        hkRotation inertia;
        static_cast<hkMatrix3&>(inertia) = elements[j].m_properties.m_inertia;
        inertia.changeBasis(elements[j].m_transform.m_rotation);
        hkVector4 position;
        position.setTransformedPoint(
            elements[j].m_transform, elements[j].m_properties.m_centerOfMass);
        position.sub(center);
        hkShiftInertiaFromCenter(position, elements[j].m_properties.m_mass, inertia);
        result.m_inertia.add(inertia);
    }
    return 0;
}

static inline hkReal larger(hkReal a, hkReal b)
{
    return a > b ? a : b;
}

// Makes the inertia the same about every axis: the largest number of the diagonal takes the place
// of all three.
void hkMakeInertiaSpherical(hkMatrix3& inertia)
{
    hkReal largest = larger(larger(inertia(0, 0), inertia(1, 1)), inertia(2, 2));
    inertia.setZero();
    inertia(0, 0) = largest;
    inertia(1, 1) = largest;
    inertia(2, 2) = largest;
}

// The integrals over the volume.
static void computeVolumeIntegrals(const hkHullGeometry& geometry, const hkVector4& offset)
{
    int numTriangles = geometry.m_triangles.getSize();
    s_volume = s_firstMoments[0] = s_firstMoments[1] = s_firstMoments[2] = s_secondMoments[0]
        = s_secondMoments[1] = s_secondMoments[2] = s_products[0] = s_products[1] = s_products[2]
        = 0.0f;
    for (int i = 0; i < numTriangles; i++) {
        hkHullTriangle triangle = geometry.m_triangles[i];
        const hkVector4& a = geometry.m_points[triangle.m_a];
        const hkVector4& b = geometry.m_points[triangle.m_b];
        const hkVector4& c = geometry.m_points[triangle.m_c];
        hkVector4 corners[3];
        corners[0].setAdd(a, offset);
        corners[1].setAdd(b, offset);
        corners[2].setAdd(c, offset);
        hkVector4 first;
        first.setSub(corners[1], corners[0]);
        hkVector4 second;
        second.setSub(corners[2], corners[0]);
        hkVector4 normal;
        normal.setCross(first, second);
        hkReal length = normal.length3();
        if (length > 0.0f) {
            normal.setMul(1.0f / length);
            hkReal x = hkMath::fabs(normal(0));
            hkReal y = hkMath::fabs(normal(1));
            hkReal z = hkMath::fabs(normal(2));
            if (x > y && x > z) {
                s_axisC = 0;
            } else {
                s_axisC = y > z ? 1 : 2;
            }
            s_axisA = (s_axisC + 1) % 3;
            s_axisB = (s_axisA + 1) % 3;
            computeFaceIntegrals(corners, normal);
            s_volume += normal(0) * (s_axisA == 0 ? s_faceA : (s_axisB == 0 ? s_faceB : s_faceC));
            s_firstMoments[s_axisA] += normal(s_axisA) * s_faceAa;
            s_firstMoments[s_axisB] += normal(s_axisB) * s_faceBb;
            s_firstMoments[s_axisC] += normal(s_axisC) * s_faceCc;
            s_secondMoments[s_axisA] += normal(s_axisA) * s_faceAaa;
            s_secondMoments[s_axisB] += normal(s_axisB) * s_faceBbb;
            s_secondMoments[s_axisC] += normal(s_axisC) * s_faceCcc;
            s_products[s_axisA] += normal(s_axisA) * s_faceAab;
            s_products[s_axisB] += normal(s_axisB) * s_faceBbc;
            s_products[s_axisC] += normal(s_axisC) * s_faceCca;
        }
    }
    s_firstMoments[0] *= 1.0f / 2.0f;
    s_firstMoments[1] *= 1.0f / 2.0f;
    s_firstMoments[2] *= 1.0f / 2.0f;
    s_secondMoments[0] *= 1.0f / 3.0f;
    s_secondMoments[1] *= 1.0f / 3.0f;
    s_secondMoments[2] *= 1.0f / 3.0f;
    s_products[0] *= 1.0f / 2.0f;
    s_products[1] *= 1.0f / 2.0f;
    s_products[2] *= 1.0f / 2.0f;
}

// How far the points have to move for the middle of their box to lie at the origin.
static hkVector4 computeOffset(const hkArray<hkVector4>& points)
{
    hkVector4 center;
    center.setZero();
    hkVector4 lowest;
    lowest.set(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX);
    hkVector4 highest;
    highest.set(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);
    int numPoints = points.getSize();
    for (int i = 0; i < numPoints; i++) {
        hkVector4 point = points[i];
        lowest.setMin(point, lowest);
        highest.setMax(point, highest);
    }
    if (numPoints) {
        center.setAdd(lowest, highest);
        center.setMul(0.5f);
    }
    center.setNeg4(center);
    return center;
}

// A solid body with a closed surface of triangles.
int hkComputeGeometryMassProperties(
    const hkHullGeometry& geometry, hkReal mass, hkMassProperties& result)
{
    if (mass <= 0.0f) {
        return 1;
    }
    hkVector4 offset = computeOffset(geometry.m_points);
    offset(3) = 0.0f;
    computeVolumeIntegrals(geometry, offset);
    result.m_volume = s_volume;
    hkVector4 centerOfMass;
    hkMatrix3 inertia;
    computeInertia(mass, mass / s_volume, centerOfMass, inertia);
    centerOfMass.sub(offset);
    result.m_centerOfMass = centerOfMass;
    result.m_inertia = inertia;
    result.m_mass = mass;
    return 0;
}

static inline const hkReal* addBytes(const hkReal* p, int numBytes)
{
    return reinterpret_cast<const hkReal*>(reinterpret_cast<const char*>(p) + numBytes);
}

// Any points: the convex hull around them.
int hkComputeHullMassProperties(
    const hkReal* points, int stride, int numPoints, hkReal mass, hkMassProperties& result)
{
    if (mass <= 0.0f) {
        return 1;
    }
    hkArray<hkVector4> vertices;
    vertices.setSize(numPoints);
    const hkReal* point = points;
    for (int i = 0; i < numPoints; i++) {
        vertices[i](0) = point[0];
        vertices[i](1) = point[1];
        vertices[i](2) = point[2];
        point = addBytes(point, stride);
    }
    hkStridedPoints strided;
    strided.m_points = &vertices[0].x;
    strided.m_stride = sizeof(hkVector4);
    strided.m_numPoints = numPoints;
    hkHullGeometry geometry;
    hkArray<hkVector4> planes;
    hkBuildHull(strided, geometry, planes);
    hkComputeGeometryMassProperties(geometry, mass, result);
    result.m_mass = mass;
    return 0;
}

// A surface of triangles with a thickness. The mass of a triangle follows its area, or is the same
// for all.
int hkComputeSurfaceMassProperties(const hkHullGeometry& geometry, hkReal thickness,
                                   hkBool useAreas, hkReal mass, hkMassProperties& result)
{
    if (mass <= 0.0f) {
        return 1;
    }
    if (thickness <= 0.0f) {
        return 1;
    }
    hkMatrix3& inertia = result.m_inertia;
    inertia.setZero();
    hkVector4& centerOfMass = result.m_centerOfMass;
    centerOfMass.setZero();
    hkArray<hkReal> areas;
    areas.setSize(geometry.m_triangles.getSize());
    hkReal total = 0.0f;
    for (int i = 0; i < geometry.m_triangles.getSize(); i++) {
        const hkHullTriangle& triangle = geometry.m_triangles[i];
        hkVector4 a = geometry.m_points[triangle.m_a];
        hkVector4 b = geometry.m_points[triangle.m_b];
        hkVector4 c = geometry.m_points[triangle.m_c];
        hkVector4 first;
        first.setSub(c, b);
        hkVector4 second;
        second.setSub(a, b);
        hkVector4 normal;
        normal.setCross(first, second);
        hkReal doubleArea = normal.length3();
        if (useAreas) {
            if (doubleArea < 1e-5f) {
                areas[i] = 5e-6f;
            } else {
                areas[i] = doubleArea * 0.5f;
            }
        } else {
            areas[i] = 1.0f;
        }
        total += areas[i];
    }
    for (int j = 0; j < geometry.m_triangles.getSize(); j++) {
        const hkHullTriangle& triangleCorners = geometry.m_triangles[j];
        hkVector4 a = geometry.m_points[triangleCorners.m_a];
        hkVector4 b = geometry.m_points[triangleCorners.m_b];
        hkVector4 c = geometry.m_points[triangleCorners.m_c];
        hkReal triangleMass = 1.0f / total * areas[j] * mass;
        hkMassProperties triangle;
        hkComputeTriangleMassProperties(a, b, c, triangleMass, thickness, triangle);
        hkMatrix3 triangleInertia = triangle.m_inertia;
        hkVector4 triangleCenter = triangle.m_centerOfMass;
        centerOfMass.addMul(triangleMass, triangle.m_centerOfMass);
        hkShiftInertiaFromCenter(triangleCenter, triangleMass, triangleInertia);
        inertia.add(triangleInertia);
    }
    result.m_mass = mass;
    centerOfMass.setMul(1.0f / mass);
    hkShiftInertiaToCenter(centerOfMass, mass, inertia);
    return 0;
}

// Adds a shape of density 1 in some place to the result.
static void addShape(const hkShape* shape, const hkTransform& transform, hkMassProperties& result)
{
    hkMassProperties properties;
    switch (shape->getType()) {
    case HK_SHAPE_SPHERE: {
        const hkSphereShape* sphere = static_cast<const hkSphereShape*>(shape);
        hkComputeSphereMassProperties(sphere->m_radius, 1.0f, properties);
        break;
    }
    case HK_SHAPE_BOX: {
        const hkBoxShape* box = static_cast<const hkBoxShape*>(shape);
        hkVector4 halfExtents = box->m_halfExtents;
        hkComputeBoxMassProperties(halfExtents, 1.0f, properties);
        break;
    }
    case HK_SHAPE_CONVEX_VERTICES: {
        const hkConvexShape* convex = static_cast<const hkConvexShape*>(shape);
        hkSphereRepShape::SpheresInfo info;
        convex->getSpheresInfo(info);
        hkArray<hkVector4> buffer;
        if (info.m_useBuffer) {
            buffer.setSize(info.m_numSpheres);
        }
        const hkVector4* spheres = convex->getSpheres(buffer.begin());
        hkArray<hkVector4> points;
        points.setSize(info.m_numSpheres);
        for (int i = 0; i < info.m_numSpheres; i++) {
            points[i] = spheres[i];
        }
        hkComputeHullMassProperties(
            &points[0].x, sizeof(hkVector4), points.getSize(), 1.0f, properties);
        break;
    }
    case HK_SHAPE_TRIANGLE: {
        const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(shape);
        hkVector4 a = triangle->m_vertexA;
        hkVector4 b = triangle->m_vertexB;
        hkVector4 c = triangle->m_vertexC;
        hkComputeTriangleMassProperties(a, b, c, 1.0f, triangle->m_radius, properties);
        break;
    }
    case HK_SHAPE_BV: {
        const hkBvShape* bv = static_cast<const hkBvShape*>(shape);
        addShape(bv->m_childShape, transform, result);
        return;
    }
    case HK_SHAPE_TRANSFORM: {
        const hkTransformShape* moved = static_cast<const hkTransformShape*>(shape);
        hkTransform childTransform;
        childTransform.setMul(transform, moved->m_transform);
        addShape(moved->m_childShape, childTransform, result);
        return;
    }
    case HK_SHAPE_MULTI_SPHERE: {
        const hkMultiSphereShape* spheres = static_cast<const hkMultiSphereShape*>(shape);
        for (int i = 0; i < spheres->m_numSpheres; i++) {
            hkTransform sphereTransform = transform;
            const hkVector4& center = spheres->m_spheres[i];
            sphereTransform.m_translation.setTransformedPoint(sphereTransform, center);
            hkSphereShape sphere(center(3));
            addShape(&sphere, sphereTransform, result);
        }
        return;
    }
    case HK_SHAPE_COLLECTION:
    case HK_SHAPE_BV_TREE:
    case HK_SHAPE_LIST:
    case HK_SHAPE_MOPP: {
        if (shape->getType() == HK_SHAPE_BV_TREE || shape->getType() == HK_SHAPE_MOPP) {
            shape = static_cast<const hkBvTreeShape*>(shape)->m_collection;
        }
        const hkShapeCollection* collection = static_cast<const hkShapeCollection*>(shape);
        for (int key = collection->getFirstKey(); key != -1; key = collection->getNextKey(key)) {
            hkShapeBuffer buffer;
            const hkShape* child = collection->getChildShape(key, buffer);
            if (child) {
                addShape(child, transform, result);
            }
        }
        return;
    }
    case HK_SHAPE_CAPSULE: {
        const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(shape);
        hkComputeCapsuleMassProperties(
            capsule->m_vertexA, capsule->m_vertexB, capsule->m_radius, 1.0f, properties);
        break;
    }
    case HK_SHAPE_PLANE:
        break;
    case HK_SHAPE_CONVEX_SWEEP:
        addShape(static_cast<const hkConvexSweepShape*>(shape)->m_childShape, transform, result);
        return;
    default:
        return;
    }
    if (properties.m_volume != 0.0f) {
        hkScaleMass(properties.m_volume, properties);
        hkArray<hkMassElement> elements;
        {
            hkMassElement before;
            before.m_properties = result;
            elements.expandOne() = before;
        }
        {
            hkMassElement added;
            added.m_properties = properties;
            added.m_transform = transform;
            elements.expandOne() = added;
        }
        hkCombineMassProperties(elements, result);
    }
}

// Gives the constructor data of a body the mass properties of a shape for a mass.
void hkSetShapeMassProperties(const hkShape* shape, hkReal mass, hkRigidBodyCinfo& info)
{
    hkMassElement element;
    element.m_properties.m_centerOfMass.setZero();
    element.m_properties.m_inertia.setZero();
    element.m_properties.m_mass = 0.0f;
    element.m_properties.m_volume = 0.0f;
    element.m_transform.setIdentity();
    addShape(shape, element.m_transform, element.m_properties);
    if (element.m_properties.m_volume != 0.0f) {
        hkScaleMass(mass / element.m_properties.m_volume, element.m_properties);
        info.m_mass = element.m_properties.m_mass;
        info.m_centerOfMass = element.m_properties.m_centerOfMass;
        info.m_inertia = element.m_properties.m_inertia;
    }
}

// The mass properties of any shape for a mass.
void hkComputeShapeMassProperties(const hkShape* shape, hkReal mass, hkMassProperties& result)
{
    hkMassElement element;
    element.m_properties.m_centerOfMass.setZero();
    element.m_properties.m_inertia.setZero();
    element.m_properties.m_mass = 0.0f;
    element.m_properties.m_volume = 0.0f;
    element.m_transform.setIdentity();
    addShape(shape, element.m_transform, element.m_properties);
    if (element.m_properties.m_volume != 0.0f) {
        hkScaleMass(mass / element.m_properties.m_volume, element.m_properties);
        result = element.m_properties;
    }
}
