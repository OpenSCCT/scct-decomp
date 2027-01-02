// import_collections.h -- the groups of bodies in a Havok 1 .hke file
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_COLLECTIONS_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_COLLECTIONS_H

#include "../hk_world.h"
#include "../singleton_registry.h"
#include "import_object.h"

class hkImportRigidBody;
class hkImportSubspace;
class hkRigidBody;

// A group of bodies in a subspace.
class hkImportCollection : public hkImportObject {
public:
    hkImportCollection(hkImportSubspace* subspace); // 0x588320
    virtual ~hkImportCollection();                  // 0x588340
    virtual void read(hkImportStream& stream, hkImportLog& log) = 0;

    hkImportSubspace* getSubspace() const { return m_subspace; }

    hkImportSubspace* m_subspace;
};

class hkImportRigidBodyCollection : public hkImportCollection {
public:
    hkImportRigidBodyCollection(hkImportSubspace* subspace);
    virtual ~hkImportRigidBodyCollection();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);

    int getNumRigidBodies() const { return m_rigidBodies.getSize(); }
    hkImportRigidBody* getRigidBody(int index) const { return m_rigidBodies[index]; }
    hkImportRigidBody* findRigidBody(const char* name) const;
    hkImportRigidBody* findRigidBody(hkRigidBody* body) const;

    static int s_count; // 0x111cf4dc

    hkArray<hkImportRigidBody*> m_rigidBodies;
};

// Makes the reader when it knows the type.
class hkCollectionImporter : public hkBaseObject {
public:
    virtual hkImportRigidBodyCollection* create(const hkImportToken& type,
        hkImportSubspace* subspace) = 0;
};

// Knows the type "RBCollection".
class hkRigidBodyCollectionImporter : public hkCollectionImporter,
                                      public hkLazySingleton<hkRigidBodyCollectionImporter> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    virtual hkImportRigidBodyCollection* create(const hkImportToken& type,
        hkImportSubspace* subspace); // 0x5841e0
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_COLLECTIONS_H
