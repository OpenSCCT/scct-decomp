// named_bone_coords.cpp -- where a bone or another named place of a mesh is in the world
#include "skeletal_views.h"

// USkeletalMeshInstance::GetBoneCoords: the axes and the place of a named place of the mesh. The name comes from the native that
// calls it.
FCoords USkeletalMeshInstance::GetBoneCoords(FName BoneName, UBOOL bUpdate)
{
    FCoords Result = GMath.UnitCoords;
    USkeletalMesh *SkeletalMesh = (USkeletalMesh *)Mesh;
    if (SkeletalMesh) {
        if (!MeshCoords.Num() || (FrameTime < GFrameTime && bUpdate)) {
            AActor *Actor = GetActor();
            if (Actor) {
                INT NumBones;
                GetFrame(Actor, 0, 0, 0, NumBones, 2);
            }
        }
        if (MeshCoords.Num()) {
            FCoords Bone, Place;
            if (SkeletalMesh->GetTagCoords(BoneName, this, Bone, Place)) {
                FCoords Coords;
                Coords = Place.ApplyPivot(Bone);
                FVector Origin = (Coords * RootCoords).Origin;
                Result = Coords.Transpose() * RootCoords;
                Result.Origin = Origin;
            }
        }
    }
    return Result;
}
