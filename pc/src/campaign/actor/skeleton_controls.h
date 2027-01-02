// skeleton_controls.h -- methods of USkeletalMeshInstance that actors call
#ifndef CAMPAIGN_ACTOR_SKELETON_CONTROLS_H
#define CAMPAIGN_ACTOR_SKELETON_CONTROLS_H

#include "../mesh/skeletal_mesh.h"

// VIEW: part of USkeletalMeshInstance, to be joined with mesh/skeletal_mesh.h. The names are invented.
class USkeletonControls : public USkeletalMeshInstance {
public:
    void ForgetAimBone();                       // 0xdb640, sets AimBone5 to 0
    void MoveHumanik(const FVector &Delta);     // 0xc9c30
};

// VIEW: part of AActor, to be joined with actor.h. The name is invented.
class AActorSkeleton : public AActor {
public:
    void ForgetAimBone();                       // slot 146
};

#endif // CAMPAIGN_ACTOR_SKELETON_CONTROLS_H
