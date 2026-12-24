// import_subspace.h -- a part of the world in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "Subspace".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_SUBSPACE_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_SUBSPACE_H

#include "import_actions.h"
#include "import_collections.h"

class hkImportWorld;

class hkImportSubspace : public hkImportObject {
public:
    hkImportSubspace(hkImportWorld* world);
    virtual ~hkImportSubspace();
    virtual const char* getTypeName() const;
    virtual int getCount() const;

    hkImportWorld* getWorld() const { return m_world; }
    const hkVector4& getGravity() const { return m_gravity; }
    hkReal getTolerance() const { return m_tolerance; }
    int getNumCollections() const { return m_collections.getSize(); }
    hkImportRigidBodyCollection* getCollection(int index) const { return m_collections[index]; }
    int getNumActions() const { return m_actions.getSize(); }
    hkImportAction* getAction(int index) const { return m_actions[index]; }

    hkImportRigidBodyCollection* findCollection(const char* name) const;
    hkImportAction* findAction(const char* name) const;
    hkImportRigidBody* findRigidBody(const char* name) const;
    hkImportRigidBody* findRigidBody(hkRigidBody* body) const;
    int getNumConstraints() const;
    hkImportConstraint* findConstraint(const char* name) const;
    hkImportConstraint* getConstraint(int index) const;
    int getNumRigidBodies() const;
    hkImportRigidBody* getRigidBody(int index) const;

    void read(hkImportStream& stream, hkImportLog& log);

    static int s_count; // 0x111cf4d0

    hkImportWorld* m_world;
    hkVector4 m_gravity;
    hkReal m_tolerance;
    hkArray<hkImportAction*> m_actions;
    hkArray<hkImportRigidBodyCollection*> m_collections;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_SUBSPACE_H
