// geometry_importer.h -- makes the readers for the geometries of a Havok 1 .hke file
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_GEOMETRY_IMPORTER_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_GEOMETRY_IMPORTER_H

#include "../singleton_registry.h"
#include "import_token.h"

class hkImportGeometry;
class hkImportWorld;

// Makes the reader when it knows the type.
class hkGeometryImporter : public hkBaseObject {
public:
    virtual hkImportGeometry* create(const hkImportToken& type, hkImportWorld* world) = 0;
};

// Knows the type "Mesh".
class hkMeshImporter : public hkGeometryImporter, public hkLazySingleton<hkMeshImporter> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    virtual hkImportGeometry* create(const hkImportToken& type, hkImportWorld* world);
};

// All of them.
class hkGeometryImporterList : public hkLazySingleton<hkGeometryImporterList> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    hkGeometryImporterList();

    hkImportGeometry* create(const hkImportToken& type, hkImportWorld* world);

    hkArray<hkGeometryImporter*> m_importers;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_GEOMETRY_IMPORTER_H
