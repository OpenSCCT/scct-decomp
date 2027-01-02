// import_primitive_list.cpp -- the importers of the primitives in a Havok 1 .hke file
//
// The names in this file are invented.
#include "import_primitives.h"

// Planes are left out with a message.
hkImportPrimitive* hkPlanarPrimitiveImporter::create(
    const hkImportToken& type, hkImportRigidBody* body, hkImportLog& log)
{
    if (type == "PlanarPrimitive") {
        log.addMessage("Planar primitives not supported in Havok 2, primitive not imported.");
    }
    return 0;
}

// Asks the importers one after the other.
hkImportPrimitive* hkPrimitiveImporterList::create(
    const hkImportToken& type, hkImportRigidBody* body, hkImportLog& log)
{
    for (hkPrimitiveImporter** it = m_importers.begin(); it < m_importers.end(); it++) {
        hkImportPrimitive* primitive = (*it)->create(type, body, log);
        if (primitive) {
            return primitive;
        }
    }
    return 0;
}

// Constructor.
hkPrimitiveImporterList::hkPrimitiveImporterList()
{
    m_importers.pushBack(hkGeometricPrimitiveImporter::getInstance());
    m_importers.pushBack(hkSphericalPrimitiveImporter::getInstance());
    m_importers.pushBack(hkPlanarPrimitiveImporter::getInstance());
}
