// import_action_list.cpp -- the importers of the actions in a Havok 1 .hke file
//
// The names in this file are invented.
#include "import_angular_dashpot.h"
#include "import_dashpot.h"
#include "import_motor.h"
#include "import_spring.h"

// Says what is missing and makes nothing.
hkImportAction* hkUnsupportedActionImporter::create(
    const hkImportToken& type, hkImportSubspace* subspace, hkImportLog& log)
{
    if (type == "SuspensionDashpot") {
        log.addMessage("ACTION: Suspension Dashpot not supported in Havok 2 and ignored on import.");
        return 0;
    }
    if (type == "SpinDashpot") {
        log.addMessage("ACTION: Spin Dashpot not supported in Havok 2 and ignored on import.");
        return 0;
    }
    if (type == "Drag") {
        log.addMessage("ACTION: Drag action not supported in Havok 2 and ignored on import.");
        return 0;
    }
    if (type == "Deactivator") {
        log.addMessage("ACTION: Old deactivator not supported in Havok 2 and ignored on import.");
        return 0;
    }
    if (type == "KeyFrame") {
        log.addMessage("ACTION: Keyframes for unyielding bodies not imported.");
    }
    return 0;
}

// Asks the importers one after the other.
hkImportAction* hkActionImporterList::create(const hkImportToken& type, hkImportSubspace* subspace,
    hkImportLog& log)
{
    for (hkActionImporter** it = m_importers.begin(); it < m_importers.end(); it++) {
        hkImportAction* action = (*it)->create(type, subspace, log);
        if (action) {
            return action;
        }
    }
    return 0;
}

// Constructor.
hkActionImporterList::hkActionImporterList()
{
    m_importers.pushBack(hkSpringImporter::getInstance());
    m_importers.pushBack(hkDashpotImporter::getInstance());
    m_importers.pushBack(hkAngularDashpotImporter::getInstance());
    m_importers.pushBack(hkMotorImporter::getInstance());
    m_importers.pushBack(hkConstraintSolverImporter::getInstance());
    m_importers.pushBack(hkUnsupportedActionImporter::getInstance());
}
