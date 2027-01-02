// import_inline_geometry.cpp -- reads the triangles of a geometry from a Havok 1 .hke file and
// makes shapes of them
//
// The names of the functions are invented.
#include "../hk_error.h"
#include "../hull/convex_hull.h"
#include "../mopp_code_builder.h"
#include "geometry_importer.h"
#include "import_geometry.h"
#include "import_world.h"
#include "mopp_code_table.h"

// What the file calls the object.
const char* hkImportGeometry::getTypeName() const
{
    return "Geometry";
}

// How many there were so far.
int hkImportGeometry::getCount() const
{
    return s_count;
}

// Makes the reader when the type is its own.
hkImportGeometry* hkMeshImporter::create(const hkImportToken& type, hkImportWorld* world)
{
    if (type == "Inline") {
        return new hkImportInlineGeometry(world);
    }
    return 0;
}

// Says whether the points are the corners of a box, with a tolerance of one centimetre.
static inline bool isBox(
    const hkHullGeometry& geometry, hkVector4& halfExtents, hkTransform& transform)
{
    hkBool found = hkFindBox(geometry, halfExtents, transform, 0.01f);
    return found;
}

// Reads the triangles and makes a mesh, a hull and, where one fits, a box and a capsule.
void hkImportInlineGeometry::read(hkImportStream& stream, hkImportLog& log)
{
    stream >> m_text;
    setName(m_text);
    hkImportWorld* world = m_world;
    const hkImportTransform& transform = world->getTransform();
    int i;
    int numPoints;
    stream >> numPoints;
    hkHullGeometry geometry;
    geometry.m_points.setSize(numPoints);
    for (i = 0; i < numPoints; i++) {
        hkVector4 point;
        stream >> point;
        transform.transformVector(point);
        geometry.m_points[i] = point;
    }
    int numTriangles;
    stream >> numTriangles;
    geometry.m_triangles.setSize(numTriangles);
    for (i = 0; i < numTriangles; i++) {
        stream >> geometry.m_triangles[i].m_a;
        stream >> geometry.m_triangles[i].m_b;
        stream >> geometry.m_triangles[i].m_c;
    }

    if (stream.getVersion() >= 2000) {
        hkImportToken type;
        stream.expect("TYPE");
        stream >> type;
        if (type == "MESH") {
            m_type = MESH;
        } else if (type == "HULL") {
            m_type = HULL;
        } else if (type == "BOX") {
            m_type = BOX;
        } else if (type == "CAPSULE") {
            m_type = CAPSULE;
        } else {
            log.addMessage("Unkown Geometry Type importing geometry");
            m_type = HULL;
        }
    }

    hkSimpleMeshShape* mesh = new hkSimpleMeshShape(geometry);
    m_mesh = mesh;
    hkMoppCode* code = hkMoppCodeTable::getInstance()->find(m_name);
    if (!code) {
        hkBool wasEnabled = hkErrorFilter::getInstance()->isEnabled(0x6e8d163b);
        hkErrorFilter::getInstance()->setEnabled(0x6e8d163b, false);
        code = hkBuildMoppCode(m_mesh, hkMoppSettings());
        hkErrorFilter::getInstance()->setEnabled(0x6e8d163b, wasEnabled);
    } else {
        code->addReference();
        hkMoppCodeTable::getInstance()->remove(m_name);
    }
    m_tree = new hkMoppBvTreeShape(m_mesh, code);
    code->removeReference();
    m_tree->setName(getName().getText());

    {
        hkArray<hkVector4> planes;
        hkHullGeometry hull;
        hkStridedPoints points;
        points.m_numPoints = geometry.m_points.getSize();
        points.m_points = &geometry.m_points[0].x;
        points.m_stride = sizeof(hkVector4);
        hkBool wasEnabled = hkErrorFilter::getInstance()->isEnabled(0x34df5494);
        hkErrorFilter::getInstance()->setEnabled(0x34df5494, false);
        hkBuildHull(points, hull, planes);
        hkErrorFilter::getInstance()->setEnabled(0x34df5494, wasEnabled);
        points.m_points = &hull.m_points[0].x;
        points.m_numPoints = hull.m_points.getSize();
        points.m_stride = sizeof(hkVector4);
        m_hull = new hkConvexVerticesShape(points, planes);
        if (stream.getVersion() < 2000) {
            m_hull->m_radius = 0.01f;
        }
        m_hull->setName(getName().getText());
    }

    {
        hkVector4 halfExtents;
        if (isBox(geometry, halfExtents, m_transform)) {
            m_box = new hkBoxShape(halfExtents, hkConvexShape::s_defaultRadius);
            m_box->setName(getName().getText());
        }
    }
    {
        hkVector4 halfExtents;
        if (isBox(geometry, halfExtents, m_transform)) {
            int axis = -1;
            hkReal length = -1.0f;
            hkReal radius = -1.0f;
            for (int k = 0; k < 3; k++) {
                if (halfExtents(k) > length) {
                    radius = length;
                    length = halfExtents(k);
                    axis = k;
                } else if (halfExtents(k) > radius) {
                    radius = halfExtents(k);
                }
            }
            hkReal height = length - radius;
            hkVector4 a;
            a.set(0.0f, 0.0f, 0.0f);
            a(axis) = height;
            halfExtents.set(0.0f, 0.0f, 0.0f);
            halfExtents(axis) = -height;
            m_capsule = new hkCapsuleShape(a, halfExtents, radius);
            m_capsule->setName(getName().getText());
        }
    }
    stream.expect("END_GEOMETRY");
}
