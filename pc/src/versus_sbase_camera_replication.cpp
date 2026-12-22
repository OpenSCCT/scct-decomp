// versus_sbase_camera_replication.cpp -- replication list of the objects a player can turn
#include "versus_sbase_camera_replication.h"

// ASOrientableObject::GetOptimizedRepList
INT *ASOrientableObject::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                             UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority && !bNetOwner) {
        DOREP(ASOrientableObject, iReplicatedPitch);
        DOREP(ASOrientableObject, iReplicatedYaw);
    }
    if (Role == ROLE_Authority && bNetInitial) {
        DOREP(ASOrientableObject, PitchConstraint);
        DOREP(ASOrientableObject, YawConstraint);
        DOREP(ASOrientableObject, RollConstraint);
    }
    if (IsKindOf(this, ASCamNetwork::StaticClass()) && Role == ROLE_Authority && Channel
        && Channel->Connection && Channel->Connection->Actor
        && Channel->Connection->Actor->Pawn != ((ASCamNetwork *)this)->aUsedByPawn) {
        DOREP(ASOrientableObject, fVisionFOV);
    }
    return ASBasicGamePlayObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
}
