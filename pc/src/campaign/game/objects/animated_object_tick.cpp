// animated_object_tick.cpp -- AEAnimatedObject: keeps the bones of the object up to date
#include "../../object/class.h"
#include "../../mesh/skeletal_mesh.h"
#include "animated_object.h"

// AEAnimatedObject::Tick: overrides the virtual function in slot 44. Asking for a bone updates all of them.
UBOOL AEAnimatedObject::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()) && MeshInstance)
        ((USkeletalMeshInstance *)MeshInstance)->GetBonePosition(0, 1);
    return 1;
}
