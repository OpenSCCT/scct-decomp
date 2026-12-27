// skeletal_sequences.cpp -- the animation sets of a skeletal mesh instance and their sequences
#include "skeletal_mesh.h"
#include "../core/array_clear.h"
#include "../core/array_empty_all.h"
#include "../core/name_table.h"
#include "anim_notify.h"

// Finds the bone of Anim for every bone of Mesh, by name. Map holds -1 where there is none.
// Returns how many bones were found. The name is invented.
static INT BuildBoneRemap(USkeletalMesh *Mesh, UMeshAnimation *Anim, TArray<INT> &Map)
{
    INT Matched = 0;
    Map.Empty();
    Map.Add(Mesh->RefSkeleton.Num());
    for (INT i = 0; i < Mesh->RefSkeleton.Num(); i++) {
        Map(i) = -1;
        for (INT j = 0; j < Anim->RefBones.Num(); j++) {
            if (Mesh->RefSkeleton(i).Name == Anim->RefBones(j).Name) {
                Map(i) = j;
                Matched++;
                break;
            }
        }
    }
    return Matched;
}

// The same with the bones of another mesh.
INT BuildBoneLinks(MeshAnimLinkup &Linkup, USkeletalMesh *Mesh, USkeletalMesh *Reference)
{
    INT Matched = 0;
    Linkup.BoneLinks.Empty();
    Linkup.BoneLinks.Add(Mesh->RefSkeleton.Num());
    for (INT i = 0; i < Mesh->RefSkeleton.Num(); i++) {
        Linkup.BoneLinks(i) = -1;
        for (INT j = 0; j < Reference->RefSkeleton.Num(); j++) {
            if (Reference->RefSkeleton(j).Name == Mesh->RefSkeleton(i).Name) {
                Linkup.BoneLinks(i) = j;
                Matched++;
                break;
            }
        }
    }
    return Matched;
}

// The number of the linkup that uses Anim, or -1. The name is invented.
INT FindAnimLinkup(TArray<MeshAnimLinkup> &Linkups, UMeshAnimation *Anim)
{
    for (INT i = 0; i < Linkups.Num(); i++)
        if (Linkups(i).Anim == Anim)
            return i;
    return -1;
}

// Rebuilds the bone map of every linkup that was made for another mesh.
void USkeletalMeshInstance::LinkupsChanged()
{
    for (INT i = 0; i < AnimLinkups.Num(); i++) {
        if (AnimLinkups(i).Anim && AnimLinkups(i).RefMesh != GetMesh()) {
            BuildBoneRemap((USkeletalMesh *)GetMesh(), AnimLinkups(i).Anim,
                           AnimLinkups(i).BoneLinks);
            AnimLinkups(i).RefMesh = (USkeletalMesh *)GetMesh();
        }
    }
}

// Drops every cached pose and bone controller with the old mesh.
void USkeletalMeshInstance::SetMesh(UMesh *InMesh)
{
    Mesh = InMesh;
    CachedOrientations.Empty();
    CachedPositions.Empty();
    CachedCoords.Empty();
    Scalers.Empty();
    BoneAdjustments.Empty();
    BoneDirections.Empty();
    if (Mesh)
        LinkupsChanged();
}

// Nothing is added when the animation set is linked already.
UBOOL USkeletalMeshInstance::SetAnimLinkup(UMeshAnimation *Anim, UMesh *RefMesh)
{
    if (Anim) {
        TArray<MeshAnimLinkup> &Linkups = AnimLinkups;
        INT Found = -1;
        for (INT i = 0; i < Linkups.Num(); i++) {
            if (Linkups(i).Anim == Anim) {
                Found = i;
                break;
            }
        }
        if (Found == -1) {
            INT Index = AnimLinkups.Num();
            AnimLinkups.AddZeroed();
            AnimLinkups(Index).Anim = Anim;
            AnimLinkups(Index).RefMesh = (USkeletalMesh *)RefMesh;
        }
        LinkupsChanged();
    }
    return 1;
}

// Links the default animation set of the mesh when there is no other.
void USkeletalMeshInstance::ActualizeAnimLinkups()
{
    if (this && AnimLinkups.Num() == 0 && GetMesh() && ((USkeletalMesh *)GetMesh())->DefaultAnim) {
        SetAnimLinkup(((USkeletalMesh *)GetMesh())->DefaultAnim,
                      ((USkeletalMesh *)GetMesh())->DefaultRefMesh);
    }
}

UMeshAnimation *USkeletalMeshInstance::CurrentSkelAnim(INT Channel)
{
    ActualizeAnimLinkups();
    if (Channel >= 0 && Channel < Channels.Num()) {
        INT Index = Channels(Channel).MeshAnimIndex;
        if (Index > -1 && AnimLinkups.Num() > Index && AnimLinkups(Index).Anim)
            return AnimLinkups(Index).Anim;
        return ((USkeletalMesh *)GetMesh())->DefaultAnim;
    }
    return ((USkeletalMesh *)GetMesh())->DefaultAnim;
}

INT USkeletalMeshInstance::GetAnimCount()
{
    ActualizeAnimLinkups();
    INT Count = 0;
    for (INT i = 0; i < AnimLinkups.Num(); i++)
        if (AnimLinkups(i).Anim)
            Count += AnimLinkups(i).Anim->AnimSeqs.Num();
    return Count;
}

// Frames per second of the sequence that a channel plays, 30 when it has none.
FLOAT USkeletalMeshInstance::GetSequenceRate(INT Channel)
{
    if (ValidateAnimChannel(Channel)) {
        FLOAT Rate = AnimGetRate(GetAnimNamed(GetActiveSequence(Channel)));
        if (Rate != 0.0f)
            return Rate;
    }
    return 30.0f;
}

void *USkeletalMeshInstance::GetAnimIndexed(INT Index)
{
    if (CurrentSkelAnim(0) && CurrentSkelAnim(0)->AnimSeqs.Num() > Index)
        return &CurrentSkelAnim(0)->AnimSeqs(Index);
    return 0;
}

void *USkeletalMeshInstance::GetAnimNamed(FName Sequence)
{
    ActualizeAnimLinkups();
    for (INT i = 0; i < AnimLinkups.Num(); i++) {
        UMeshAnimation *Anim = AnimLinkups(i).Anim;
        if (Anim)
            for (INT j = 0; j < Anim->AnimSeqs.Num(); j++)
                if (Sequence == Anim->AnimSeqs(j).Name)
                    return &AnimLinkups(i).Anim->AnimSeqs(j);
    }
    return 0;
}

FName USkeletalMeshInstance::AnimGetName(void *Anim)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    if (Sequence)
        return Sequence->Name;
    return NAME_None;
}

FName USkeletalMeshInstance::AnimGetGroup(void *Anim)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    if (Sequence->Groups.Num())
        return Sequence->Groups(0);
    return NAME_None;
}

UBOOL USkeletalMeshInstance::AnimIsInGroup(void *Anim, FName Group)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    if (!Sequence)
        return 0;
    for (INT i = 0; i < Sequence->Groups.Num(); i++)
        if (Sequence->Groups(i) == Group)
            return 1;
    return 0;
}

FLOAT USkeletalMeshInstance::AnimGetFrameCount(void *Anim)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    return Sequence ? (FLOAT)Sequence->NumFrames : 0.f;
}

FLOAT USkeletalMeshInstance::AnimGetRate(void *Anim)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    return Sequence ? Sequence->Rate : 0.f;
}

INT USkeletalMeshInstance::AnimGetNotifyCount(void *Anim)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    return Sequence ? Sequence->Notifys.Num() : 0;
}

FLOAT USkeletalMeshInstance::AnimGetNotifyTime(void *Anim, INT Index)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    return Sequence ? Sequence->Notifys(Index).Time : 0.f;
}

const TCHAR *USkeletalMeshInstance::AnimGetNotifyText(void *Anim, INT Index)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    return Sequence ? *Sequence->Notifys(Index).Function : 0;
}

UAnimNotify *USkeletalMeshInstance::AnimGetNotifyObject(void *Anim, INT Index)
{
    FMeshAnimSeq *Sequence = (FMeshAnimSeq *)Anim;
    return Sequence ? Sequence->Notifys(Index).NotifyObject : 0;
}

UMeshAnimation *USkeletalMeshInstance::FindAnimObjectForSequence(FName Sequence)
{
    ActualizeAnimLinkups();
    for (INT i = 0; i < AnimLinkups.Num(); i++) {
        UMeshAnimation *Anim = AnimLinkups(i).Anim;
        if (Anim && Anim->GetAnimSeq(Sequence))
            return AnimLinkups(i).Anim;
    }
    return 0;
}

// Puts a channel to a frame of a sequence and runs the notifies between the last frame and this
// one. A sequence that starts again passes its end.
UBOOL USkeletalMeshInstance::SetAnimFrameNotify(FName Sequence, FLOAT Frame, FLOAT Delta,
                                                INT Channel)
{
    if (!ValidateAnimChannel(Channel) || Channels.Num() <= Channel || Channel < 0)
        return 0;
    UMeshAnimation *MeshAnim = FindAnimObjectForSequence(Sequence);
    if (!MeshAnim)
        return 0;
    void *Anim = MeshAnim->GetAnimSeq(Sequence);
    if (Anim) {
        for (INT i = 0; i < AnimGetNotifyCount(Anim); i++) {
            FLOAT PrevFrame = Frame - Delta;
            FLOAT Time = AnimGetNotifyTime(Anim, i);
            if ((Delta > 0.f && ((Time <= Frame && Time > PrevFrame) || PrevFrame + 1.f < Time))
                || (Delta < 0.f && Time >= Frame && Time < PrevFrame)) {
                UAnimNotify *Notify = AnimGetNotifyObject(Anim, i);
                if (Notify)
                    Notify->Notify(this, GetActor());
            }
        }
    }
    INT Index = FindAnimLinkup(AnimLinkups, MeshAnim);
    Channels(Channel).MeshAnimIndex = Index;
    Channels(Channel).AnimFrame = Frame;
    Channels(Channel).AnimSequence = Sequence;
    return 1;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_SkeletalSequences(USkeletalMeshInstance *Instance, UMesh *First, UMesh *Second,
                              FName Name, FLOAT Value, FLOAT Other, INT Channel)
{
    Escape(&GMalloc);
    Instance->USkeletalMeshInstance::LinkupsChanged();
    Instance->USkeletalMeshInstance::LinkupsChanged();
    Instance->USkeletalMeshInstance::SetMesh(First);
    Instance->USkeletalMeshInstance::SetMesh(Second);
    Escape((void *)FindAnimLinkup(Instance->AnimLinkups, Instance->CurrentSkelAnim(0)));
    Escape((void *)FindAnimLinkup(Instance->AnimLinkups, Instance->CurrentSkelAnim(1)));
    Escape((void *)BuildBoneLinks(Instance->AnimLinkups(0), (USkeletalMesh *)First,
                                   (USkeletalMesh *)Second));
    Escape((void *)BuildBoneLinks(Instance->AnimLinkups(1), (USkeletalMesh *)Second,
                                   (USkeletalMesh *)First));
    Escape((void *)Instance->USkeletalMeshInstance::CurrentSkelAnim(Channel));
    Escape((void *)Instance->USkeletalMeshInstance::CurrentSkelAnim(1));
    Escape((void *)Instance->USkeletalMeshInstance::GetAnimCount());
    Escape((void *)Instance->USkeletalMeshInstance::GetAnimIndexed(Channel));
    Escape((void *)Instance->USkeletalMeshInstance::GetAnimNamed(Name));
    Value += Instance->GetSequenceRate(Channel);
    Value += Instance->GetSequenceRate(Channel + 1);
    Escape((void *)Instance->USkeletalMeshInstance::FindAnimObjectForSequence(Name));
    Escape((void *)Instance->USkeletalMeshInstance::SetAnimFrameNotify(Name, Value, Other,
                                                                       Channel));
}
