// skeletal_mesh_instance_is_animating.cpp -- USkeletalMeshInstance::IsAnimating
// The channels are those of mesh/skeletal_channels_more.c.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "animation_channel.h"


class USkeletalMeshInstance {
public:
    unsigned char unk_0[0x100]; // vtable included; slot 51 per vtable
    MeshAnimChannel *Blends;
    INT BlendsNum;
    UBOOL IsAnimating(INT Channel);
};

UBOOL USkeletalMeshInstance::IsAnimating(INT Channel)
{
    if (BlendsNum > Channel && Channel >= 0 && Blends[Channel].AnimSequence != NAME_None) {
        if (Blends[Channel].AnimFrame >= 0.f ? Blends[Channel].AnimRate != 0.f : Blends[Channel].TweenRate != 0.f)
            return 1;
    }
    return 0;
}
