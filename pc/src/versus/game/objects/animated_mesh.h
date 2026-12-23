// animated_mesh.h -- the skeletal mesh instance as the root motion of SBase's
// animated mesh uses it
#ifndef VERSUS_GAME_OBJECTS_ANIMATED_MESH_H
#define VERSUS_GAME_OBJECTS_ANIMATED_MESH_H

// The division of a vector is a call in this file's functions.
#define VERSUS_VECTOR_DIVIDE_CALL __declspec(noinline)
#include "devices_layout.h"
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

// The root movement of one sequence; only the field read here is known.
struct FMotionChunk {
    BYTE unk_0[0x48];
    INT  unk_48;
};

struct MeshAnimLinkup {
    UMeshAnimation *Anim;
    BYTE            unk_4[0x14];
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;

    UBOOL LockRootMotion(UBOOL bLock);
    void UpdateRootMotion(AActor *Owner, BYTE bLocked);    // name descriptive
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
#endif // VERSUS_SBASE_ANIMATED_MESH_H
