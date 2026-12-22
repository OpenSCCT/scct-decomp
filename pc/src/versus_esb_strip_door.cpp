// versus_esb_strip_door.cpp -- the soft body of ESBStripDoorActor
#include "versus_esb_bodies.h"

// UESBPatch::UESBPatch, for the link of the constructor below. The unit for 0x1fedf0 is in
// versus_esb_class_constructors.cpp.
UESBPatch::UESBPatch(AActor *InOwner) : UESoftBody(InOwner)
{
    NumIterations = 3;
    NumNormalizeIterations = 2;
    for (INT i = 0; i < 4; i++)
        HitParticles[i] = INDEX_NONE;
}

// UESBStripDoor::UESBStripDoor
UESBStripDoor::UESBStripDoor(AActor *InOwner) : UESBPatch(InOwner) {}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, BYTE *Memory) { return Memory; }
void Escape(void *);
void Driver_BuildDoors(BYTE *Memory, AActor *Owner)
{
    Escape(::new (Memory) UESBStripDoor(Owner));
    Escape(::new (Memory + 0x1000) UESBStripDoor(Owner + 1));
    Escape(::new (Memory + 0x2000) UESBPatch(Owner));
    Escape(::new (Memory + 0x3000) UESBPatch(Owner + 1));
    Escape(::new (Memory + 0x4000) UESBPatch(Owner + 2));
}
