// versus_vertex_mesh_anim_info.cpp -- what a vertex mesh tells about one animation
#include "versus_animation_sequence.h"

// Only these two functions of the class are declared; versus_vertex_mesh_instance.h has the others.
// They are slots 42 and 45 of the vtable at 0x10c0a830.
class UVertMeshInstance {
public:
    virtual FName AnimGetName(void *Anim);
    virtual FLOAT AnimGetFrameCount(void *Anim);
};

// UVertMeshInstance::AnimGetName
FName UVertMeshInstance::AnimGetName(void *Anim)
{
    return ((FMeshAnimSeq *)Anim)->Name;
}

// UVertMeshInstance::AnimGetFrameCount
FLOAT UVertMeshInstance::AnimGetFrameCount(void *Anim)
{
    return (FLOAT)((FMeshAnimSeq *)Anim)->NumFrames;
}
