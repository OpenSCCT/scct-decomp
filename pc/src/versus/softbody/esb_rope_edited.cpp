// softbody/esb_rope_build.cpp -- building the soft body rope of an ESBRopeActor
#include "esb_actor_types.h"

// AESBRopeActor::VirtualSlot16, after a property was edited: builds the rope again if its size
// changed
void AESBRopeActor::PostEditChange()
{
    if (!SoftBody || nbSeg != prevNbSeg || Length != prevLength) {
        Build(L"BUILD");
        prevNbSeg = nbSeg;
        prevLength = Length;
    }
}
