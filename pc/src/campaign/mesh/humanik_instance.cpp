// humanik_instance.cpp -- a skeleton in the library HumanIK and the copies of the mesh that use it
#include "humanik_views.h"
#include "../core/memory_allocator.h"

// VIEW: part of FMeshBone, to be joined with mesh/skeletal_mesh.h
// A bone of the reference skeleton: 0x40 bytes
struct FMeshBone {
    BYTE unk_0[0x34];
    INT  ParentIndex;       // 0x34
    BYTE unk_38[8];
};

// HumanIKMalloc: the library's memory comes from the engine. The name is invented.
void *HumanIKMalloc(DWORD Size)
{
    return GMalloc->Malloc(Size, L"HIKAlloc");
}

// FHumanIKCharacter::Create: tells the library which bones there are and where they rest. The links
// know the library's number of each bone before. The name is invented.
void FHumanIKCharacter::Create(const TArray<FCoords> &Coords, TArray<FMeshBone> &Skeleton)
{
    FHumanIKNodeList List;
    appMemzero(&List, sizeof(List));
    FHumanIKManager *Manager = GetHumanIKManager();
    INT i;
    for (i = 0; i < Links.ArrayNum; i++) {
        Links(i).Parent = Skeleton(i).ParentIndex;
        if (Links(i).Node != -1)
            List.Nodes[List.NumNodes++] = Links(i).Node;
    }
    State.Skeleton = HIKCreateSkeleton(&List, HumanIKMalloc);
    State.Nodes = HIKCreateNodes(State.Skeleton, HumanIKMalloc);
    for (i = 0; i < Links.ArrayNum; i++) {
        if (Links(i).Node != -1) {
            FCoords Rest = Coords(i);
            Manager->SetRest(State.Skeleton, Links(i).Node, Rest);
        }
    }
    HIKFinishSkeleton(State.Skeleton);
}

// FHumanIKCharacter::FHumanIKCharacter: an empty character, tag "mostCharacter". The name is
// invented.
FHumanIKCharacter::FHumanIKCharacter()
{
    NumInstances = 0;
}

// FHumanIKCharacter::~FHumanIKCharacter: ends the bones and what the library holds. The name is
// invented.
FHumanIKCharacter::~FHumanIKCharacter()
{
}

// FHumanIKInstance::FHumanIKInstance: one copy of a character, tag "mostCharacterInstance". The
// name is invented.
FHumanIKInstance::FHumanIKInstance(FHumanIKCharacter *InCharacter)
{
    bMoved = 1;
    bStarted = 0;
    bNewPose = 1;
    bSolved = 1;
    Character = InCharacter;
    Character->AddInstance();
}

// FHumanIKInstance::Reach: asks for a place and a rotation of an effector. The name is invented.
void FHumanIKInstance::Reach(INT Effector, INT Mode, const FCoords &Target, FLOAT Position,
                             FLOAT Rotation)
{
    FHumanIKManager *Manager = GetHumanIKManager();
    if (bNewPose) {
        Manager->ReadEffectors(Character->State.Skeleton, Manager->Effectors,
                               Character->State.Nodes, true, true);
        bNewPose = 0;
    }
    Manager->Reach(Manager->Effectors, Effector, Mode, Target, true, Position, true, Rotation);
    if (Rotation > 1e-6f || Position > 1e-6f)
        bMoved = 1;
}

// FHumanIKInstance::SetPositionAmount: how much the place of an effector counts. The name is
// invented.
void FHumanIKInstance::SetPositionAmount(INT Effector, FLOAT Amount)
{
    FHumanIKManager *Manager = GetHumanIKManager();
    if (bNewPose) {
        Manager->ReadEffectors(Character->State.Skeleton, Manager->Effectors,
                               Character->State.Nodes, true, true);
        bNewPose = 0;
    }
    Manager->SetPositionAmount(Manager->Effectors, Effector, Amount);
}

// FHumanIKInstance::SetRotationAmount: how much the rotation of an effector counts. The name is
// invented.
void FHumanIKInstance::SetRotationAmount(INT Effector, FLOAT Amount)
{
    FHumanIKManager *Manager = GetHumanIKManager();
    if (bNewPose) {
        Manager->ReadEffectors(Character->State.Skeleton, Manager->Effectors,
                               Character->State.Nodes, true, true);
        bNewPose = 0;
    }
    Manager->SetRotationAmount(Manager->Effectors, Effector, Amount);
}

// FHumanIKInstance::GetEffector: where the library holds an effector now. The name is invented.
void FHumanIKInstance::GetEffector(FCoords &Coords, INT Effector)
{
    FHumanIKManager *Manager = GetHumanIKManager();
    Manager->GetEffector(Manager->Effectors, Effector, Coords);
}

// FHumanIKInstance::ReadPose: keeps where each bone stands below its parent. The name is invented.
void FHumanIKInstance::ReadPose(const TArray<FCoords> &Coords)
{
    Character->State.Bones(0).Coords = Coords(0);
    for (INT i = 1; i < Character->Links.ArrayNum; i++) {
        FCoords Bone = Coords(i);
        FCoords Parent = Coords(Character->Links(i).Parent);
        Character->State.Bones(i).Coords = Bone.PivotInverse(Parent);
    }
}

// FHumanIKInstance::WritePose: the bones that the library does not know follow their parents. The
// name is invented.
void FHumanIKInstance::WritePose(TArray<FCoords> &Coords)
{
    Coords(0) = Character->State.Bones(0).Coords;
    for (INT i = 1; i < Character->Links.ArrayNum; i++) {
        if (Character->Links(i).Node != -1 && Character->State.Bones(i).bMoves) {
            if (i != 1)
                Coords(i).Origin = Character->State.Bones(i).Coords.ApplyPivot(
                    Coords(Character->Links(i).Parent)).Origin;
        } else {
            Coords(i) = Character->State.Bones(i).Coords.ApplyPivot(
                Coords(Character->Links(i).Parent));
        }
    }
}

// FHumanIKInstance::Begin: shows the library the pose of the bones. The name is invented.
void FHumanIKInstance::Begin(TArray<FCoords> &Coords)
{
    bMoved = 0;
    bStarted = 1;
    bNewPose = 1;
    FHumanIKManager *Manager = GetHumanIKManager();
    Manager->SetPose(Character, Character->State.Nodes, Coords);
    ReadPose(Coords);
}

// FHumanIKInstance::End: lets the library move the bones when something asks for it. The name is
// invented.
void FHumanIKInstance::End(TArray<FCoords> &Coords, FCameraSceneNode *SceneNode, BYTE bSolve)
{
    if (bSolve && bMoved) {
        FHumanIKManager *Manager = GetHumanIKManager();
        Manager->Solve(Character, this);
        Manager->GetPose(Character, Coords, Character->State.Nodes);
        WritePose(Coords);
        bMoved = 0;
        bNewPose = 1;
        bSolved = 1;
    }
    bStarted = 0;
}
