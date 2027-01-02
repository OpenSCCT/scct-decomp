// import_actions.h -- the actions in a Havok 1 .hke file: springs, dashpots, motors and the solver
// of the constraints
//
// The names in this file are invented; the reader calls the solver "FastConstraintSolver".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_ACTIONS_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_ACTIONS_H

#include "../hk_world.h"
#include "../singleton_registry.h"
#include "import_object.h"

class hkImportConstraint;
class hkImportSubspace;

// An action in a subspace.
class hkImportAction : public hkImportObject {
public:
    hkImportAction(hkImportSubspace* subspace); // 0x589050
    virtual ~hkImportAction();                  // 0x589070
    virtual void read(hkImportStream& stream, hkImportLog& log) = 0;
    virtual hkAction* getAction() const = 0;

    hkImportSubspace* getSubspace() const { return m_subspace; }

    hkImportSubspace* m_subspace;
};

// The constraints of a subspace.
class hkImportConstraintSolver : public hkImportAction {
public:
    hkImportConstraintSolver(hkImportSubspace* subspace);
    virtual ~hkImportConstraintSolver();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkAction* getAction() const;

    int getNumConstraints() const { return m_constraints.getSize(); }
    hkImportConstraint* getConstraint(int index) const { return m_constraints[index]; }
    hkImportConstraint* findConstraint(const char* name) const;

    static int s_count; // 0x111cf4e0

    hkArray<hkImportConstraint*> m_constraints;
};

// Makes the reader when it knows the type.
class hkActionImporter : public hkBaseObject {
public:
    virtual hkImportAction* create(const hkImportToken& type, hkImportSubspace* subspace,
        hkImportLog& log) = 0;
};

// The action that a type of the file needs. Each class has one importer.
template<class T> class hkActionImporterOf : public hkLazySingleton<hkActionImporterOf<T> >,
    public hkActionImporter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    virtual hkImportAction* create(const hkImportToken& type, hkImportSubspace* subspace,
        hkImportLog& log);
};

typedef hkActionImporterOf<hkImportConstraintSolver> hkConstraintSolverImporter;

// Knows the actions that have no counterpart.
class hkUnsupportedActionImporter : public hkLazySingleton<hkUnsupportedActionImporter>,
    public hkActionImporter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    virtual hkImportAction* create(const hkImportToken& type, hkImportSubspace* subspace,
        hkImportLog& log);
};

// All of them.
class hkActionImporterList : public hkLazySingleton<hkActionImporterList> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    hkActionImporterList();

    hkImportAction* create(const hkImportToken& type, hkImportSubspace* subspace, hkImportLog& log);

    hkArray<hkActionImporter*> m_importers;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_ACTIONS_H
