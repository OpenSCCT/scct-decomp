// display_markers.h -- named places that a file carries for the program
//
// The class names and the member "transform" are those of the library's class table. Others are invented.
#ifndef CAMPAIGN_LIB_HAVOK_DISPLAY_MARKERS_H
#define CAMPAIGN_LIB_HAVOK_DISPLAY_MARKERS_H

#include "hk_array.h"
#include "hk_math.h"
#include "hk_serializable.h"

// A place.
class hkSerializedDisplayMarker : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    struct Cinfo {
        HK_ALLOCATION()

        Cinfo(); // 0x579360

        hkTransform m_transform;
    };

    hkSerializedDisplayMarker(const Cinfo& cinfo) { m_transform = cinfo.m_transform; }
    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const { cinfo.m_transform = m_transform; }
    void updateFromCinfo(const Cinfo& cinfo) { m_transform = cinfo.m_transform; }

    hkTransform m_transform;
};

// Several places.
class hkSerializedDisplayMarkerList : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_DISPLAY)

    struct Cinfo {
        HK_ALLOCATION()

        Cinfo(); // 0x579150

        hkArray<hkSerializedDisplayMarker*> m_markers;
    };

    hkSerializedDisplayMarkerList(const Cinfo& cinfo) { updateFromCinfo(cinfo); }
    virtual ~hkSerializedDisplayMarkerList();
    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo); // 0x579040

    hkArray<hkSerializedDisplayMarker*> m_markers;
};

#endif // CAMPAIGN_LIB_HAVOK_DISPLAY_MARKERS_H
