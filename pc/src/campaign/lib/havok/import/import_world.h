// import_world.h -- the world in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "World".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_WORLD_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_WORLD_H

#include "../collision_filters.h"
#include "../hk_world.h"
#include "import_geometry.h"
#include "import_markers.h"
#include "import_subspace.h"
#include "import_transform.h"

class hkImportWorld : public hkImportObject {
public:
    hkImportWorld(hkWorld* world, hkImportTransform::Mode mode);
    virtual ~hkImportWorld();
    virtual const char* getTypeName() const;
    virtual int getCount() const;

    hkWorld* getHavokWorld() const { return m_world; }
    const hkImportTransform& getTransform() const { return m_transform; }
    hkImportGeometry* findGeometry(const char* name) const;
    hkImportMarker* findMarker(const char* name) const;
    hkImportMarkerList* findMarkerList(const char* name) const;
    hkImportSubspace* getSubspace(int index) const;
    int getNumRigidBodies() const;
    hkImportRigidBody* findRigidBody(const char* name) const;
    hkImportRigidBody* findRigidBody(hkRigidBody* body) const;
    hkImportRigidBody* getRigidBody(int index) const;
    hkImportRigidBodyCollection* findCollection(const char* name) const;
    hkImportAction* findAction(const char* name) const;
    int getNumConstraints() const;
    hkImportConstraint* findConstraint(const char* name) const;
    hkImportConstraint* getConstraint(int index) const;
    hkVector4 getGravity() const;
    hkReal getTolerance() const;
    int getNumCollections() const;
    hkImportRigidBodyCollection* getCollection(int index) const;
    int getNumActions() const;
    hkImportAction* getAction(int index) const;

    void addGeometry(hkImportGeometry* geometry) { m_geometries.pushBack(geometry); }
    void addMarkerList(hkImportMarkerList* list) { m_markerLists.pushBack(list); }
    void addSubspace(hkImportSubspace* subspace) { m_subspaces.pushBack(subspace); }
    void addCollisionFilter(hkCollisionFilter* filter);
    void disableCollisionsBetween(hkEntity* a, hkEntity* b);
    void disableCollisionsBetweenGroups(unsigned int groupsA, unsigned int groupsB);
    void read(hkImportStream& stream, hkImportLog& log);

    static int s_count; // 0x111cf4bc

    hkArray<hkImportSubspace*> m_subspaces;
    hkArray<hkImportGeometry*> m_geometries;
    hkArray<hkImportMarkerList*> m_markerLists;
    hkWorld* m_world;
    hkReal m_scale;
    hkImportTransform m_transform;
    hkPairwiseCollisionFilter* m_pairFilter;
    hkGroupCollisionFilter* m_groupFilter;
    hkBool unk_158;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_WORLD_H
