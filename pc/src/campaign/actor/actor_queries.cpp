// actor_queries.cpp -- small questions about an actor: where a bone is, whether a box is free, directions in a cone
#include "../level/level.h"
#include "../level/model.h"
#include "../level/check_result.h"
#include "../level/primitive.h"
#include "../math/app_math.h"
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "volumes.h"

// AActor::GetVectorFrom: a random direction in a cone about a rotation. The name is that of the native.
FVector AActor::GetVectorFrom(const FRotator &RotationDir, const INT &ConeAngle)
{
    FCoords Coords = GMath.UnitCoords / RotationDir;
    Coords.RotateAboutAxis(Coords.XAxis, DegreesToRadians((appFrand() - 0.5f) * 360.0f));
    Coords.RotateAboutAxis(Coords.YAxis, DegreesToRadians((appFrand() - 0.5f) * ConeAngle));
    return Coords.OrthoRotation().Vector();
}

// AActor::GetBoneLocation: where a bone of the mesh is, or the origin when the mesh lacks it. The name is that of the
// native.
void AActor::GetBoneLocation(FName BoneName, FVector &OutLocation, UBOOL Option)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        INT BoneIndex = ((USkeletalMeshInstance *)MeshInstance)->MatchRefBone(BoneName);
        if (BoneIndex >= 0) {
            OutLocation = ((USkeletalMeshInstance *)MeshInstance)->GetBonePosition(BoneIndex, Option);
        } else {
            OutLocation = GMath.UnitCoords.Origin;
        }
    }
}

// AActor::FastPointCheck: whether nothing of the wanted kind lies in a box. The name is that of the native.
UBOOL AActor::FastPointCheck(const FVector &Center, const FVector &Extent, INT TraceType, UBOOL bNoPawn)
{
    DWORD TraceFlags = 0x17;
    if (TraceType == ETT_AsPlayer) {
        TraceFlags = 0x8017;
    } else if (TraceType == ETT_AsNPC) {
        TraceFlags = 0x10017;
    } else if (TraceType == ETT_AsProj) {
        TraceFlags = 0x20017;
    } else if (TraceType == ETT_AsVision) {
        TraceFlags = 0x80017;
    } else if (TraceType == ETT_AsNPCandPlayer) {
        TraceFlags = 0x18017;
    }
    if (bNoPawn) {
        TraceFlags |= 8;
    }
    return XLevel->SinglePointCheck(Center, Extent, TraceFlags, this, 0);
}

// AVolume::Encompasses: whether a place lies inside the volume. The name is that of the native.
UBOOL AVolume::Encompasses(FVector Point)
{
    if (!Brush) {
        return 0;
    }
    FCheckResult Hit(1.0f);
    return Brush->PointCheck(Hit, this, Point, GDefaultVector, 0) == 0;
}
