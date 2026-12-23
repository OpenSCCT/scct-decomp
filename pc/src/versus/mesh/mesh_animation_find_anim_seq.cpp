// mesh_animation_find_anim_seq.cpp -- UMeshAnimation finds a sequence or its motion chunk by name
#include "../build.h"
#include "mesh_animation.h"

FMeshAnimSeq *UMeshAnimation::GetAnimSeq(FName Name)
{
    for (INT Index = 0; Index < AnimSeqs.Num(); ++Index) {
        FMeshAnimSeq &Sequence = AnimSeqs(Index);
        if (Name == Sequence.Name)
            return &Sequence;
    }
    return 0;
}

MotionChunk *UMeshAnimation::GetMovement(FName Name)
{
    for (INT Index = 0; Index < AnimSeqs.Num(); ++Index)
        if (Name == AnimSeqs(Index).Name)
            return &Moves(Index);
    return 0;
}
