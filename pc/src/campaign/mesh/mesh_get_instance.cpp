// mesh_get_instance.cpp -- UMesh: the copy of a mesh that belongs to an actor
#include "../object/class.h"
#include "skeletal_mesh.h"

// UMesh::MeshGetInstance: the actor's copy of this mesh. A copy of another mesh is replaced.
UMeshInstance *UMesh::MeshGetInstance(const AActor *Owner)
{
    UMeshInstance **Instance;
    if (!Owner) {
        if (DefaultInstance)
            return DefaultInstance;
        Instance = &DefaultInstance;
    } else if (Owner->bDeleteMe) {
        if (DefaultInstance)
            return DefaultInstance;
        Instance = &DefaultInstance;
    } else {
        if (Owner->MeshInstance) {
            if (Owner->MeshInstance->GetActor() == Owner && Owner->MeshInstance->GetMesh() == this)
                return Owner->MeshInstance;
            if (!(Owner->MeshInstance->GetInstanceFlags() & 1))
                delete Owner->MeshInstance;
            else
                Owner->MeshInstance->Release(2);
        }
        Instance = &((AActor *)Owner)->MeshInstance;
    }
    UClass *InstanceClass = MeshGetInstanceClass();
    if (!InstanceClass)
        InstanceClass = UMeshInstance::StaticClass();
    UObject *Outer = GetOuter();
    *Instance = (UMeshInstance *)StaticConstructObject(InstanceClass, Outer, NAME_None, 0x84004,
                                                       InstanceClass->GetDefaultObject());
    (*Instance)->SetMesh(this);
    (*Instance)->SetActor((AActor *)Owner);
    return *Instance;
}
