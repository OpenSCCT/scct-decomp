// import_marker.cpp -- reads a named place from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_markers.h"
#include "import_world.h"

// Constructor.
hkImportMarker::hkImportMarker(hkImportMarkerList* list)
{
    m_list = list;
    makeName();
    m_transform.setIdentity();
    m_marker = 0;
}

// Destructor.
hkImportMarker::~hkImportMarker()
{
    if (m_marker) {
        m_marker->removeReference();
    }
}

// Reads the place.
void hkImportMarker::read(hkImportStream& stream, hkImportLog& log)
{
    const hkImportTransform& transform = m_list->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    hkVector4 translation;
    stream.expect("TRANSLATION");
    stream >> translation;
    transform.transformVector(translation);
    hkQuaternion rotation;
    stream.expect("ROTATION");
    stream >> rotation;
    transform.transformRotation(rotation);
    m_transform = hkTransform(rotation, translation);
    stream.expect("END_MARKER");
    hkSerializedDisplayMarker::Cinfo cinfo;
    cinfo.m_transform = m_transform;
    m_marker = new hkSerializedDisplayMarker(cinfo);
    m_marker->setName(getName().getText());
}
