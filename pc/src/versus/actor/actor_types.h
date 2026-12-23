// actor_types.h -- the small structures that actors hold
// Member names, types and offsets are those of the script packages. So are the class sizes.
#ifndef VERSUS_ACTOR_ACTOR_TYPES_H
#define VERSUS_ACTOR_ACTOR_TYPES_H

#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"

class AActor;
class AZoneInfo;
class UActorChannel;
class UNetConnection;

// What a tick covers.
enum ELevelTick { LEVELTICK_TimeOnly, LEVELTICK_ViewportsOnly, LEVELTICK_All };

// Core.Object.CompressedPosition
struct FCompressedPosition {
    FVector Location;
    FRotator Rotation;
    FVector Velocity;
};

// Engine.Actor.PointRegion
struct FPointRegion {
    AZoneInfo *Zone;
    INT iLeaf;
    BYTE ZoneNumber;

    FPointRegion() {}
    FPointRegion(AZoneInfo *InZone, INT InLeaf = -1, BYTE InZoneNumber = 0)
        : Zone(InZone), iLeaf(InLeaf), ZoneNumber(InZoneNumber) {}
};

// Engine.Actor.BatchReference
struct FBatchReference {
    INT BatchIndex;
    INT ElementIndex;

    FBatchReference() {}
    FBatchReference(INT InBatchIndex, INT InElementIndex)
        : BatchIndex(InBatchIndex), ElementIndex(InElementIndex) {}
};

// Engine.Actor.AnimRep
struct FAnimRep {
    FName AnimSequence;
    BYTE AnimLoop;
    BYTE AnimRate;
    BYTE AnimFrame;
    BYTE TweenRate;
};

// Engine.Actor.ActorNetChannel, one entry of the table that finds the channel of a connection
struct FActorNetChannel {
    UNetConnection *ActorConnection;
    UActorChannel *NetChannel;

    FActorNetChannel() : ActorConnection(0), NetChannel(0) {}
};

// Engine.Actor.ECamParam
struct ECamParam {
    FVector offset[4];
    FLOAT Distance[4];
    INT minYaw;
    INT maxYaw;
    INT minPitch;
    INT maxPitch;
    FLOAT Damping;
    FLOAT interSpeed;
    FLOAT collInterSpeed;
    FLOAT collCBInterSpeed;
    FLOAT targetXYSpeed;
    FLOAT targetZSpeed;
    FLOAT twigX;
    FLOAT twigZ;
    FLOAT biasCut;
    FLOAT biasSlope;
    FLOAT offsetSpeed;
    INT useAngles;
    INT alignPawn;
    INT usePitchCurve;
    INT useCollTarget;
    INT useCylColl;
    INT useColl;
    INT useTwig;
};

// A list of actors. The program links it itself; the scripts do not know it.
struct FActorLink {
    AActor *Actor;
    FActorLink *Next;

    FActorLink(AActor *InActor, FActorLink *InNext) : Actor(InActor), Next(InNext) {}
};

#endif
