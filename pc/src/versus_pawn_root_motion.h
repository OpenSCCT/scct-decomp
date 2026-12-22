// versus_pawn_root_motion.h -- the skeletal mesh instance as a pawn's root motion uses it
#ifndef VERSUS_PAWN_ROOT_MOTION_H
#define VERSUS_PAWN_ROOT_MOTION_H

#include "versus_pawn_modes_layout.h"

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

class UMeshAnimation : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual FMotionChunk *GetMovement(INT Sequence);
};

struct MeshAnimLinkup {
    UMeshAnimation *Anim;
    BYTE unk_4[0x14];
};

struct MeshAnimChannel {
    INT unk_0;
    INT LinkupIndex;
    INT Sequence;
    BYTE unk_c[0x74 - 0xc];
    BYTE bBackwards;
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

    UBOOL __stdcall LockRootMotion(UBOOL bLock);
    FVector __stdcall ConsumeDelta();
    FRotator ConsumeYawDelta();
};

// FAKEMATCH: the original is a member of USkeletalMeshInstance (0xb9c40). The link gave it `this`
// on the stack, which a free __stdcall function imitates here. The name is descriptive.
void __stdcall UpdateRootMotion(USkeletalMeshInstance *Instance, AActor *Owner, UBOOL bLocked);

#endif // VERSUS_PAWN_ROOT_MOTION_H
