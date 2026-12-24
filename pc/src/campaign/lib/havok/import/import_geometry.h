// import_geometry.h -- the geometries in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "Geometry".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_GEOMETRY_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_GEOMETRY_H

#include "../hk_array.h"
#include "import_object.h"

class hkImportWorld;

class hkImportGeometry : public hkImportObject {
public:
    virtual void read(hkImportStream& stream, hkImportLog& log) = 0;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_GEOMETRY_H
