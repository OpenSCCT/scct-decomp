// import_prismatic.h -- a slider in a Havok 1 .hke file
//
// The names in this file are invented; the file calls the object "Prismatic".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_PRISMATIC_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_PRISMATIC_H

#include "../constraints/prismatic_constraint.h"
#include "import_constraints.h"

class hkImportPrismatic : public hkImportConstraint {
public:
    hkImportPrismatic(hkImportConstraintSolver* solver);
    virtual ~hkImportPrismatic();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkConstraint* getConstraint() const;

    static int s_count; // 0x111cf518

    hkImportRigidBody* m_referenceBody;
    hkImportRigidBody* m_attachedBody;
    hkPrismaticConstraint* m_constraint;
};

typedef hkConstraintImporterOf<hkImportPrismatic> hkPrismaticImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_PRISMATIC_H
