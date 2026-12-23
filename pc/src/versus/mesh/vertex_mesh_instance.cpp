// vertex_mesh_instance.cpp -- an instance of a vertex mesh: its sequences, its bounds and its
// state in an archive
#include "vertex_mesh_instance.h"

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

// UVertMeshInstance::SetAnimFrame
void UVertMeshInstance::SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag)
{
    if (!UnitFlag) {
        AnimFrame = Frame;
    } else {
        FLOAT FrameCount = AnimGetFrameCount(GetAnimNamed(AnimSequence));
        AnimFrame = FrameCount >= 1.f ? Frame / (FrameCount - 1.f) : Frame;
    }
}

// UVertMeshInstance::GetAnimCount
INT UVertMeshInstance::GetAnimCount()
{
    return GetVertMesh()->AnimSeqs.Num();
}

// UVertMeshInstance::GetAnimIndexed
void *UVertMeshInstance::GetAnimIndexed(INT Index)
{
    return &GetVertMesh()->AnimSeqs(Index);
}

// UVertMeshInstance::AnimIsInGroup
UBOOL UVertMeshInstance::AnimIsInGroup(void *Anim, FName Group)
{
    FMeshAnimSeq *Seq = (FMeshAnimSeq *)Anim;
    for (INT i = 0; i < Seq->Groups.Num(); i++)
        if (Seq->Groups(i) == Group)
            return 1;
    return 0;
}

// UVertMeshInstance::AnimGetNotifyTime
FLOAT UVertMeshInstance::AnimGetNotifyTime(void *Anim, INT Index)
{
    return ((FMeshAnimSeq *)Anim)->Notifys(Index).Time;
}

// UVertMeshInstance::AnimGetNotifyText
const TCHAR *UVertMeshInstance::AnimGetNotifyText(void *Anim, INT Index)
{
    return *((FMeshAnimSeq *)Anim)->Notifys(Index).Function;
}

// UVertMeshInstance::AnimGetNotifyObject
UAnimNotify *UVertMeshInstance::AnimGetNotifyObject(void *Anim, INT Index)
{
    return ((FMeshAnimSeq *)Anim)->Notifys(Index).NotifyObject;
}

// UVertMeshInstance's slot 63: starts Sequence at Frame.
UBOOL UVertMeshInstance::SetAnimSequenceAt(FName Sequence, FLOAT Frame, INT unk_2, INT Channel)
{
    if (Channel)
        return 0;
    AnimFrame = Frame;
    AnimSequence = Sequence;
    return 1;
}

// UVertMeshInstance::SetScale
void UVertMeshInstance::SetScale(FVector NewScale)
{
    UVertMesh *VertMesh = GetVertMesh();
    VertMesh->Scale = NewScale;
    VertMesh->LODStrength = Max(Abs(VertMesh->Scale.X), Max(Abs(VertMesh->Scale.Y), Abs(VertMesh->Scale.Z)))
                            * VertMesh->BoundingSphere.W * 0.0078125f;
}

// UVertMeshInstance::IsAnimating
UBOOL UVertMeshInstance::IsAnimating(INT Channel)
{
    return Owner && Channel == 0 && AnimSequence != NAME_None
        && (AnimFrame >= 0.f ? AnimRate != 0.f : TweenRate != 0.f);
}

// UVertMeshInstance::StopAnimating
UBOOL UVertMeshInstance::StopAnimating()
{
    if (Owner) {
        AnimSequence = NAME_None;
        AnimFrame = 0.f;
        AnimRate = 0.f;
        return 1;
    }
    return 0;
}

// UVertMeshInstance's slot 57
UBOOL UVertMeshInstance::IsAnimPastLastFrame(INT Channel)
{
    return AnimFrame < AnimLast;
}

// UVertMeshInstance::AnimStopLooping
UBOOL UVertMeshInstance::AnimStopLooping(INT Channel)
{
    bAnimLoop = 0;
    unk_d4 = 0;
    return 1;
}

// UVertMeshInstance::GetActiveAnimSequence
FName UVertMeshInstance::GetActiveAnimSequence(INT Channel)
{
    if (Channel == 0)
        return AnimSequence;
    return NAME_None;
}

// UVertMeshInstance::GetActiveAnimRate
FLOAT UVertMeshInstance::GetActiveAnimRate(INT Channel)
{
    if (Channel == 0)
        return AnimRate;
    return 0.f;
}

// UVertMeshInstance::GetActiveAnimFrame
FLOAT UVertMeshInstance::GetActiveAnimFrame(INT Channel)
{
    if (Channel == 0)
        return AnimFrame;
    return 0.f;
}

// UVertMeshInstance::GetRenderBoundingBox. A playing sequence is bounded by the boxes of the two
// frames it blends.
FBox UVertMeshInstance::GetRenderBoundingBox(const AActor *Owner)
{
    UVertMesh *VertMesh = GetVertMesh();
    FMeshAnimSeq *Seq = FindAnimSeq(AnimSequence);
    FBox Box;
    if (Seq && AnimFrame >= 0.f) {
        INT Frame = (INT)floor((AnimFrame + 1.f) * Seq->NumFrames);
        INT First = Seq->StartFrame + Frame % Seq->NumFrames;
        INT Second = Seq->StartFrame + (Frame + 1) % Seq->NumFrames;
        Box = VertMesh->BoundingBoxes(First) + VertMesh->BoundingBoxes(Second);
    } else {
        Box = VertMesh->BoundingBox;
    }
    return Box;
}
