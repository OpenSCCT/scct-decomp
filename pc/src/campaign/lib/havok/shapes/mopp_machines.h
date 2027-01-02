// mopp_machines.h -- the machines that run the program of a tree of boxes
//
// A mopp is a small program. A machine runs it with a sphere, a box or a ray and finds the numbers of the shapes that
// it can meet. All names here are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_MACHINES_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_MACHINES_H

#include "../mopp_code.h"
#include "solid_shapes.h"

// The state of a part of the program for a sphere.
struct hkMoppSphereQuery {
    int m_x;
    int m_y;
    int m_z;
    int m_radius;
    int m_offsetX;
    int m_offsetY;
    int m_offsetZ;
    int m_keyOffset;
    int m_shift;
    int m_properties[1];
};

// Finds the shapes near a sphere. The numbers of the program have 16 bits behind the point.
class __declspec(align(16)) hkMoppSphereMachine {
public:
    void query(const hkMoppCode* code, const hkVector4& sphere, hkArray<hkShapeKey>& keys); // 0x50e660
    void run(const hkMoppSphereQuery* query, const unsigned char* program);                 // 0x50e020

    // Takes a shape that was found.
    void addKey(hkShapeKey key, int property); // 0x50dff0

    hkArray<hkShapeKey>* m_keys; // 0x00
    int unk_04[3];
    int m_x; // 0x10
    int m_y;
    int m_z;
    int m_radius;
};

// The state of a part of the program for a box.
struct hkMoppBoxQuery {
    int m_maxX;
    int m_maxY;
    int m_maxZ;
    int unk_0c;
    int m_minX;
    int m_minY;
    int m_minZ;
    int unk_1c;
    int m_offsetX;
    int m_offsetY;
    int m_offsetZ;
    int m_keyOffset;
    int m_shift;
    int m_properties[1];
};

// Finds the shapes near a box.
class __declspec(align(16)) hkMoppBoxMachine {
public:
    void query(const hkMoppCode* code, const hkTransform& transform, const hkVector4& halfExtents, hkReal tolerance,
               hkArray<hkShapeKey>& keys);                                                // 0x50f190
    void query(const hkMoppCode* code, const hkAabb& box, hkArray<hkShapeKey>& keys);     // 0x50f420
    void start(const hkVector4& min, const hkVector4& max, hkMoppBoxQuery& query);        // 0x50e740
    void start(const hkVector4& halfExtents, const hkTransform& transform, hkReal tolerance, hkMoppBoxQuery& query); // 0x50e850
    void run(const hkMoppBoxQuery* query, const unsigned char* program);                  // 0x50eab0

    // Takes a shape that was found.
    void addKey(hkShapeKey key, int property) { m_keys->pushBack(key); }

    hkArray<hkShapeKey>* m_keys; // 0x00
    int unk_04[3];
    int m_maxX; // 0x10
    int m_maxY;
    int m_maxZ;
    int unk_1c;
    int m_minX; // 0x20
    int m_minY;
    int m_minZ;
    int unk_2c;
    const hkMoppCode* m_code; // 0x30
};

// The state of a part of the program for a ray.
struct hkMoppRayQuery {
    hkVector4 m_offset;
    int m_shift;
    hkReal m_scale;
    int m_keyOffset;
    int m_properties[1];
};

// The part of a ray that is still open.
struct hkMoppRay {
    hkVector4 m_from;
    hkVector4 m_to;
};

// Finds where a ray meets the shapes.
class __declspec(align(16)) hkMoppRayMachine {
public:
    hkMoppRayMachine() { m_input.m_shapeFilter = 0; }

    hkBool castRay(const hkShapeCollection* collection, const hkMoppCode* code, const hkShapeRayCastInput& input,
                   hkShapeRayCastOutput& output); // 0x510ac0
    void castRay(const hkShapeCollection* collection, const hkMoppCode* code, const hkShapeRayCastInput& input,
                 const hkCollisionBody& body, hkRayHitCollector& collector); // 0x510c30
    void addKey(hkShapeKey key, int property);                               // 0x50f810
    void run(const hkMoppRayQuery* query, const unsigned char* program, hkMoppRay* ray); // 0x50f970

    int unk_00[4];
    const hkMoppCode* m_code;       // 0x10
    hkReal m_inverseScale;          // 0x14
    int unk_18[2];
    hkShapeRayCastInput m_input;    // 0x20
    hkBool m_hit;                   // 0x50
    hkReal m_earlyOutHitFraction;   // 0x54
    hkShapeRayCastOutput* m_output; // 0x58
    hkRayHitCollector* m_collector; // 0x5c
    const hkCollisionBody* m_body;  // 0x60
    const hkShapeCollection* m_collection; // 0x64
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_MACHINES_H
