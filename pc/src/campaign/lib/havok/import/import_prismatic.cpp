// import_prismatic.cpp -- reads a slider from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "import_prismatic.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportPrismatic::hkImportPrismatic(hkImportConstraintSolver* solver) : hkImportConstraint(solver)
{
    makeName();
    m_constraint = 0;
    m_referenceBody = 0;
    m_attachedBody = 0;
}

// What the file calls the object.
const char* hkImportPrismatic::getTypeName() const
{
    return "Prismatic";
}

// How many there were so far. Nothing counts them.
int hkImportPrismatic::getCount() const
{
    return s_count;
}

// The constraint that was made from the file.
hkConstraint* hkImportPrismatic::getConstraint() const
{
    return m_constraint;
}

// Destructor.
hkImportPrismatic::~hkImportPrismatic()
{
    if (m_constraint) {
        m_constraint->removeReference();
        m_constraint = 0;
    }
}

// Makes the reader when the type is its own.
hkImportConstraint* hkPrismaticImporter::create(
    const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log)
{
    if (type == "Prismatic") {
        return new hkImportPrismatic(solver);
    }
    return 0;
}
