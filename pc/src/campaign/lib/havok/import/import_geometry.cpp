// import_geometry.cpp -- a geometry in a Havok 1 .hke file: the shapes and their name
//
// The names of the functions are invented.
#include "import_geometry.h"

// Destructor.
hkImportGeometry::~hkImportGeometry()
{
    if (m_mesh) {
        m_mesh->removeReference();
    }
    if (m_tree) {
        m_tree->removeReference();
    }
    if (m_hull) {
        m_hull->removeReference();
    }
    if (m_box) {
        m_box->removeReference();
    }
    if (m_capsule) {
        m_capsule->removeReference();
    }
}

// The name of the shapes.
hkString hkImportGeometry::getName() const
{
    hkString name = hkImportObject::getName();
    name += "_SHAPE";
    return name;
}

// Constructor.
hkImportGeometry::hkImportGeometry(hkImportWorld* world)
{
    makeName();
    m_world = world;
    m_mesh = 0;
    m_tree = 0;
    m_hull = 0;
    m_box = 0;
    m_capsule = 0;
    m_type = MESH;
    s_count++;
}
