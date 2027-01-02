// import_stiff_spring.h -- a rod between two points in a Havok 1 .hke file
//
// The names in this file are invented; the file calls the object "StiffSpring".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_STIFF_SPRING_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_STIFF_SPRING_H

#include "../constraints/stiff_spring_constraint.h"
#include "import_constraints.h"

class hkImportStiffSpring : public hkImportConstraint {
public:
    hkImportStiffSpring(hkImportConstraintSolver* solver);
    virtual ~hkImportStiffSpring();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkConstraint* getConstraint() const;

    static int s_count; // 0x111cf514

    hkImportRigidBody* m_bodyA;
    hkImportRigidBody* m_bodyB;
    hkStiffSpringConstraint* m_constraint;
};

typedef hkConstraintImporterOf<hkImportStiffSpring> hkStiffSpringImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_STIFF_SPRING_H
