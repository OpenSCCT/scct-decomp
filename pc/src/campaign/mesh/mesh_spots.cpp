// mesh_spots.cpp -- the points beside the bones of a mesh, in the world
#include "skeletal_views.h"

// USkeletalMesh::UpdateSpots: where the points of a mesh are in this frame. The object is not used. The name is invented.
void USkeletalMesh::UpdateSpots(USkeletalMesh *SkeletalMesh, USkeletalMeshInstance *Instance)
{
    if (SkeletalMesh && Instance && Instance->SpotTime < GFrameTime) {
        Instance->SpotTime = GFrameTime;
        Instance->Spots.Reset();
        Instance->GetBoneCoords(0, 0);
        for (INT i = 0; i < SkeletalMesh->Spots.Num(); i++) {
            const FNumberedPoint &Spot = SkeletalMesh->Spots(i);
            FVector Place = Instance->BoneCoords(Spot.Number).Origin.TransformPointBy(Instance->RootCoords);
            FCoords Coords = Instance->RootCoords * Instance->BoneCoords(Spot.Number).Transpose();
            FVector Offset = Spot.Point.TransformVectorBy(Coords);
            Instance->Spots.AddItem(Place + Offset);
        }
    }
}
