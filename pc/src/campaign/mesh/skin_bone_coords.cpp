// skin_bone_coords.cpp -- the coordinates of the bones as the skin of a mesh takes them
#include "skeletal_views.h"

// USkeletalMeshInstance::GetSkinCoords: how each bone moves the vertices of the reference pose. The name is invented.
void USkeletalMeshInstance::GetSkinCoords(USkeletalMesh *SkinMesh, TArray<FCoords> &Result)
{
    Result.ArrayNum = 0;
    Result.Add(MeshCoords.Num());
    for (INT i = 0; i < MeshCoords.Num(); i++) {
        const FCoords &Bone = MeshCoords(i);
        const FCoords &Reference = SkinMesh->unk_398(i);
        FCoords &Out = Result(i);
        Out.Origin = Bone.Origin;
        Out.Origin.X = Out.Origin.X + (Reference.Origin | Bone.XAxis);
        Out.Origin.Y = Out.Origin.Y + (Reference.Origin | Bone.YAxis);
        Out.Origin.Z = Out.Origin.Z + (Reference.Origin | Bone.ZAxis);
        Out.XAxis = Reference.XAxis * Bone.XAxis.X + Reference.YAxis * Bone.XAxis.Y + Reference.ZAxis * Bone.XAxis.Z;
        Out.YAxis = Reference.XAxis * Bone.YAxis.X + Reference.YAxis * Bone.YAxis.Y + Reference.ZAxis * Bone.YAxis.Z;
        Out.ZAxis = Reference.XAxis * Bone.ZAxis.X + Reference.YAxis * Bone.ZAxis.Y + Reference.ZAxis * Bone.ZAxis.Z;
    }
}
