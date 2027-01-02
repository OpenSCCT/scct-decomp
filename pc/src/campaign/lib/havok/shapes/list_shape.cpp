// list_shape.cpp -- hkListShape, some shapes as one
//
// The names of the functions are invented.
#include "list_shape.h"

// Takes the filter numbers from a construction record, if it has as many as there are shapes.
void hkListShape::updateFromCinfo(const Cinfo& cinfo)
{
    hkShape::updateFromCinfo(cinfo);
    int numShapes = m_children.getSize();
    if (cinfo.m_numCollisionFilterInfos == numShapes) {
        for (int i = 0; i < numShapes; i++) {
            m_children[i].m_collisionFilterInfo = cinfo.m_collisionFilterInfos[i];
        }
    }
}

// The box around the boxes of the shapes.
void hkListShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    m_children[0].m_shape->getAabb(transform, tolerance, aabb);
    for (int i = 1; i < m_children.getSize(); i++) {
        hkAabb child;
        m_children[i].m_shape->getAabb(transform, tolerance, child);
        aabb.m_min.setMin(aabb.m_min, child.m_min);
        aabb.m_max.setMax(aabb.m_max, child.m_max);
    }
}

// The number after this one.
hkShapeKey hkListShape::getNextKey(hkShapeKey key) const
{
    int next = key + 1;
    if (next < m_children.getSize()) {
        return next;
    }
    return HK_INVALID_SHAPE_KEY;
}

// Gives one of the shapes another number for the collision filter.
void hkListShape::setCollisionFilterInfo(hkShapeKey key, unsigned int filterInfo)
{
    m_children[key].m_collisionFilterInfo = filterInfo;
}

// Holds the shapes. Without filter numbers all are zero.
void hkListShape::setShapes(const hkShape* const* shapes, int numShapes, const unsigned int* filterInfos)
{
    m_children.setSize(numShapes);
    for (int i = 0; i < numShapes; i++) {
        if (shapes[i] != 0) {
            m_children[i].m_shape = shapes[i];
            m_children[i].m_collisionFilterInfo = filterInfos != 0 ? filterInfos[i] : 0;
            const_cast<hkShape*>(shapes[i])->addReference();
        }
    }
}

// Makes one shape of some.
hkListShape::hkListShape(const hkShape* const* shapes, int numShapes)
{
    setShapes(shapes, numShapes, 0);
}

// Makes one shape from a construction record.
hkListShape::hkListShape(const Cinfo& cinfo) : hkShapeCollection(cinfo)
{
    const hkShape** shapes = cinfo.m_shapes;
    int numShapes = cinfo.m_numShapes;
    setShapes(shapes, numShapes, cinfo.m_numCollisionFilterInfos == numShapes ? cinfo.m_collisionFilterInfos : 0);
}

// Lets the shapes go.
hkListShape::~hkListShape()
{
    for (int i = 0; i < m_children.getSize(); i++) {
        const_cast<hkShape*>(m_children[i].m_shape)->removeReference();
    }
}
