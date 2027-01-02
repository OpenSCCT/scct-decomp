// mopp_tree_shape.cpp -- hkMoppBvTreeShape, a tree of boxes over the shapes of a collection
//
// The names of the functions are invented, except castRay and getCinfo.
#include "mopp_machines.h"
#include "mopp_tree_shape.h"

// Fills in a construction record.
void hkMoppBvTreeShape::getCinfo(Cinfo& cinfo) const
{
    hkBvTreeShape::getCinfo(cinfo);
    cinfo.m_code = m_code;
}

// Finds the shapes near a sphere.
void hkMoppBvTreeShape::getKeysNearSphere(const hkVector4& sphere, hkArray<hkShapeKey>& keys) const
{
    hkMoppSphereMachine machine;
    machine.query(m_code, sphere, keys);
}

// Finds the shapes near a box that is turned.
void hkMoppBvTreeShape::getKeysInObb(const hkTransform& transform, const hkVector4& halfExtents, hkReal tolerance,
                                     hkArray<hkShapeKey>& keys) const
{
    hkMoppBoxMachine machine;
    machine.query(m_code, transform, halfExtents, tolerance, keys);
}

// Finds the shapes near a box along the axes.
void hkMoppBvTreeShape::getKeysInBox(const hkAabb& box, hkArray<hkShapeKey>& keys) const
{
    hkMoppBoxMachine machine;
    machine.query(m_code, box, keys);
}

// Where a ray meets the shapes.
hkBool hkMoppBvTreeShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    hkMoppRayMachine machine;
    return machine.castRay(m_collection, m_code, input, output);
}

// Tells the collector where a ray meets the shapes.
void hkMoppBvTreeShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                             hkRayHitCollector& collector) const
{
    hkMoppRayMachine machine;
    machine.castRay(m_collection, m_code, input, body, collector);
}

// Holds the collection and the tree.
hkMoppBvTreeShape::hkMoppBvTreeShape(const hkShapeCollection* collection, hkMoppCode* code)
    : hkBvTreeShape(collection), m_code(code)
{
    m_code->addReference();
}

// Takes the collection and the tree from a construction record.
hkMoppBvTreeShape::hkMoppBvTreeShape(const Cinfo& cinfo) : hkBvTreeShape(cinfo), m_code(cinfo.m_code)
{
    m_code->addReference();
}

// Lets the collection and the tree go.
hkMoppBvTreeShape::~hkMoppBvTreeShape()
{
    m_code->removeReference();
}
