// versus_esb_rope_build.cpp -- building the soft body rope of an ESBRopeActor
#include "versus_esb_actor_types.h"

// AESBRopeActor::VirtualSlot16, after a property was edited: builds the rope again if its size
// changed
void AESBRopeActor::VirtualSlot16()
{
    if (!SoftBody || nbSeg != prevNbSeg || Length != prevLength) {
        Build(L"BUILD");
        prevNbSeg = nbSeg;
        prevLength = Length;
    }
}
