// pawn_root_motion.h -- the skeletal mesh instance as a pawn's root motion uses it
#ifndef VERSUS_GAME_PAWN_PAWN_ROOT_MOTION_H
#define VERSUS_GAME_PAWN_PAWN_ROOT_MOTION_H

#include "pawn_modes_layout.h"
#include "../../mesh/mesh_animation_data.h"
#include "../../mesh/animation_channel.h"

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *InOwner);
};

class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
};

// The root movement of one sequence; only the fields read here are known.
struct FMotionChunk {
    BYTE unk_0[0x48];
    INT unk_48;
};

struct MeshAnimLinkup {
    UMeshAnimation *Anim;
    BYTE unk_4[0x14];
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0xa8 - 0x28];
    MeshAnimLinkup *AnimLinkups;
    BYTE unk_ac[0x100 - 0xac];
    MeshAnimChannel *Channels;
    BYTE unk_104[0x184 - 0x104];
    UBOOL bLockRoot;
    FVector RootLocation;
    FRotator RootRotation;
    FVector OldRootLocation;
    FRotator OldRootRotation;

    UBOOL LockRootMotion(UBOOL bLock);
    void UpdateRootMotion(AActor *Owner, BYTE bLocked);    // name descriptive
    FVector ConsumeDelta();
    FRotator ConsumeYawDelta();
};

#endif // VERSUS_PAWN_ROOT_MOTION_H
