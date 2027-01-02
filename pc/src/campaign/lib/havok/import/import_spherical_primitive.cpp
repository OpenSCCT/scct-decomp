// import_spherical_primitive.cpp -- reads a sphere from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_primitives.h"

// Constructor.
hkImportSphericalPrimitive::hkImportSphericalPrimitive(hkImportRigidBody* body) : hkImportPrimitive(body)
{
    makeName();
    s_count++;
}

// What the file calls the object.
const char* hkImportSphericalPrimitive::getTypeName() const
{
    return "SphericalPrimitive";
}

// How many there were so far.
int hkImportSphericalPrimitive::getCount() const
{
    return s_count;
}

// Makes the reader when the type is its own.
hkImportPrimitive* hkSphericalPrimitiveImporter::create(
    const hkImportToken& type, hkImportRigidBody* body, hkImportLog& log)
{
    if (type == "SphericalPrimitive") {
        return new hkImportSphericalPrimitive(body);
    }
    return 0;
}

// Reads the sphere.
void hkImportSphericalPrimitive::read(hkImportStream& stream, hkImportLog& log)
{
    stream >> m_text;
    setName(m_text);
    log.enterSection("SPHERE PRIMITIVE", m_text);
    readStart(stream, log);
    hkReal radius;
    stream.expect("RADIUS");
    stream >> radius;
    m_shape = new hkSphereShape(radius);
    m_shape->setName(getName().getText());
    readEnd(stream, log);
    stream.expect("END_PRIMITIVE");
    log.leaveSection();
}
