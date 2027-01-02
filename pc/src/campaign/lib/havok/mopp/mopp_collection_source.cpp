// mopp_collection_source.cpp -- hkMoppCollectionSource, the shapes of a collection as the primitives of a tree
//
// The names are invented.
#include <float.h>
#include "../shapes/solid_shapes.h"
#include "mopp_builder.h"

// The property of a shape is the only one there is.
int hkMoppCollectionSource::getProperties(const hkMoppPrimitive* primitive, unsigned int* properties)
{
    properties[0] = primitive->m_property;
    return 1;
}

// Makes a primitive of each shape.
void hkMoppCollectionSource::getPrimitives(hkMoppPrimitive* primitives)
{
    int numPrimitives = m_numPrimitives;
    hkShapeKey key = m_collection->getFirstKey();
    for (int i = 0; i < numPrimitives; i++) {
        primitives->m_id = key;
        primitives->m_property = 0;
        primitives++;
        key = m_collection->getNextKey(key);
    }
}

// A shape is not clipped.
void hkMoppCollectionSource::clip(const hkMoppPrimitive* from, const hkVector4* normal, hkReal distance, int depth,
                                  hkMoppPrimitive* to)
{
    *to = *from;
}

// Counts the shapes of the collection.
hkMoppCollectionSource::hkMoppCollectionSource(const hkShapeCollection* collection) : m_collection(collection)
{
    m_numPrimitives = m_collection->getNumChildShapes();
}

// Lets go of the collection.
hkMoppCollectionSource::~hkMoppCollectionSource()
{
    m_collection = 0;
}

// Asks the shape for its reach both ways. A shape that is not there lies at the origin.
void hkMoppCollectionSource::getExtent(const hkMoppPrimitive* primitive, const hkMoppDirection* direction, hkReal* min,
                                       hkReal* max)
{
    hkShapeBuffer buffer;
    hkShapeKey key = primitive->m_id;
    const hkShape* shape = m_collection->getChildShape(key, buffer);
    if (shape) {
        *max = shape->getMaximumProjection(direction->m_normal);
        hkVector4 opposite;
        opposite.setNeg(direction->m_normal);
        *min = -shape->getMaximumProjection(opposite);
    } else {
        *min = 0.0f;
        *max = 0.0f;
    }
}

// Notes the extent of each primitive along a direction. Returns that of all of them.
void hkMoppCollectionSource::project(const hkMoppDirection* direction, hkMoppPrimitive* primitives, int numPrimitives,
                                     hkReal* min, hkReal* max)
{
    *min = FLT_MAX;
    *max = -FLT_MAX;
    for (int i = 0; i < numPrimitives; i++) {
        hkReal low;
        hkReal high;
        getExtent(&primitives[i], direction, &low, &high);
        primitives[i].m_min = low;
        primitives[i].m_max = high;
        if (low < *min) {
            *min = low;
        }
        if (high > *max) {
            *max = high;
        }
    }
}

// Returns the extent of all primitives along a direction.
void hkMoppCollectionSource::findExtent(const hkMoppDirection* direction, const hkMoppPrimitive* primitives,
                                        int numPrimitives, hkReal* min, hkReal* max)
{
    *min = FLT_MAX;
    *max = -FLT_MAX;
    for (int i = 0; i < numPrimitives; i++) {
        hkReal low;
        hkReal high;
        getExtent(&primitives[i], direction, &low, &high);
        if (low < *min) {
            *min = low;
        }
        if (high > *max) {
            *max = high;
        }
    }
}

// Returns how many shapes there are.
int hkMoppCollectionSource::getNumPrimitives()
{
    return m_numPrimitives;
}
