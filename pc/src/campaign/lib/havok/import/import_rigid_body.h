// import_rigid_body.h -- a body in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "RigidBody".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_RIGID_BODY_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_RIGID_BODY_H

#include "../hk_array.h"
#include "../rigid_body.h"
#include "import_object.h"

class hkImportPrimitive;
class hkImportRigidBodyCollection;

class hkImportRigidBody : public hkImportObject {
public:
    hkImportRigidBody(hkImportRigidBodyCollection* collection);
    virtual ~hkImportRigidBody();
    virtual const char* getTypeName() const;
    virtual int getCount() const;

    hkImportRigidBodyCollection* getCollection() const { return m_collection; }
    hkRigidBody* getRigidBody() const { return m_body; }
    // From the numbers of the file to the body: Havok 1 let the origin of a body differ from its
    // centre of mass.
    const hkTransform& getTransform() const { return m_transform; }
    hkBool isInactive() const { return m_isInactive; }
    void setInactive(hkBool isInactive) { m_isInactive = isInactive; }
    void read(hkImportStream& stream, hkImportLog& log); // 0x586ce0

    static int s_count; // 0x111cf4fc

    hkImportRigidBodyCollection* m_collection;
    hkArray<hkImportPrimitive*> m_primitives;
    hkRigidBody* m_body;
    hkBool m_isCollisionDisabled;
    hkBool m_isInactive;
    hkTransform m_transform;
    // What the centre of mass and the place of a single shape changed. There is none when nothing
    // did.
    hkTransform* m_correction;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_RIGID_BODY_H
