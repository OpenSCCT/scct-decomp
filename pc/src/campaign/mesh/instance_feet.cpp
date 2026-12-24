// instance_feet.cpp -- USkeletalMeshInstance: the feet of a pawn are moved to the floor below them
#include "../actor/controllers.h"
#include "../actor/pawns.h"
#include "../math/app_math.h"
#include "skeletal_mesh.h"

// USkeletalMeshInstance::SetNumFeetIKFloorNormal: how many places of the feet are remembered. The name comes from the native that
// calls it.
void USkeletalMeshInstance::SetNumFeetIKFloorNormal(INT Num)
{
    FeetIKFloorNormals.Empty();
    FeetIKFloorNormals.AddZeroed(Num);
    ResetFeetIKFloorNormals();
}

// USkeletalMeshInstance::AddFeetIKFloorNormal: remembers how level the floor is at the newest place and forgets the oldest. The
// name is invented.
void USkeletalMeshInstance::AddFeetIKFloorNormal(FLOAT NormalZ)
{
    if (!FeetIKFloorNormals.Num())
        SetNumFeetIKFloorNormal(1);
    for (INT i = 0; i < FeetIKFloorNormals.Num() - 1; i++)
        FeetIKFloorNormals(i) = FeetIKFloorNormals(i + 1);
    FeetIKFloorNormals(FeetIKFloorNormals.Num() - 1) = NormalZ;
}

// USkeletalMeshInstance::GetFeetIKFloorNormal: how level the floor is on average. The name is invented.
FLOAT USkeletalMeshInstance::GetFeetIKFloorNormal()
{
    if (!FeetIKFloorNormals.Num())
        SetNumFeetIKFloorNormal(1);
    INT Num = FeetIKFloorNormals.Num();
    FLOAT Sum = 0.f;
    for (INT i = 0; i < Num; i++)
        Sum += FeetIKFloorNormals(i);
    return Sum / Num;
}
