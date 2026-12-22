// versus_skeletal_bone_coords.cpp -- bone frames and the collision points that follow them
#include "versus_skeletal_pose_types.h"

// A collision vertex fixed to one bone.
struct FCollisionPoint {
    INT Bone;
    FVector Offset;
};

// GetBoneCoords: the frame of one bone in the mesh's coordinate system. Missing bases, or old
// ones when bForce is set, are computed first.
FCoords USkeletalMeshInstance::GetBoneCoords(DWORD BoneIndex, UBOOL bForce)
{
    AActor *Actor = GetActor();
    if (!Actor)
        return GMath.UnitCoords;
    if (!SpaceBases.Num() || (LastFrame < GFrameCounter && bForce))
        GetFrame(Actor, 0, 0, 0, (INT &)bForce, GetFrame_Bones);
    if (SpaceBases.Num() && BoneIndex < (DWORD)SpaceBases.Num()) {
        FCoords Result = SpaceBases(BoneIndex).Transpose() * MeshCoords;
        Result.Origin = SpaceBases(BoneIndex).Origin.TransformPointBy(MeshCoords);
        return Result;
    }
    return GMath.UnitCoords;
}

// UpdateCollisionPoints (descriptive name): poses the mesh's collision points once per frame.
// The posed points go to the instance.
void USkeletalMesh::UpdateCollisionPoints(USkeletalMesh *Mesh, USkeletalMeshInstance *Instance)
{
    if (Mesh && Instance && Instance->CollisionFrame < GFrameCounter) {
        Instance->CollisionFrame = GFrameCounter;
        TArray<FVector> &Points = Instance->CollisionPoints;
        Points.ArrayNum = 0;
        Instance->GetBoneCoords(0, 1);
        for (INT i = 0; i < Mesh->CollisionPoints.Num(); i++) {
            FCollisionPoint &Point = Mesh->CollisionPoints(i);
            FVector Origin, Offset;
            ASMTransformPoint(Instance->MeshCoords, Instance->SpaceBases(Point.Bone).Origin,
                              Origin);
            FCoords BoneCoords = Instance->MeshCoords
                                 * Instance->SpaceBases(Point.Bone).Transpose();
            ASMTransformVector(BoneCoords, Point.Offset, Offset);
            Instance->CollisionPoints(Instance->CollisionPoints.Add()) = Origin + Offset;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_BoneCoords(USkeletalMeshInstance *Instance, USkeletalMesh *Mesh, INT First,
                       INT Second)
{
    Escape(&GMath);
    Escape(&GMalloc);
    FCoords FirstCoords = Instance->GetBoneCoords(First, Second);
    Escape(&FirstCoords);
    FCoords SecondCoords = Instance->GetBoneCoords(Second, First);
    Escape(&SecondCoords);
    Mesh->UpdateCollisionPoints(Mesh, Instance);
}
