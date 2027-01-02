// import_hinge.h -- a hinge in a Havok 1 .hke file
//
// The names in this file are invented; the file calls the object "Hinge".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_HINGE_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_HINGE_H

#include "../constraints/hinge_constraint.h"
#include "../constraints/limited_hinge_constraint.h"
#include "import_constraints.h"

class hkImportHinge : public hkImportConstraint {
public:
    hkImportHinge(hkImportConstraintSolver* solver);
    virtual ~hkImportHinge();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkConstraint* getConstraint() const;

    hkBool isLimited() const { return m_isLimited; }

    static int s_count; // 0x111cf508

    hkImportRigidBody* m_bodyA;
    hkImportRigidBody* m_bodyB;
    hkHingeConstraint* m_constraint;
    hkLimitedHingeConstraint* m_limitedConstraint;
    hkBool m_isLimited;
};

typedef hkConstraintImporterOf<hkImportHinge> hkHingeImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_HINGE_H
