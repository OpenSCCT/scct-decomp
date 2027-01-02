// rope_actor_methods.cpp -- AERopeActor: making its rope and asking about it
#include "rope_actor_views.h"
#include "../level/level.h"

// AERopeActor::GetPoints: the places where the links of its rope meet, or 0 without a rope. The
// name is invented.
FVector *AERopeActor::GetPoints()
{
    if (Rope)
        return Rope->GetPoints();
    return 0;
}

// AERopeActor::Spawned: makes its rope. The name is that of the slot of AActor.
void AERopeActor::Spawned() { Rope = new(XLevel) UERope(nbSeg); }
