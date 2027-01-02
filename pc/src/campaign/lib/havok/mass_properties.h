// mass_properties.h -- the volume, mass, centre of mass and inertia of shapes
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MASS_PROPERTIES_H
#define CAMPAIGN_LIB_HAVOK_MASS_PROPERTIES_H

#include "hk_array.h"
#include "hk_math.h"

class hkShape;
struct hkHullGeometry;
class hkRigidBodyCinfo;

struct hkMassProperties {
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertia.setZero();
    }

    hkReal m_volume;
    hkReal m_mass;
    hkVector4 m_centerOfMass;
    hkMatrix3 m_inertia;
};

// A part of a body and where it is.
struct hkMassElement {
    hkMassElement() { m_transform.setIdentity(); } // 0x1d2f60

    hkMassProperties m_properties;
    hkTransform m_transform;
};

// All of these return 0 when the result is good and 1 when it is not.
int hkComputeSphereMassProperties(hkReal radius, hkReal mass, hkMassProperties& result); // 0x571b40
int hkComputeBoxMassProperties(
    const hkVector4& halfExtents, hkReal mass, hkMassProperties& result); // 0x571be0
int hkComputeHollowSphereMassProperties(
    hkReal radius, hkReal mass, hkReal thickness, hkMassProperties& result); // 0x572660
int hkComputeHollowBoxMassProperties(const hkVector4& halfExtents, hkReal mass, hkReal thickness,
                                     hkMassProperties& result); // 0x572780
int hkCombineMassProperties(
    const hkArray<hkMassElement>& elements, hkMassProperties& result); // 0x5728e0
int hkComputeGeometryMassProperties(
    const hkHullGeometry& geometry, hkReal mass, hkMassProperties& result); // 0x573210
int hkComputeHullMassProperties(const hkReal* points, int stride, int numPoints, hkReal mass,
                                hkMassProperties& result); // 0x573440
int hkComputePointsMassProperties(const hkReal* points, int stride, int numPoints, hkReal mass,
                                  hkMassProperties& result); // 0x5736b0
int hkComputeCapsuleMassProperties(const hkVector4& start, const hkVector4& end, hkReal radius,
                                   hkReal mass, hkMassProperties& result); // 0x573cd0
int hkComputeTriangleMassProperties(const hkVector4& a, const hkVector4& b, const hkVector4& c,
                                    hkReal mass, hkReal thickness,
                                    hkMassProperties& result); // 0x5746d0
int hkComputeSurfaceMassProperties(const hkHullGeometry& geometry, hkReal thickness,
                                   hkBool useAreas, hkReal mass,
                                   hkMassProperties& result); // 0x575250

// Moves the point about which an inertia is given to the centre of mass and away from it.
void hkShiftInertiaToCenter(const hkVector4& shift, hkReal mass, hkMatrix3& inertia);   // 0x571cb0
void hkShiftInertiaFromCenter(const hkVector4& shift, hkReal mass, hkMatrix3& inertia); // 0x571d50

// Multiplies the mass and the inertia by a number.
void hkScaleMass(hkReal scale, hkMassProperties& properties); // 0x571df0
// Makes the inertia the same about every axis: the largest one of the three.
void hkMakeInertiaSpherical(hkMatrix3& inertia); // 0x572b60

// The mass properties of any shape for a mass.
void hkSetShapeMassProperties(
    const hkShape* shape, hkReal mass, hkRigidBodyCinfo& info); // 0x575ea0
void hkComputeShapeMassProperties(
    const hkShape* shape, hkReal mass, hkMassProperties& result); // 0x5760c0

#endif // CAMPAIGN_LIB_HAVOK_MASS_PROPERTIES_H
