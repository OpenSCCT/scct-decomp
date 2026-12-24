// import_markers.h -- the lists of named places in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the objects "MarkerList" and "Marker".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_MARKERS_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_MARKERS_H

#include "../display_markers.h"
#include "import_object.h"

class hkImportMarkerList;
class hkImportWorld;

class hkImportMarker : public hkImportObject {
public:
    hkImportMarker(hkImportMarkerList* list);
    virtual ~hkImportMarker();
    virtual const char* getTypeName() const;
    virtual int getCount() const;

    hkSerializedDisplayMarker* getMarker() const { return m_marker; }
    void read(hkImportStream& stream, hkImportLog& log);

    static int s_count;

    hkImportMarkerList* m_list;
    hkTransform m_transform;
    hkSerializedDisplayMarker* m_marker;
};

class hkImportMarkerList : public hkImportObject {
public:
    hkImportMarkerList(hkImportWorld* world);
    virtual ~hkImportMarkerList();
    virtual const char* getTypeName() const;
    virtual int getCount() const;

    hkImportWorld* getWorld() const { return m_world; }
    hkImportMarker* findMarker(const char* name) const;
    void read(hkImportStream& stream, hkImportLog& log);

    static int s_count;

    hkImportWorld* m_world;
    hkArray<hkImportMarker*> m_markers;
    hkSerializedDisplayMarkerList* m_markerList;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_MARKERS_H
