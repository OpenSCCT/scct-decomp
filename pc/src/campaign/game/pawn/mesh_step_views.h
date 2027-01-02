// mesh_step_views.h -- methods of USkeletalMeshInstance that only the pawn of the game calls
#ifndef CAMPAIGN_GAME_PAWN_MESH_STEP_VIEWS_H
#define CAMPAIGN_GAME_PAWN_MESH_STEP_VIEWS_H

#include "../../mesh/skeletal_mesh.h"

// VIEW: part of USkeletalMeshInstance, to be joined with mesh/skeletal_mesh.h. The names are invented.
class USkeletalMeshInstanceSteps : public USkeletalMeshInstance {
public:
    void PushNode(INT Node, const FVector &Impulse);                    // 0xee440
    void PushBone(INT Bone, const FVector &Impulse);                    // 0xee4a0
    void SetRootLocked(UBOOL bLocked);                                  // 0xd0d30
    void GetFootFrame(void *Anim, FLOAT Frame, FLOAT &FootFrame);       // 0xec0d0
    FLOAT GetBlendTime(INT Channel);                                    // 0xd53e0
    FLOAT GetBlendTarget(INT Channel);                                  // 0xd53b0
    FLOAT GetForcedFrame(INT Channel);                                  // 0xd55a0
    FLOAT GetFrameCount(void *Anim);                                    // 0xc84f0
    void KeepChannel(INT Channel, UBOOL bKeep);                         // 0xd0c80
    INT GetAnimHandedness(FName Sequence);                              // 0xc83d0
    inline void AddLinkTest(INT Bone, INT OtherBone);
};

// VIEW: part of FMotionChunk, to be joined with mesh/skeletal_mesh.h
struct FMotionChunkUse : FMotionChunk {
    void SetUser(AActor *User);                                         // 0xc8290, does nothing; the name is invented
};

// Two bones between which the mesh looks for a wall
struct FLinkTest {
    INT Bone;
    INT OtherBone;
    FLinkTest() {}
    FLinkTest(INT InBone, INT InOtherBone) : Bone(InBone), OtherBone(InOtherBone) {}
};

// VIEW: an array of pairs of bones, to be joined with SeparatedPairs of mesh/ragdoll_views.h
class FLinkTestArray {
public:
    INT AddItem(const FLinkTest &Item);                                 // 0xe9140
};

// VIEW: part of USkeletalMeshInstance, to be joined with mesh/skeletal_mesh.h
struct FSkeletalMeshLinkTests {
    BYTE unk_0[0x250];
    FLinkTestArray LinkTests;           // 0x250; the name is invented
};

// USkeletalMeshInstanceSteps::AddLinkTest: adds a pair of bones. The name is invented.
inline void USkeletalMeshInstanceSteps::AddLinkTest(INT Bone, INT OtherBone)
{
    FLinkTest Test;
    Test.Bone = Bone;
    Test.OtherBone = OtherBone;
    ((FSkeletalMeshLinkTests *)this)->LinkTests.AddItem(Test);
}

// VIEW: part of USkeletalMesh, to be joined with mesh/skeletal_mesh.h. The numbers of the bones of the feet.
struct FSkeletalMeshFeet {
    BYTE unk_0[0x23c];
    INT LeftFoot;                       // 0x23c; the names are invented
    BYTE unk_240[0xc];
    INT RightFoot;                      // 0x24c
    BYTE unk_250[0x1c];
    INT LeftToe;                        // 0x26c
    BYTE unk_270[0x34];
    INT RightToe;                       // 0x2a4
};

#endif // CAMPAIGN_GAME_PAWN_MESH_STEP_VIEWS_H
