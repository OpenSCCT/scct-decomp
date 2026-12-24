// geometry_importer.cpp -- makes the readers for the geometries of a Havok 1 .hke file
//
// The names of the functions are invented.
#include "geometry_importer.h"

// Makes the reader for a type, or returns null when nobody knows the type.
hkImportGeometry* hkGeometryImporterList::create(const hkImportToken& type, hkImportWorld* world)
{
    for (hkGeometryImporter** importer = m_importers.begin(); importer < m_importers.end(); importer++) {
        hkImportGeometry* geometry = (*importer)->create(type, world);
        if (geometry) {
            return geometry;
        }
    }
    return 0;
}

// Constructor.
hkGeometryImporterList::hkGeometryImporterList()
{
    m_importers.pushBack(hkMeshImporter::getInstance());
}
