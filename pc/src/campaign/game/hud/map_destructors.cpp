// map_destructors.cpp -- destructors of the map: a class's destructor comes out where the class is
// constructed
#include "map_system.h"

// Construct3DMapSystem: constructs an object of the class over a copy of its defaults. The name is
// invented.
void Construct3DMapSystem(void *Place)
{
    new(Place) AE3DMapSystem;
}
