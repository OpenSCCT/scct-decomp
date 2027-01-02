// skeleton_sync.h -- two methods of USkeletalMeshInstance that mesh/skeletal_mesh.h does not have yet
#ifndef CAMPAIGN_ACTOR_SKELETON_SYNC_H
#define CAMPAIGN_ACTOR_SKELETON_SYNC_H

#include "../mesh/skeletal_mesh.h"

// VIEW: part of USkeletalMeshInstance, to be joined with mesh/skeletal_mesh.h. The names are invented.
class USkeletonSync : public USkeletalMeshInstance {
public:
    FLOAT GetAnimRate(INT Channel);             // 0xd5570
    FLOAT GetTweenTarget(INT Channel);          // 0xd55a0
};

#endif // CAMPAIGN_ACTOR_SKELETON_SYNC_H
