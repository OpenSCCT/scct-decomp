// system_placement.cpp -- the class callback that makes a USystem in place
//
// Its registration names it as the constructor of Core.System. The name of the function is
// invented.
#include "system_object.h"
#include "subsystem_construct.h"

inline void *operator new(unsigned int, void *Storage) { return Storage; }

// 0x3e430: PlaceSystem
void PlaceSystem(void *Storage)
{
    new(Storage) USystem;
}
