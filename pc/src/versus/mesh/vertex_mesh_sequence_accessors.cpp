// vertex_mesh_sequence_accessors.cpp -- what a vertex mesh instance says about a sequence
//
// The slot names are those of mesh/vertex_mesh_instance.h, IsAnimLooping excepted: that name is
// invented from the member it returns.
#include "../build.h"
#include "../core/name.h"
#include "../object/object_unmerged.h"
#include "animation_sequence.h"

// Only the three methods and the member they use; the whole class is in
// mesh/vertex_mesh_instance.h, whose list of the slots it overrides leaves them out.
class UVertMeshInstance {
public:
    virtual FLOAT AnimGetRate(void *Anim);
    virtual INT AnimGetNotifyCount(void *Anim);
    virtual UBOOL IsAnimLooping(INT Channel);

    BYTE unk_4[0xd8 - 0x4];
    UBOOL bAnimLoop;                    // +0xd8
};

// UVertMeshInstance::AnimGetRate
FLOAT UVertMeshInstance::AnimGetRate(void *Anim)
{
    return ((FMeshAnimSeq *)Anim)->Rate;
}

// UVertMeshInstance::AnimGetNotifyCount
INT UVertMeshInstance::AnimGetNotifyCount(void *Anim)
{
    return ((FMeshAnimSeq *)Anim)->Notifys.Num();
}

// UVertMeshInstance::IsAnimLooping
UBOOL UVertMeshInstance::IsAnimLooping(INT Channel)
{
    return bAnimLoop;
}
