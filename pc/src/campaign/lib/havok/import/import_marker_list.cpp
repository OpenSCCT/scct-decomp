// import_marker_list.cpp -- reads a list of named places from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_markers.h"

// The marker of this name, or null.
hkImportMarker* hkImportMarkerList::findMarker(const char* name) const
{
    for (hkImportMarker* const* marker = m_markers.begin(); marker < m_markers.end(); marker++) {
        if (hkString::compare((*marker)->getNameText(), name) == 0) {
            return *marker;
        }
    }
    return 0;
}

// Constructor.
hkImportMarkerList::hkImportMarkerList(hkImportWorld* world)
{
    makeName();
    m_world = world;
    s_count++;
    m_markerList = 0;
}

// What the file calls the object.
const char* hkImportMarkerList::getTypeName() const
{
    return "MarkerList";
}

// How many there were so far.
int hkImportMarkerList::getCount() const
{
    return s_count;
}

// Destructor.
hkImportMarkerList::~hkImportMarkerList()
{
    for (hkImportMarker** marker = m_markers.begin(); marker < m_markers.end(); marker++) {
        delete *marker;
    }
    if (m_markerList) {
        m_markerList->removeReference();
    }
}

// Reads the list.
void hkImportMarkerList::read(hkImportStream& stream, hkImportLog& log)
{
    stream >> m_text;
    setName(m_text);
    hkSerializedDisplayMarkerList::Cinfo cinfo;
    stream >> m_token;
    while (m_token == "BEGIN_MARKER") {
        hkImportMarker* marker = new hkImportMarker(this);
        marker->read(stream, log);
        m_markers.pushBack(marker);
        cinfo.m_markers.pushBack(marker->getMarker());
        stream >> m_token;
    }
    m_markerList = new hkSerializedDisplayMarkerList(cinfo);
    m_markerList->setName(getName().getText());
    if (m_token != "END_MARKER_LIST") {
        hkImportError("Unexpected token. END_MARKER_LIST was expected");
    }
}
