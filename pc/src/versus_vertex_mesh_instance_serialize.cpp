// versus_vertex_mesh_instance_serialize.cpp -- a vertex mesh instance's transient state
#include "versus_vertex_mesh_instance.h"

// UVertMeshInstance::Serialize
void UVertMeshInstance::Serialize(FArchive &Ar)
{
    UPrimitive::Serialize(Ar);
    if (!Ar.IsPersistent()) {
        UPrimitive::Serialize(Ar);
        Ar << TweenVerts;
        Ar << CachedVerts;
        Ar << unk_90;
        Ar << unk_94;
        Ar << unk_9c;
        Ar << unk_a0;
        Ar << unk_a4;
    }
}
