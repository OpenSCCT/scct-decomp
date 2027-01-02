// actor_anim_time.cpp -- AActor: how long an animation takes
#include "../mesh/skeletal_mesh.h"

// VIEW: part of FAnimSequence, to be joined with mesh/skeletal_mesh.h. Rate is named after its use.
struct FAnimSequenceRate : public FAnimSequence {
    FLOAT GetRate() const { return *(const FLOAT *)unk_18; }    // 0x18, frames in a second
};

// AActor::GetAnimTime: the time of an animation in seconds. The name is that of the native.
FLOAT AActor::GetAnimTime(FName Sequence)
{
    FLOAT Time = 0.0f;
    if (!MeshInstance)
        return 0.0f;
    UMeshAnimation *AnimSet = ((USkeletalMeshInstance *)MeshInstance)->FindAnimSet(Sequence);
    if (!AnimSet)
        return 0.0f;
    FAnimSequence *Anim = AnimSet->GetAnimSequence(Sequence);
    if (Anim)
        Time = Anim->NumFrames / ((FAnimSequenceRate *)Anim)->GetRate();
    return Time;
}
