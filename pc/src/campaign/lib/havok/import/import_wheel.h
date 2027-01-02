// import_wheel.h -- the joint of a wheel in a Havok 1 .hke file
//
// The names in this file are invented; the file calls the object "Carwheel".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_WHEEL_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_WHEEL_H

#include "../constraints/wheel_constraint.h"
#include "import_constraints.h"

class hkImportWheel : public hkImportConstraint {
public:
    hkImportWheel(hkImportConstraintSolver* solver);
    virtual ~hkImportWheel();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkConstraint* getConstraint() const;

    static int s_count; // 0x111cf50c

    hkImportRigidBody* m_chassis;
    hkImportRigidBody* m_wheel;
    hkWheelConstraint* m_constraint;
};

typedef hkConstraintImporterOf<hkImportWheel> hkWheelImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_WHEEL_H
