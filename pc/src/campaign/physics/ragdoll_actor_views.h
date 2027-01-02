// ragdoll_actor_views.h -- what an actor with a ragdoll needs of its mesh and of its copy of the mesh
//
// VIEW: part of USkeletalMesh and USkeletalMeshInstance, to be joined with mesh/skeletal_mesh.h. The names of the members
// are those of that header and of mesh/ragdoll_views.h. Names that stand in neither are invented.
#ifndef CAMPAIGN_PHYSICS_RAGDOLL_ACTOR_VIEWS_H
#define CAMPAIGN_PHYSICS_RAGDOLL_ACTOR_VIEWS_H

#include "havok_bodies.h"

#include "../level/primitive.h"
#include "../lib/havok/constraints/constraint.h"

class USkeletalMesh;
class USkeletalMeshInstance;

// A body of a ragdoll as the level lists it: 0x14 bytes
struct FRagdollPart {
    hkRigidBody *Body;
    FString      BoneName;                  // 0x04
    INT          Bone;                      // 0x10

    FRagdollPart() : Body(0) {}
};

// A ragdoll as the level lists it: 0x40 bytes
struct FRagdollSystem {
    TArray<INT>          unk_0;
    FBox                 Bounds;            // 0x0c
    TArray<FRagdollPart> Bodies;            // 0x28
    TArray<FRagdollPart> Parts;             // 0x34

    FRagdollSystem();                                                                       // 0x8d230
};

// A bone of the reference skeleton: 0x40 bytes
struct FMeshBone {
    FName   Name;
    BYTE    unk_4[0x30];
    INT     ParentIndex;                    // 0x34
    BYTE    unk_38[8];
};

// One box of a ragdoll: 0x1c bytes
struct FRagdollBox {
    INT     Bone;                           // 0x00
    FVector Offset;                         // 0x04, the middle of the box at the bone
    FVector Extent;                         // 0x10
};

// A bone that the ragdoll does not move although it moves the one above: 8 bytes
struct FRagdollLooseBone {
    INT Bone;
    INT unk_4;
};

// Two boxes that may be on different sides of a wall: 8 bytes
struct FRagdollPair {
    INT BoxA;
    INT BoxB;
};

// Whether aiming or the ragdoll moves a bone: 1 byte
struct FBoneUse {
    BYTE bAimed : 1;
    BYTE unk_1 : 1;
    BYTE bRagdoll : 1;
};

// What a script asks of one bone: 0x9c bytes
struct FBoneControl {
    BYTE unk_0[0x9c];
};

// Engine.Mesh and Engine.SkeletalMesh
class UMesh : public UPrimitive {
public:
    virtual UClass *MeshGetInstanceClass();                                                 // 32
    virtual USkeletalMeshInstance *MeshGetInstance(const AActor *Owner);                    // 33
};

class USkeletalMesh : public UMesh {
public:
    BYTE                       unk_54[0xf4];
    TArray<FMeshBone>          RefSkeleton;         // 0x148
    BYTE                       unk_154[0xc8];
    INT                        HipBone;             // 0x21c
    BYTE                       unk_220[0xfc];
    TArray<FRagdollBox>        RagdollBoxes;        // 0x31c
    BYTE                       unk_328[0x24];
    TArray<FRagdollLooseBone>  RagdollLooseBones;   // 0x34c

    DECLARE_LAZY_CLASS_IN(USkeletalMesh, L"Engine")
};

// Engine.SkeletalMeshInstance
class USkeletalMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();                                                             // 32
    virtual void SetActor(AActor *NewOwner);                                                // 33
    virtual USkeletalMesh *GetMesh();                                                       // 34
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void GetFrame(AActor *Owner, INT unk1, INT unk2, INT unk3, INT &NumBones, INT Option);  // 74

    BYTE                  unk_54[4];
    AActor               *Owner;            // 0x58
    BYTE                  unk_5c[0x18];
    UBOOL                 bNoPivot;         // 0x74
    BYTE                  unk_78[0x20];
    INT                   NumChannels;      // 0x98
    BYTE                  unk_9c[8];
    TSArray<FBoneControl> BoneAdjustments;  // 0xa4
    TSArray<FBoneControl> BoneDirections;   // 0xac
    BYTE                  unk_b4[0x14];
    TSArray<FQuat>        BoneQuats;        // 0xc8
    BYTE                  unk_d0[0x10];
    TSArray<FVector>      BonePositions;    // 0xe0
    BYTE                  unk_e8[4];
    TSArray<FVector>      unk_ec;
    BYTE                  unk_f4[0x64];
    INT                   unk_158;
    BYTE                  unk_15c[0xc];
    TSArray<FCoords>      MeshCoords;       // 0x168
    BYTE                  unk_170[0x18];
    TSArray<FCoords>      BoneCoords;       // 0x188
    BYTE                  unk_190[0x10];
    FCoords               RootCoords;       // 0x1a0
    BYTE                  unk_1d0[0x24];
    TArray<INT>           unk_1f4;
    BYTE                  unk_200[0x14];
    TArray<FSkeletonBody> RagdollBodies;    // 0x214
    TArray<hkConstraint *> RagdollHinges;   // 0x220
    TArray<hkConstraint *> RagdollJoints;   // 0x22c
    BYTE                  unk_238[0x18];
    TArray<FRagdollPair>  SeparatedPairs;   // 0x250
    BYTE                  unk_25c[0x18];
    TSArray<FBoneUse>     BoneUses;         // 0x274

    FVector GetBonePosition(INT BoneIndex, UBOOL bUpdate);                                  // 0xd24b0
    UBOOL SetBoneDirection(FName BoneName, FRotator BoneTurn, FVector BoneTrans, FLOAT Alpha, INT Space); // 0xd1810
    void ResetRootBone();                                                                   // 0xd3580
    void UpdateBoneChains();                                                                // 0xe70f0
    void InitRagdoll();                                                                     // 0xf93b0

    DECLARE_LAZY_CLASS_IN(USkeletalMeshInstance, L"Engine")
};

#endif // CAMPAIGN_PHYSICS_RAGDOLL_ACTOR_VIEWS_H
