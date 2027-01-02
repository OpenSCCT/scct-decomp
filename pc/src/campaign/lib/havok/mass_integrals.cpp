// mass_integrals.cpp -- the mass properties of a solid body with a closed surface of triangles
//
// The names are invented. Every number of this file lies in a section of its own, so that the gate can find the place
// of each one.
#include "mass_properties.h"
#include "hull/convex_hull.h"
#include "hull/hull_points.h"
#include "hull/hull_topology.h"
#include <float.h>

// The integrals over a closed surface of triangles, by the divergence theorem: first over the
// projection of a triangle on the plane of two axes (a and b), then over the triangle, then over
// the volume.
#pragma bss_seg(".bss$01")
static int s_axisA;
#pragma bss_seg(".bss$02")
static int s_axisB;
#pragma bss_seg(".bss$03")
static int s_axisC;

#pragma bss_seg(".bss$04")
static hkReal s_projection1;
#pragma bss_seg(".bss$05")
static hkReal s_projectionA;
#pragma bss_seg(".bss$06")
static hkReal s_projectionB;
#pragma bss_seg(".bss$07")
static hkReal s_projectionAa;
#pragma bss_seg(".bss$08")
static hkReal s_projectionAb;
#pragma bss_seg(".bss$09")
static hkReal s_projectionBb;
#pragma bss_seg(".bss$10")
static hkReal s_projectionAaa;
#pragma bss_seg(".bss$11")
static hkReal s_projectionAab;
#pragma bss_seg(".bss$12")
static hkReal s_projectionAbb;
#pragma bss_seg(".bss$13")
static hkReal s_projectionBbb;

#pragma bss_seg(".bss$14")
static hkReal s_faceA;
#pragma bss_seg(".bss$15")
static hkReal s_faceB;
#pragma bss_seg(".bss$16")
static hkReal s_faceC;
#pragma bss_seg(".bss$17")
static hkReal s_faceAa;
#pragma bss_seg(".bss$18")
static hkReal s_faceBb;
#pragma bss_seg(".bss$19")
static hkReal s_faceCc;
#pragma bss_seg(".bss$20")
static hkReal s_faceAaa;
#pragma bss_seg(".bss$21")
static hkReal s_faceBbb;
#pragma bss_seg(".bss$22")
static hkReal s_faceCcc;
#pragma bss_seg(".bss$23")
static hkReal s_faceAab;
#pragma bss_seg(".bss$24")
static hkReal s_faceBbc;
#pragma bss_seg(".bss$25")
static hkReal s_faceCca;

#pragma bss_seg(".bss$26")
static hkReal s_volume;
#pragma bss_seg(".bss$27")
static hkReal s_firstMoments[3];
#pragma bss_seg(".bss$28")
static hkReal s_secondMoments[3];
#pragma bss_seg(".bss$29")
static hkReal s_products[3];

#pragma bss_seg()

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
