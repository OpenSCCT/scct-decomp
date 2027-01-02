// import_primitives.h -- the primitives of a body in a Havok 1 .hke file: the shapes and their
// masses
//
// The names in this file are invented; the reader calls the objects "GeometricPrimitive" and
// "SphericalPrimitive".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_PRIMITIVES_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_PRIMITIVES_H

#include "../shapes.h"
#include "../singleton_registry.h"
#include "import_object.h"

class hkImportRigidBody;

// A primitive of a body.
class hkImportPrimitive : public hkImportObject {
public:
    hkImportPrimitive(hkImportRigidBody* body); // 0x58f220
    virtual ~hkImportPrimitive();               // 0x58f120
    virtual hkString getName() const;           // 0x58f1d0
    virtual void read(hkImportStream& stream, hkImportLog& log) = 0;
    virtual hkShape* getShape() const { return m_shape; } // 0x58eb20

    // What stands before and behind the part that depends on the type.
    void readEnd(hkImportStream& stream, hkImportLog& log);   // 0x58f150
    void readStart(hkImportStream& stream, hkImportLog& log); // 0x58f2a0

    hkImportRigidBody* m_body;
    hkReal m_mass;
    hkTransform m_transform;
    int m_collisionMask;
    hkBool m_isCollisionDisabled;
    hkShape* m_shape;
};

// A primitive that uses a geometry of the world.
class hkImportGeometricPrimitive : public hkImportPrimitive {
public:
    hkImportGeometricPrimitive(hkImportRigidBody* body);
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);

    static int s_count; // 0x111cf51c
};

// A sphere.
class hkImportSphericalPrimitive : public hkImportPrimitive {
public:
    hkImportSphericalPrimitive(hkImportRigidBody* body);
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);

    static int s_count; // 0x111cf520
};

// Makes the reader when it knows the type.
class hkPrimitiveImporter : public hkBaseObject {
public:
    virtual hkImportPrimitive* create(const hkImportToken& type, hkImportRigidBody* body,
        hkImportLog& log) = 0;
};

// The primitive that a type of the file needs. Each class has one importer.
template<class T> class hkPrimitiveImporterOf : public hkLazySingleton<hkPrimitiveImporterOf<T> >,
                                                public hkPrimitiveImporter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    virtual hkImportPrimitive* create(const hkImportToken& type, hkImportRigidBody* body,
        hkImportLog& log);
};

typedef hkPrimitiveImporterOf<hkImportGeometricPrimitive> hkGeometricPrimitiveImporter;
typedef hkPrimitiveImporterOf<hkImportSphericalPrimitive> hkSphericalPrimitiveImporter;

// Knows the type "PlanarPrimitive", which has no counterpart.
class hkPlanarPrimitiveImporter : public hkLazySingleton<hkPlanarPrimitiveImporter>,
    public hkPrimitiveImporter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    virtual hkImportPrimitive* create(const hkImportToken& type, hkImportRigidBody* body,
        hkImportLog& log);
};

// All of them.
class hkPrimitiveImporterList : public hkLazySingleton<hkPrimitiveImporterList> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    hkPrimitiveImporterList(); // 0x5896e0

    hkImportPrimitive* create(const hkImportToken& type, hkImportRigidBody* body, hkImportLog& log);

    hkArray<hkPrimitiveImporter*> m_importers;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_PRIMITIVES_H
