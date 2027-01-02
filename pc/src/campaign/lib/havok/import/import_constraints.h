// import_constraints.h -- what the constraints of a Havok 1 .hke file have in common, and who reads
// which
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_CONSTRAINTS_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_CONSTRAINTS_H

#include "../constraints/breakable_constraint.h"
#include "import_actions.h"

class hkImportRigidBody;

// A constraint of a solver.
class hkImportConstraint : public hkImportObject {
public:
    hkImportConstraint(hkImportConstraintSolver* solver);
    virtual ~hkImportConstraint();
    virtual void read(hkImportStream& stream, hkImportLog& log) = 0;
    virtual hkConstraint* getConstraint() const = 0;
    virtual hkBool isBreakable() const;

    hkBreakableConstraint* getBreakableConstraint() const { return m_breakableConstraint; }
    void setBreakableConstraint(hkBreakableConstraint* constraint);

    hkImportConstraintSolver* m_solver;
    hkBool m_isBreakable;
    hkBreakableConstraint* m_breakableConstraint;
};

// Makes the reader when it knows the type.
class hkConstraintImporter : public hkBaseObject {
public:
    virtual hkImportConstraint* create(
        const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log) = 0;
};

// The constraint that a type of the file needs. Each class has one importer.
template<class T> class hkConstraintImporterOf : public hkConstraintImporter,
                                                 public hkLazySingleton<hkConstraintImporterOf<T> > {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    virtual hkImportConstraint* create(
        const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log);
};

// All of them.
class hkConstraintImporterList : public hkLazySingleton<hkConstraintImporterList> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    hkConstraintImporterList();

    hkImportConstraint* create(const hkImportToken& type, hkImportConstraintSolver* solver,
        hkImportLog& log);

    hkArray<hkConstraintImporter*> m_importers;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_CONSTRAINTS_H
