// actor_state_record.h -- FActorStateRecord, what an actor keeps of itself while a packet is read
// AActor::PreNetReceive fills it, AActor::PostNetReceive compares and restores. The name of the
// structure is invented, the members have the names of the actor members they hold.
#ifndef VERSUS_ACTOR_ACTOR_STATE_RECORD_H
#define VERSUS_ACTOR_ACTOR_STATE_RECORD_H

#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "actor_types.h"

class AActor;
class UMaterial;
class UStaticMesh;

struct FActorStateRecord {
    FVector Location;
    FVector RelativeLocation;
    FVector SimInterpolate;
    FVector DrawScale3D;
    FRotator Rotation;
    FRotator RelativeRotation;
    AActor *Base;
    UBOOL bCollideActors;
    FAnimRep SimAnim;
    FLOAT DrawScale;
    BYTE DrawType;
    FName AnimAction;
    FCompressedPosition PawnPosition;
    UMaterial *RepSkin;
    UStaticMesh *StaticMesh;
};

#endif
