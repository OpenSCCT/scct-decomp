// esb_collider.h -- an actor in the way of a soft-body patch (Versus)
#ifndef VERSUS_SOFTBODY_ESB_COLLIDER_H
#define VERSUS_SOFTBODY_ESB_COLLIDER_H

// The includer brings FVector.

class AActor;

// An actor in the way of the patch, in the space of the patch: 0x1c bytes.
struct FESBCollider {
    AActor *Actor;
    FVector Location;
    FVector Velocity;

    FESBCollider() {}
    FESBCollider(AActor *InActor, const FVector &InLocation, const FVector &InVelocity);
};

#endif
