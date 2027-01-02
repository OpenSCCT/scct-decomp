// import_constraint_list.cpp -- the importers of the constraints in a Havok 1 .hke file
//
// The names in this file are invented.
#include "import_ball_and_socket.h"
#include "import_hinge.h"
#include "import_limited_ball_and_socket.h"
#include "import_prismatic.h"
#include "import_ragdoll.h"
#include "import_stiff_spring.h"
#include "import_wheel.h"

// Asks the importers one after the other.
hkImportConstraint* hkConstraintImporterList::create(
    const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log)
{
    for (hkConstraintImporter** it = m_importers.begin(); it < m_importers.end(); it++) {
        hkImportConstraint* constraint = (*it)->create(type, solver, log);
        if (constraint) {
            return constraint;
        }
    }
    return 0;
}

// Constructor.
hkConstraintImporterList::hkConstraintImporterList()
{
    m_importers.pushBack(hkBallAndSocketImporter::getInstance());
    m_importers.pushBack(hkRagdollImporter::getInstance());
    m_importers.pushBack(hkHingeImporter::getInstance());
    m_importers.pushBack(hkWheelImporter::getInstance());
    m_importers.pushBack(hkLimitedBallAndSocketImporter::getInstance());
    m_importers.pushBack(hkStiffSpringImporter::getInstance());
    m_importers.pushBack(hkPrismaticImporter::getInstance());
}
