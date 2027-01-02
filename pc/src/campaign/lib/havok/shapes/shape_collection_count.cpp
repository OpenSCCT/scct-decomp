// shape_collection_count.cpp -- hkShapeCollection::getNumChildShapes
#include "../shapes.h"

// Counts the shapes by going through their numbers.
int hkShapeCollection::getNumChildShapes() const
{
    int numShapes = 0;
    for (int key = getFirstKey(); key != -1; key = getNextKey(key)) {
        numShapes++;
    }
    return numShapes;
}
