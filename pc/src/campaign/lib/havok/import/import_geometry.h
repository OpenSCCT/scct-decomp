// import_geometry.h -- the geometries in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "Geometry" and its only type
// "Inline".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_GEOMETRY_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_GEOMETRY_H

#include "../point_shapes.h"
#include "import_object.h"

class hkImportWorld;

// A geometry of the world. It holds a shape of each kind that the triangles allow.
class hkImportGeometry : public hkImportObject {
public:
    // What the file asks for.
    enum Type { MESH = 0, HULL = 1, BOX = 2, CAPSULE = 3 };

    hkImportGeometry(hkImportWorld* world); // 0x584bc0
    virtual ~hkImportGeometry();            // 0x584ad0
    virtual hkString getName() const;       // 0x584b70
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log) = 0;

    static int s_count; // 0x111cf4e8

    hkImportWorld* m_world;
    hkSimpleMeshShape* m_mesh;
    hkMoppBvTreeShape* m_tree;
    hkConvexVerticesShape* m_hull;
    hkBoxShape* m_box;
    hkCapsuleShape* m_capsule;
    hkTransform m_transform;
    Type m_type;
};

// A geometry whose triangles stand in the file itself.
class hkImportInlineGeometry : public hkImportGeometry {
public:
    hkImportInlineGeometry(hkImportWorld* world) : hkImportGeometry(world) {}
    virtual void read(hkImportStream& stream, hkImportLog& log); // 0x582360
};

// Whether the points are the corners of a box: finds its size and the turn and movement from the
// points to the box (0x581260).
hkBool hkFindBox(const hkHullGeometry& geometry, hkVector4& halfExtents, hkTransform& transform,
    hkReal tolerance);

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_GEOMETRY_H
