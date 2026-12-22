// versus_sbase_animated_mesh.h -- the skeletal mesh instance as the root motion of SBase's
// animated mesh uses it
#ifndef VERSUS_SBASE_ANIMATED_MESH_H
#define VERSUS_SBASE_ANIMATED_MESH_H

// The division of a vector is a call in this file's functions.
#define VERSUS_VECTOR_DIVIDE_CALL __declspec(noinline)
#include "versus_sbase_devices_layout.h"

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *InOwner);
};

class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
};

// The root movement of one sequence; only the field read here is known.
struct FMotionChunk {
    BYTE unk_0[0x48];
    INT  unk_48;
};

class UMeshAnimation : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual FMotionChunk *GetMovement(INT Sequence);
};

struct MeshAnimLinkup {
    UMeshAnimation *Anim;
    BYTE            unk_4[0x14];
};

struct MeshAnimChannel {
    INT  unk_0;
    INT  LinkupIndex;
    INT  Sequence;
    BYTE unk_c[0x74 - 0xc];
    BYTE bBackwards;
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;

    // FAKEMATCH: the original is an ordinary member; the link passes this on the stack.
    UBOOL __stdcall LockRootMotion(UBOOL bLock);
    FVector ConsumeDelta();
    FRotator ConsumeYawDelta();

    BYTE             unk_28[0xa8 - 0x28];
    MeshAnimLinkup  *AnimLinkups;
    BYTE             unk_ac[0x100 - 0xac];
    MeshAnimChannel *Channels;
    BYTE             unk_104[0x184 - 0x104];
    UBOOL            bLockRoot;
    FVector          RootLocation;
    FRotator         RootRotation;
    FVector          OldRootLocation;
    FRotator         OldRootRotation;
};

// Retail 0xb9c40; the name is invented.
// FAKEMATCH: the original is a member of the instance; the link passes this on the stack.
void __stdcall UpdateRootMotion(USkeletalMeshInstance *Instance, AActor *Owner, UBOOL bLocked);

#endif // VERSUS_SBASE_ANIMATED_MESH_H
