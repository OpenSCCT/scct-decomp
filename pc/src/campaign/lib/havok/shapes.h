// shapes.h -- the shapes of the Havok library
//
// The class names and the names of the members are those of the library's own class descriptions.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_H

#include "hk_math.h"

class hkShape : public hkCountedObject {
public:
    int m_userData;
};

// A convex shape with a rounded surface.
class hkConvexShape : public hkShape {
public:
    hkReal m_radius;
};

class hkSphereShape : public hkConvexShape {
};

// Two points and a radius.
class hkCapsuleShape : public hkConvexShape {
public:
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
};

// A box around the origin.
class hkBoxShape : public hkConvexShape {
public:
    hkVector4 m_halfExtents;
};

class hkTriangleShape : public hkConvexShape {
public:
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
    hkVector4 m_vertexC;
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_H
