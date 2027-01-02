// import_geometric_primitive.cpp -- reads a primitive that uses a geometry from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_collections.h"
#include "import_geometry.h"
#include "import_primitives.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportGeometricPrimitive::hkImportGeometricPrimitive(hkImportRigidBody* body) : hkImportPrimitive(body)
{
    makeName();
    s_count++;
}

// What the file calls the object.
const char* hkImportGeometricPrimitive::getTypeName() const
{
    return "GeometricPrimitive";
}

// How many there were so far.
int hkImportGeometricPrimitive::getCount() const
{
    return s_count;
}

// Makes the reader when the type is its own.
hkImportPrimitive* hkGeometricPrimitiveImporter::create(
    const hkImportToken& type, hkImportRigidBody* body, hkImportLog& log)
{
    if (type == "GeometricPrimitive") {
        return new hkImportGeometricPrimitive(body);
    }
    return 0;
}

// Reads the primitive: it takes the shape that suits it from the geometry.
void hkImportGeometricPrimitive::read(hkImportStream& stream, hkImportLog& log)
{
    stream >> m_text;
    setName(m_text);
    log.enterSection("GEOMETRIC PRIMITIVE", m_name);
    readStart(stream, log);
    stream.expect("GEOMETRY");
    stream >> m_text;
    hkImportGeometry* geometry = m_body->getCollection()->getSubspace()->getWorld()->findGeometry(m_text);
    if (!geometry) {
        hkImportError("Unknown geometry used in Geometric Primitive");
    }
    hkBool isConvex = false;
    if (stream.getVersion() >= 140) {
        stream.expect("CONVEX");
        stream >> isConvex;
    }
    if (!isConvex && m_mass > 0.0f) {
        char message[200];
        hkString::sprintf(message,
            "Concave objects with mass are unsupported; this primitive will be simulated as a convex mesh.");
        log.addMessage(message);
        isConvex = true;
    }
    int type;
    if (stream.getVersion() < 2000) {
        type = hkImportGeometry::MESH;
        if (isConvex) {
            type = geometry->m_box ? hkImportGeometry::BOX : hkImportGeometry::HULL;
        }
    } else {
        type = geometry->m_type;
    }
    switch (type) {
    case hkImportGeometry::MESH:
        m_shape = geometry->m_tree;
        m_shape->addReference();
        break;
    case hkImportGeometry::HULL:
        m_shape = geometry->m_hull;
        m_shape->addReference();
        break;
    case hkImportGeometry::BOX:
        m_shape = geometry->m_box;
        m_shape->addReference();
        m_transform.setMulEq(geometry->m_transform);
        break;
    case hkImportGeometry::CAPSULE:
        m_shape = geometry->m_capsule;
        m_shape->addReference();
        m_transform.setMulEq(geometry->m_transform);
        break;
    default:
        char message[200];
        hkString::sprintf(message, "Unknown geometry type");
        log.addMessage(message);
        break;
    }
    readEnd(stream, log);
    stream.expect("END_PRIMITIVE");
    log.leaveSection();
}
