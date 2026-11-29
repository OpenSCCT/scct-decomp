// versus_owned_map_destroy.cpp -- destroy a map that owns the objects it maps to
#include "versus_build.h"
#include "versus_owned_map.h"

// TOwnedMap::~TOwnedMap
// Deletes every mapped object through EraseRange, then the tree releases its nodes and head.
TOwnedMap::~TOwnedMap()
{
    Clear();
}
