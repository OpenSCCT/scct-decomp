// actor_zones.cpp -- the zones and physics volumes that actors move through
#include "../level/level.h"
#include "../level/model.h"
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "controllers.h"
#include "pawns.h"
#include "volumes.h"

// APhysicsVolume::SetZone: a volume lies in itself. The name is that of the Versus executable's function.
void APhysicsVolume::SetZone(UBOOL bTest, UBOOL bForceRefresh)
{
    if (bDeleteMe) {
        return;
    }
    if (bForceRefresh) {
        Region = FPointRegion(Level, INDEX_NONE, 0);
    }
    FPointRegion NewRegion = GetLevel()->Model->PointRegion(Level, Location);
    if (NewRegion.Zone != Region.Zone) {
        if (!bTest) {
            Region.Zone->eventActorLeaving(this);
            eventZoneChange(NewRegion.Zone);
        }
        Region = NewRegion;
        if (!bTest) {
            Region.Zone->eventActorEntered(this);
        }
    } else {
        Region = NewRegion;
    }
    PhysicsVolume = this;
}

// AActor::SetZone
//
// Finds the zone that the actor is in and the volume of the highest priority around it, and tells both and the actor
// of a change unless bTest is set. The name is that of the Versus executable's function.
void AActor::SetZone(UBOOL bTest, UBOOL bForceRefresh)
{
    if (bDeleteMe) {
        return;
    }
    if (bForceRefresh) {
        Region = FPointRegion(Level, INDEX_NONE, 0);
    }
    FPointRegion NewRegion = GetLevel()->Model->PointRegion(Level, Location);
    if (NewRegion.Zone != Region.Zone) {
        if (!bTest) {
            if (bIsPlayerPawn) {
                Region.Zone->eventActorLeaving(this);
            }
            eventZoneChange(NewRegion.Zone);
        }
        Region = NewRegion;
        if (!bTest) {
            Region.Zone->eventActorEntered(this);
        }
    } else {
        Region = NewRegion;
    }
    APhysicsVolume *NewVolume = Level->GetDefaultPhysicsVolume();
    for (INT i = 0; i < Touching.Num(); i++) {
        APhysicsVolume *Volume = Cast<APhysicsVolume>(Touching(i));
        if (Volume && Volume->Encompasses(Location) && Volume->Priority > NewVolume->Priority) {
            NewVolume = Volume;
        }
    }
    if (!bTest && NewVolume != PhysicsVolume) {
        if (PhysicsVolume) {
            PhysicsVolume->eventActorLeavingVolume(this);
            eventPhysicsVolumeChange(NewVolume);
        }
        PhysicsVolume = NewVolume;
        NewVolume->eventActorEnteredVolume(this);
    }
}

// APawn::SetZone
//
// The same for a pawn: the volumes hear of a pawn, and so does its controller.
void APawn::SetZone(UBOOL bTest, UBOOL bForceRefresh)
{
    if (bDeleteMe) {
        return;
    }
    if (bForceRefresh) {
        Region = FPointRegion(Level, INDEX_NONE, 0);
    }
    FPointRegion NewRegion = GetLevel()->Model->PointRegion(Level, Location);
    if (NewRegion.Zone != Region.Zone) {
        if (!bTest) {
            Region.Zone->eventActorLeaving(this);
            eventZoneChange(NewRegion.Zone);
        }
        Region = NewRegion;
        GPawnZoneChanged = 1;
        if (!bTest) {
            Region.Zone->eventActorEntered(this);
        }
    } else {
        Region = NewRegion;
    }
    APhysicsVolume *NewVolume = Level->GetDefaultPhysicsVolume();
    for (INT i = 0; i < Touching.Num(); i++) {
        APhysicsVolume *Volume = Cast<APhysicsVolume>(Touching(i));
        if (Volume && Volume->Encompasses(Location) && Volume->Priority > NewVolume->Priority) {
            NewVolume = Volume;
        }
    }
    if (NewVolume != PhysicsVolume) {
        if (!bTest) {
            if (PhysicsVolume) {
                PhysicsVolume->eventPawnLeavingVolume(this);
                eventPhysicsVolumeChange(NewVolume);
            }
            if (Controller) {
                Controller->eventNotifyPhysicsVolumeChange(NewVolume);
            }
        }
        PhysicsVolume = NewVolume;
        if (!bTest) {
            NewVolume->eventPawnEnteredVolume(this);
        }
    }
}

// ALevelInfo::GetDefaultPhysicsVolume: the volume of whatever lies in no other, made on first use. The name is that of
// the Versus executable's function.
APhysicsVolume *ALevelInfo::GetDefaultPhysicsVolume()
{
    if (!PhysicsVolume) {
        PhysicsVolume = Cast<APhysicsVolume>(
            GetLevel()->SpawnActor(ADefaultPhysicsVolume::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
        PhysicsVolume->Priority = -1000000;
        PhysicsVolume->bNoDelete = 1;
    }
    return PhysicsVolume;
}
