// display_markers.cpp -- named places that a file carries for the program
//
// The names of the functions are invented.
#include "cinfo_functions.h"
#include "display_markers.h"

// Constructor.
hkSerializedDisplayMarkerList::Cinfo::Cinfo()
{
}

// Constructor.
hkSerializedDisplayMarker::Cinfo::Cinfo()
{
    m_transform.setIdentity();
}

// Fills a construction record.
void hkSerializedDisplayMarkerList::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_markers = m_markers;
}

// Takes the values of a construction record.
void hkSerializedDisplayMarkerList::updateFromCinfo(const Cinfo& cinfo)
{
    for (int i = 0; i < cinfo.m_markers.getSize(); i++) {
        cinfo.m_markers[i]->addReference();
    }
    for (int j = 0; j < m_markers.getSize(); j++) {
        m_markers[j]->removeReference();
    }
    m_markers = cinfo.m_markers;
}

// Destructor.
hkSerializedDisplayMarkerList::~hkSerializedDisplayMarkerList()
{
    for (int i = 0; i < m_markers.getSize(); i++) {
        m_markers[i]->removeReference();
    }
}

template struct hkCinfoFunctionsOf<hkSerializedDisplayMarkerList>;
template struct hkCinfoFunctionsOf<hkSerializedDisplayMarker>;
