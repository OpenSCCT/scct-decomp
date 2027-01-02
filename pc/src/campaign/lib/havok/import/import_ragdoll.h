// import_ragdoll.h -- the joint of a limb in a Havok 1 .hke file
//
// The names in this file are invented; the file calls the object "Ragdoll".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_RAGDOLL_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_RAGDOLL_H

#include "../constraints/ragdoll_constraint.h"
#include "import_constraints.h"

class hkImportRagdoll : public hkImportConstraint {
public:
    hkImportRagdoll(hkImportConstraintSolver* solver);
    virtual ~hkImportRagdoll();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkConstraint* getConstraint() const;

    static int s_count; // 0x111cf504

    hkImportRigidBody* m_referenceBody;
    hkImportRigidBody* m_attachedBody;
    hkRagdollConstraint* m_constraint;
};

typedef hkConstraintImporterOf<hkImportRagdoll> hkRagdollImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_RAGDOLL_H
