// pawn_animation_views.h -- what a pawn keeps of the animations of its mesh
//
// VIEW: part of APawn, to be joined with actor/pawn.h and actor/pawns.h.
#ifndef CAMPAIGN_MESH_PAWN_ANIMATION_VIEWS_H
#define CAMPAIGN_MESH_PAWN_ANIMATION_VIEWS_H

#include "skeletal_views.h"

// Engine.Pawn: 0x6d8 bytes
class APawn : public AActor {
public:
    BYTE                     unk_2b4[0x258];
    // Kept while the pawn has no instance (USkeletalMeshInstance::SaveAnimState). The names of the two are invented.
    TArray<FBoneControl>     SavedBoneDirections;   // 0x50c
    TArray<UMeshAnimation *> SavedAnimSets;         // 0x518
};

#endif // CAMPAIGN_MESH_PAWN_ANIMATION_VIEWS_H
