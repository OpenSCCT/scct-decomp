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

// Never a unit of its own. Each body follows the recorded unit at the address its comment gives.

// The link reads the functions below as context. Other sources record them.
template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
inline FLOAT Clamp(FLOAT Value, FLOAT Low, FLOAT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

// AActor::ReplicateAnim (0x8ecc0)
void AActor::ReplicateAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT Frame, FLOAT TweenRate,
                           FLOAT Last, UBOOL bLooping)
{
    if (bReplicateAnimations && Channel == 0) {
        FLOAT NewRate = Last == 0.f ? 124.f : (Clamp(Rate, -4.f, 4.f) + 4.f) * 31.f;
        if (SimAnim.AnimSequence != Sequence || (FLOAT)SimAnim.AnimRate != NewRate
            || SimAnim.AnimLoop != bLooping)
            bNetDirty = 1;
        SimAnim.AnimSequence = Sequence;
        SimAnim.AnimLoop = (SimAnim.AnimLoop & ~1) | bLooping;
        SimAnim.AnimRate = (BYTE)NewRate;
        SimAnim.AnimFrame = (BYTE)((Clamp(Frame, -1.f, 1.f) + 1.f) * 127.f);
        SimAnim.TweenRate = (BYTE)(Clamp(TweenRate, 0.f, 63.f) * 4.f);
    }
}

// FBox::operator+= (0x86830) and operator+ (0x867c0)
FBox &FBox::operator+=(const FBox &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.Min.X);
        Min.Y = ::Min(Min.Y, Other.Min.Y);
        Min.Z = ::Min(Min.Z, Other.Min.Z);
        Max.X = ::Max(Max.X, Other.Max.X);
        Max.Y = ::Max(Max.Y, Other.Max.Y);
        Max.Z = ::Max(Max.Z, Other.Max.Z);
    } else {
        *this = Other;
    }
    return *this;
}
FBox FBox::operator+(const FBox &Other) const
{
    return FBox(*this) += Other;
}

enum { MAX_ADVANCE_PASSES = 4 };

// Instance status bit: destroy the instance instead of updating it.
enum { STATUS_Destroy = 2 };

// UVertMeshInstance::UpdateAnimation. A pass stops at the next notify, the end of the tween or
// the end of the sequence, and the time that is left goes to the next pass.
UBOOL UVertMeshInstance::UpdateAnimation(FLOAT DeltaSeconds)
{
    SetStatus(1);
    INT Passes = 0;
    while (Owner->IsAnimating(0) && DeltaSeconds > 0.f && ++Passes <= MAX_ADVANCE_PASSES
           && !(GetStatus() & STATUS_Destroy)) {
        FLOAT OldFrame = AnimFrame;
        if (AnimFrame >= 0.f) {
            if (AnimRate >= 0.f)
                AnimFrame += DeltaSeconds * AnimRate;
            else
                AnimFrame += Max(0.3f, -(Owner->Velocity.Size() * AnimRate)) * DeltaSeconds;
            if (bNotifies && Owner->Mesh) {
                void *Anim = GetAnimNamed(AnimSequence);
                if (Anim) {
                    FLOAT NearestDistance = 100000.f;
                    INT Nearest = -1;
                    for (INT i = 0; i < AnimGetNotifyCount(Anim); i++) {
                        FLOAT NotifyTime = AnimGetNotifyTime(Anim, i);
                        if (OldFrame < NotifyTime && AnimFrame >= NotifyTime) {
                            FLOAT Distance = NotifyTime - OldFrame;
                            if (Nearest == -1 || Distance < NearestDistance) {
                                NearestDistance = Distance;
                                Nearest = i;
                            }
                        }
                    }
                    if (Nearest > -1) {
                        DeltaSeconds = (AnimFrame - AnimGetNotifyTime(Anim, Nearest)) * DeltaSeconds
                                       / (AnimFrame - OldFrame);
                        AnimFrame = AnimGetNotifyTime(Anim, Nearest);
                        UAnimNotify *Notify = AnimGetNotifyObject(Anim, Nearest);
                        if (Notify)
                            Notify->Notify(this, Owner);
                        continue;
                    }
                }
            }
            if (AnimFrame < AnimLast)
                break;
            if (bAnimLoop) {
                if (AnimFrame < 1.f) {
                    DeltaSeconds = 0.f;
                } else {
                    DeltaSeconds = (AnimFrame - 1.f) * DeltaSeconds / (AnimFrame - OldFrame);
                    AnimFrame = 0.f;
                }
                if (OldFrame < AnimLast)
                    Owner->NotifyAnimEnd(0);
            } else {
                DeltaSeconds = (AnimFrame - AnimLast) * DeltaSeconds / (AnimFrame - OldFrame);
                AnimFrame = AnimLast;
                AnimRate = 0.f;
                Owner->NotifyAnimEnd(0);
            }
        } else {
            AnimFrame += DeltaSeconds * TweenRate;
            if (!(AnimFrame >= 0.f))
                break;
            DeltaSeconds = DeltaSeconds * AnimFrame / (AnimFrame - OldFrame);
            AnimFrame = 0.f;
            if (AnimRate == 0.f)
                Owner->NotifyAnimEnd(0);
        }
    }
    Owner->ReplicateAnim(0, AnimSequence, AnimRate, AnimFrame, TweenRate, AnimLast, bAnimLoop);
    if (GetStatus() & STATUS_Destroy) {
        delete this;
        return 1;
    }
    SetStatus(0);
    return 1;
}
