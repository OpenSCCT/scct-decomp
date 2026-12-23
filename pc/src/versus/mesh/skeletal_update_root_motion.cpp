// skeletal_update_root_motion.cpp -- where an animation puts the root bone of its actor
#include "../math/quat_coords.h"

FQuat RotatorToQuat(const FRotator &Rotation);              // 0x52df0
FQuat FMatrixToQuat(const FMatrix &Matrix);                 // 0x530c0
void AlignFQuatWith(FQuat &Quat, const FQuat &Other);       // 0x4f9c0
void FQuaternionCoords(const FQuat &Quat, const FVector &Origin, FCoords &Out); // 0xb2c30

// Clamp: 0x4f040. Retail calls it for a channel that plays backwards and expands it for one that
// plays forwards.
inline FLOAT Clamp(FLOAT Value, FLOAT Low, FLOAT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

// FAKEMATCH: the original is the pair of cycle counter statements that the shipped editor's build
// of this function has at the same two places (0x11101620 and 0x11101f87: a statistic -= the time
// stamp counter, then += it). The game compiles both away; what is left of them there is unknown.
// Only the second one leaves a trace: a dead temporary of at least two members after the last call.
struct FCycleStamp {
    DWORD Low, High;

    FCycleStamp() : Low(0), High(0) {}
};

// Where the root bone is: like FReferenceBonePose, one float shorter. The name is invented.
struct FRootPose {
    FQuat Orientation;
    FVector Position;
    INT Length, XSize, YSize;
};

// Out of line in retail (0xa5390).
template <> __declspec(noinline) TArray<FCoords>::~TArray()
{
    Remove(0, ArrayNum);
}

// Copies a coordinate system member by member. The name is invented.
inline FCoords MoveCoords(const FCoords &C) { return FCoords(C.Origin, C.XAxis, C.YAxis, C.ZAxis); }

// UpdateRootMotion (descriptive name): samples the root bone of channel 0 and stores its frame,
// in world space as well. A locked actor is sampled at the start of the sequence.
void USkeletalMeshInstance::UpdateRootMotion(AActor *Owner, BYTE bLocked)
{
    FCycleStamp();
    if (Channels.Num() <= 0) {
        while (Channels.Num() <= 0)
            Channels.AddZeroed();
        Channels.Shrink();
    }
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    FLOAT SavedFrame = Channels(0).AnimFrame;
    if (bLocked)
        Channels(0).AnimFrame = 0.f;
    if (Channels(0).AnimFrame < 0.f)
        Channels(0).AnimFrame = 0.f;
    if (CachedCoords.Num() != Mesh->RefSkeleton.Num()) {
        CachedCoords.Empty(Mesh->RefSkeleton.Num());
        CachedCoords.Add(Mesh->RefSkeleton.Num());
    }

    FRootPose RootPose;
    FScale MeshScale(Mesh->Scale * Owner->DrawScale * Owner->DrawScale3D, 0.f, SHEER_None);
    FRotator Rotation = Owner->Rotation;
    if (unk_74) {
        MeshCoords = GMath.UnitCoords * Owner->Location * Rotation * MeshScale;
    } else {
        const FVector &Location = Owner->Location;
        MeshCoords = GMath.UnitCoords * (Owner->PrePivot + Location) * Rotation * Mesh->RotOrigin
                   * MeshScale;
        FVector &Origin = MeshCoords.Origin;
        Origin.X = Mesh->Origin.X + Origin.X;
        Origin.Y = Mesh->Origin.Y + Origin.Y;
        Origin.Z = Mesh->Origin.Z + Origin.Z;
    }

    if (Mesh->InverseReferencePose.Num() == 0) {
        TArray<FCoords> Bones;
        Bones.Add(Mesh->RefSkeleton.Num());
        Mesh->InverseReferencePose.Add(Mesh->RefSkeleton.Num());
        for (INT i = 0; i < Mesh->RefSkeleton.Num(); i++) {
            FQuaternionCoords(Mesh->RefSkeleton(i).BonePos.Orientation,
                              Mesh->RefSkeleton(i).BonePos.Position, Bones(i));
            if (i > 0) {
                INT Parent = Mesh->RefSkeleton(i).ParentIndex;
                Bones(i) = Bones(i).ApplyPivot(Bones(Parent));
            }
            Mesh->InverseReferencePose(i) = Bones(i).GetInverse();
        }
    }
    LinkupsChanged();
    CurrentSkelAnim(0);

    MeshAnimChannel &Chan = Channels(0);
    if (Chan.MeshAnimIndex > -1 && AnimLinkups.Num()
        && AnimLinkups(Chan.MeshAnimIndex).BoneLinks.Num()) {
        MeshAnimLinkup &Linkup = AnimLinkups(Chan.MeshAnimIndex);
        UMeshAnimation *Anim = Linkup.Anim;
        UBOOL bTweening = Chan.AnimFrame < 0.f && unk_16c;
        MotionChunk *Motion = Anim ? Anim->GetMovement(Chan.AnimSequence) : 0;
        FMeshAnimSeq *Sequence = Anim ? Anim->GetAnimSeq(Chan.AnimSequence) : 0;
        FLOAT Time = 0.f;
        if (Sequence) {
            if (Chan.bAnimBackwards && !bLocked) {
                if (Chan.bAnimLoop)
                    Time = (1.f - Clamp(Chan.AnimFrame, 0.f, 1.f)) * Motion->TrackTime;
                else
                    Time = (1.f - Clamp(Chan.AnimFrame, 0.f, 1.f)) * Motion->TrackTime - 1.f;
            } else {
                Time = Clamp(Chan.AnimFrame, 0.f, 1.f) * Motion->TrackTime;
            }
        }
        if (Chan.MeshAnimIndex != -1 && Motion && !bTweening && Motion->IsReady()) {
            RootPose.YSize = 0;
            if (Time <= 0.f)
                Time = 0.f;
            if (Motion->RootTrack.KeyPos.Num() > 0) {
                Motion->SampleRootTrack(Time, RootPose.Orientation, RootPose.Position, this, 1,
                                        Chan.bAnimBackwards, Chan.bAnimLoop);
            } else if (Linkup.BoneLinks(0) < 0) {
                RootPose.Orientation = RotatorToQuat(Owner->Rotation);
                RootPose.Position = Owner->Location;
            } else {
                Motion->SampleTrack(Linkup.BoneLinks(0), Time, RootPose.Orientation,
                                    RootPose.Position, this, 1, Chan.bAnimBackwards,
                                    Chan.bAnimLoop);
            }
            RootPose.Length = RootPose.XSize = 0;
        }
        if (Chan.bMirror) {
            FCoords Mirrored;
            Mirrored = FCoords(RootPose.Orientation);
            Mirrored.Origin = RootPose.Position;
            FVector MirroredOrigin(-RootPose.Position.X, RootPose.Position.Y, RootPose.Position.Z);
            FCoords Inverted = Mirrored.Inverse();
            Inverted.XAxis.X = -Inverted.XAxis.X;
            Inverted.YAxis.X = -Inverted.YAxis.X;
            Inverted.ZAxis.X = -Inverted.ZAxis.X;
            Inverted.ZAxis = -Inverted.ZAxis;
            FCoords Result;
            Result = Inverted.Inverse();
            Result.Origin = MirroredOrigin;
            FQuat Quat = FMatrixToQuat(Result.Matrix());
            AlignFQuatWith(Quat, RootPose.Orientation);
            RootPose.Orientation = Quat;
            RootPose.Position = Result.Origin;
        }
        FCoords RootCoords = MoveCoords(FCoords(RootPose.Orientation));
        RootCoords.Origin = RootPose.Position;
        FCoords WorldCoords = RootCoords * MeshToWorld;
        if (bLocked) {
            unk_2b0 = RootCoords;
        } else {
            unk_250 = RootCoords;
            unk_280 = WorldCoords;
            RootLocation = WorldCoords.Origin;
            RootRotation = RootCoords.OrthoRotation();
            if (!bLockRoot && Channels(0).AnimFrame >= Channels(0).AnimLast)
                Owner->VirtualSlot76();
        }
    }
    Channels(0).AnimFrame = SavedFrame;
    FCycleStamp();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_RootMotion(USkeletalMeshInstance *Instance, AActor *First, AActor *Second)
{
    Escape(&GMath);
    Escape(&GMalloc);
    Instance->UpdateRootMotion(First, 0);
    Instance->UpdateRootMotion(Second, 1);
}
