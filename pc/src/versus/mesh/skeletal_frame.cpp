// skeletal_frame.cpp -- poses every bone of a skeletal mesh instance
#include "skeletal_frame_types.h"
#include "../core/app_memzero.h"
#include "../core/app_cycles.h"
#include "../render/render_globals.h"
#include "../core/array_add_zeroed.h"

// FAKEMATCH: the originals are operators of FVector in versus/math/core_math.h, which give retail's bytes
// elsewhere. These bodies only bring the x87 terms of this function into its order. The names are invented.
// FAKEMATCH: the original reads GMath_UnitZ of core_math.h, at 0x10ccacbc. As a variable of its own it swaps
// two operands in the cross product; as a part of one object that starts at GMath (0x10ccac00) it
// does not. versus/math/mirror_matrix.cpp shows the same.
struct FUnitVectors {
    BYTE unk_0[0xb8];
    FConstantVector UnitY;
    FConstantVector UnitZ;
    FConstantVector Zero;
    FConstantVector UnitX;
};
extern FUnitVectors GUnitVectors;

inline FVector Cross(const FVector &A, const FVector &B)
{
    const FLOAT &Part = B.Y;
    FVector Out(A.Y * B.Z - A.Z * Part, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
    return Out;
}

inline FVector &AddTo(FVector &V, const FVector &Other)
{
    V.X += Other.X;
    V.Y += Other.Y;
    V.Z += Other.Z;
    return V;
}

inline FVector &AddOnto(const FVector &Other, FVector &V)
{
    V.X += Other.X;
    V.Y += Other.Y;
    V.Z += Other.Z;
    return V;
}

inline FVector &ScaleBy(FVector &V, FLOAT Scale)
{
    V.X *= Scale;
    V.Y *= Scale;
    V.Z *= Scale;
    return V;
}

FQuat RotatorToQuat(const FRotator &Rotation);              // 0x52df0
FQuat FMatrixToQuat(const FMatrix &Matrix);                 // 0x530c0
FQuat SlerpQuat(const FQuat &From, const FQuat &To, FLOAT Fraction); // 0x4fa70
void AlignFQuatWith(FQuat &Quat, const FQuat &Other);       // 0x4f9c0
void FQuaternionCoords(const FQuat &Quat, const FVector &Origin, FCoords &Out); // 0xb2c30
void appMemcpy(void *Dest, const void *Src, INT Count);     // 0x40a0
// 0xb8540
void ComposeBonePose(USkeletalMesh *Mesh, FCoords *OutCoords, INT BoneIndex,
                     TArray<FQuat> *Orientations, TArray<FVector> &Positions, MotionChunk *Chunk,
                     MeshAnimLinkup *Linkup, FLOAT Time, USkeletalMeshInstance *Instance);

// FAKEMATCH: the original is a pair of timer macros that leave no code in this build. The shipped
// editor's copy reads the clock at these places. How this build compiled them out is not
// established; the dead statements stand for it, and the bytes need them.
inline void StartCount(DWORD &Timer) { Timer -= appCycles(); }
inline void StopCount(DWORD &Timer) { Timer += appCycles() - 12; }
#define StartTimer(Timer) { if (0) StartCount(Timer); }
#define StopTimer(Timer) { if (0) StopCount(Timer); }

// FAKEMATCH: the original is a warning that the shipped editor's copy prints, with this text.
void LogWarning(const TCHAR *Format, UObject *Object);
#define WarnUnless(Expression, Format, Object) \
    { if (0) { if (!(Expression)) LogWarning(Format, Object); } }

inline FLOAT Clamp(FLOAT Value, FLOAT Low, FLOAT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

// Where one channel puts one bone: 0x28 bytes. The names of this and the next structure are
// invented.
struct FBonePose {
    FQuat Orientation;
    FVector Position;
    INT Bone;
    INT Channel;
    INT unk_24;
};

// Where a channel puts its start bone in mesh space: 0x40 bytes.
struct FGlobalBonePose {
    FCoords Coords;
    INT Bone;
    INT Channel;
    UBOOL bTweening;
    FLOAT Alpha;
};

inline USkeletalMesh *CastSkeletalMesh(UObject *Object)
{
    return Object && Object->IsA(&USkeletalMesh::PrivateStaticClass) ? (USkeletalMesh *)Object : 0;
}

// USkeletalMeshInstance::ValidateAnimChannel (0xb5910): makes room for a channel.
inline UBOOL USkeletalMeshInstance::ValidateAnimChannel(INT Channel)
{
    if (Channel > 256 || Channel < 0)
        return 0;
    if (Channel >= CountOf(Channels)) {
        while (Channel >= CountOf(Channels))
            Channels.AddZeroed();
        Channels.Shrink();
    }
    return 1;
}

// USkeletalMeshInstance::GetFrame (0xba4f0): brings the channels, the bone poses and the mesh
// space coordinates of the instance up to date for this frame.
void USkeletalMeshInstance::GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, void *Vertices,
                                     INT Stride, INT &VertexCount, EGetFrameTask Task)
{
    StartTimer(GFrameCycles);
    ValidateAnimChannel(0);
    AActor *AnimOwner = Owner;
    if (Owner->bAnimByOwner && Owner->Owner)
        AnimOwner = Owner->Owner;
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    USkeletalMesh *OwnerMesh = CastSkeletalMesh(AnimOwner->Mesh);
    if (!OwnerMesh)
        OwnerMesh = Mesh;
    USkeletalMeshInstance *OwnerInstance
        = (USkeletalMeshInstance *)OwnerMesh->MeshGetInstance(AnimOwner);
    UBOOL bByOwner = AnimOwner != Owner;
    FLOAT Frame = CountOf(OwnerInstance->Channels) ? OwnerInstance->Channels(0).AnimFrame : -1.f;
    UBOOL bCurrent = OwnerInstance->LastFrame == GFrameCounter
        && OwnerInstance->LastFrameTime == Frame;
    if (bByOwner && !bCurrent)
        GetFrame(AnimOwner, SceneNode, Vertices, Stride, VertexCount, Task);
    UBOOL bRootOnly = Task == GetFrame_RootMotion;
    if (!bRootOnly) {
        LastFrameTime = Frame;
        LastFrame = GFrameCounter;
    }

    if (!CountOf(CachedOrientations)) {
        bCurrent = 0;
        CachedOrientations.Empty(0);
        CachedPositions.Empty(0);
        CachedOrientations.Add(CountOf(Mesh->RefSkeleton));
        CachedPositions.Add(CountOf(Mesh->RefSkeleton));
        for (INT i = 0; i < CountOf(Channels); i++)
            Channels(i).CachedAnimFrame = 0.f;
    }
    if (CountOf(CachedCoords) != CountOf(Mesh->RefSkeleton)) {
        bCurrent = 0;
        CachedCoords.Empty(CountOf(Mesh->RefSkeleton));
        CachedCoords.Add(CountOf(Mesh->RefSkeleton));
    }
    if (CountOf(SpaceBases) != CountOf(Mesh->RefSkeleton)) {
        SpaceBases.Empty(CountOf(Mesh->RefSkeleton));
        SpaceBases.Add(CountOf(Mesh->RefSkeleton));
    }

    FScale MeshScale(Mesh->Scale * Owner->DrawScale * Owner->DrawScale3D, 0.f, SHEER_None);
    FRotator Rotation = Owner->Rotation;
    if (unk_74) {
        MeshCoords = GMath.UnitCoords * Owner->Location * Rotation * MeshScale;
    } else {
        MeshCoords = GMath.UnitCoords * (Owner->Location + Owner->PrePivot) * Rotation
                   * Mesh->RotOrigin * MeshScale;
        AddOnto(Mesh->Origin, MeshCoords.Origin);
    }

    if (Mesh->InverseReferencePose.Num() == 0) {
        bCurrent = 0;
        TArray<FCoords> Bones;
        Bones.Add(CountOf(Mesh->RefSkeleton));
        Mesh->InverseReferencePose.Add(CountOf(Mesh->RefSkeleton));
        for (INT i = 0; i < CountOf(Mesh->RefSkeleton); i++) {
            FQuaternionCoords(Mesh->RefSkeleton(i).BonePos.Orientation,
                              Mesh->RefSkeleton(i).BonePos.Position, Bones(i));
            if (i > 0) {
                INT Parent = Mesh->RefSkeleton(i).ParentIndex;
                Bones(i) = Bones(i).ApplyPivot(Bones(Parent));
            }
            Mesh->InverseReferencePose(i) = Bones(i).GetInverse();
        }
    }

    if (bByOwner && CountOf(OwnerInstance->CachedCoords)) {
        WarnUnless(OwnerMesh, L"No OWNERMESH for mesh%s! ", Mesh);
        if (CountOf(AnimLinkups) != 1 || AnimLinkups(0).RefMesh != OwnerMesh) {
            for (INT i = 0; i < CountOf(AnimLinkups); i++)
                AnimLinkups(i).BoneLinks.Empty(0);
            AnimLinkups.Empty(0);
            AnimLinkups.AddZeroed();
            AnimLinkups(0).RefMesh = OwnerMesh;
            AnimLinkups(0).Anim = 0;
            AnimLinkups(0).Build(Mesh, OwnerMesh);
        }
        if (CountOf(AnimLinkups)) {
            for (INT i = 0; i < CountOf(Mesh->RefSkeleton); i++) {
                if (CountOf(AnimLinkups(0).BoneLinks) > i && AnimLinkups(0).BoneLinks(i) >= 0
                    && CountOf(OwnerInstance->CachedCoords) > AnimLinkups(0).BoneLinks(i))
                    CachedCoords(i) = OwnerInstance->CachedCoords(AnimLinkups(0).BoneLinks(i));
                else
                    CachedCoords(i) = GMath.UnitCoords;
            }
            return;
        }
    }

    LinkupsChanged();
    if (bCurrent)
        return;
    CurrentSkelAnim(0);

    {
    TArray<FBonePose> Poses;
    TArray<FGlobalBonePose> GlobalPoses;
    TArray<BYTE> BoneState;
    BoneState.Empty(0);
    BoneState.AddZeroed(CountOf(Mesh->RefSkeleton));
    INT GlobalChannel = -1;
    TArray<FQuat> Orientations;
    TArray<FVector> Positions;

    if (CountOf(Channels) && !bRootOnly) {
        TArray<INT> BoneActive;
        BoneActive.Empty(0);
        BoneActive.Add(CountOf(Mesh->RefSkeleton));
        for (INT Channel = 0; Channel < CountOf(Channels); Channel++) {
            MeshAnimChannel &Chan = Channels(Channel);
            FCoords GlobalCoords = GMath.UnitCoords;
            FLOAT Alpha = Channel == 0 ? 1.f : Chan.CurrentAlpha;
            if (Chan.MeshAnimIndex > -1 && CountOf(AnimLinkups)
                && CountOf(AnimLinkups(Chan.MeshAnimIndex).BoneLinks) && Alpha > 0.f) {
                MeshAnimLinkup &Linkup = AnimLinkups(Chan.MeshAnimIndex);
                UMeshAnimation *Anim = Linkup.Anim;
                UBOOL bTweening = Chan.AnimFrame < 0.f && unk_16c && !Chan.bMirror;
                MotionChunk *Motion = Anim ? Anim->GetMovement(Chan.AnimSequence) : 0;
                FMeshAnimSeq *Sequence = Anim ? Anim->GetAnimSeq(Chan.AnimSequence) : 0;
                FLOAT Time = 0.f;
                if (Sequence) {
                    if (!Chan.bAnimBackwards) {
                        Time = Clamp(Chan.AnimFrame, 0.f, 1.f) * Motion->TrackTime;
                    } else {
                        Time = (1.f - Clamp(Chan.AnimFrame, 0.f, 1.f)) * Motion->TrackTime;
                        if (!Chan.bAnimLoop) {
                            Time -= 1.f;
                            if (Time < 0.f)
                                Time = 0.f;
                        }
                    }
                }
                if (Chan.MeshAnimIndex != -1 && (Motion || bTweening)) {
                    if (!bTweening) {
                        if (Motion->IsReady()) {
                            for (INT i = 0; i < CountOf(Mesh->RefSkeleton); i++) {
                                if (Chan.StartBoneIndex == i)
                                    BoneActive(i) = 1;
                                else
                                    BoneActive(i)
                                        = i && BoneActive(Mesh->RefSkeleton(i).ParentIndex) == 1;
                                if (BoneActive(i) && Linkup.BoneLinks(i) >= 0) {
                                    if (!Chan.bGlobalPoseCurrent) {
                                        INT Index = Poses.Add();
                                        Poses(Index).unk_24 = 0;
                                        Motion->SampleTrack(Linkup.BoneLinks(i), Time,
                                                            Poses(Index).Orientation,
                                                            Poses(Index).Position, this, 0,
                                                            Chan.bAnimBackwards, Chan.bAnimLoop);
                                        Poses(Index).Channel = Channel;
                                        Poses(Index).Bone = i;
                                    } else {
                                        if (GlobalChannel != Channel) {
                                            ComposeBonePose(Mesh, &GlobalCoords,
                                                            Chan.StartBoneIndex, &Orientations,
                                                            Positions, Motion, &Linkup, Time, this);
                                            GlobalChannel = Channel;
                                        }
                                        if (i > 0 && Chan.StartBoneIndex == i) {
                                            INT Index = GlobalPoses.Add();
                                            GlobalPoses(Index).Coords = GlobalCoords;
                                            GlobalPoses(Index).Channel = Channel;
                                            GlobalPoses(Index).Bone = i;
                                            GlobalPoses(Index).bTweening = 0;
                                            GlobalPoses(Index).Alpha = Alpha;
                                        } else {
                                            INT Index = Poses.Add();
                                            Poses(Index).unk_24 = 0;
                                            Poses(Index).Orientation
                                                = Orientations(Linkup.BoneLinks(i));
                                            Poses(Index).Position = Positions(Linkup.BoneLinks(i));
                                            Poses(Index).Channel = Channel;
                                            Poses(Index).Bone = i;
                                        }
                                    }
                                }
                            }
                        }
                    } else if (!Sequence) {
                        if (unk_16c) {
                            for (INT i = 0; i < CountOf(Mesh->RefSkeleton); i++)
                                BoneState(i) = 2;
                        }
                    } else {
                        FLOAT Fraction = 1.f - Chan.AnimFrame / Chan.CachedAnimFrame;
                        FLOAT FirstFrame = -1.f / Sequence->NumFrames;
                        if (Chan.CachedSequence == Chan.AnimSequence && !(Fraction < 0.f)
                            && !(Fraction > 1.f)) {
                            Chan.CachedAnimFrame = Chan.AnimFrame;
                            Chan.TweenProgress += (1.f - Chan.TweenProgress) * Fraction;
                        } else {
                            Chan.CachedAnimFrame = FirstFrame;
                            Fraction = 0.f;
                            Chan.CachedSequence = Chan.AnimSequence;
                            Chan.TweenProgress = 0.f;
                        }
                        for (INT i = 0; i < CountOf(Mesh->RefSkeleton); i++) {
                            if (Chan.StartBoneIndex == i)
                                BoneActive(i) = 1;
                            else
                                BoneActive(i)
                                    = i && BoneActive(Mesh->RefSkeleton(i).ParentIndex) == 1;
                            if (BoneActive(i) && Linkup.BoneLinks(i) >= 0) {
                                if (Chan.bGlobalPoseCurrent && Chan.StartBoneIndex == i && i) {
                                    if (GlobalChannel != Channel) {
                                        ComposeBonePose(Mesh, &GlobalCoords, Chan.StartBoneIndex,
                                                        &Orientations, Positions, Motion, &Linkup,
                                                        0.f, this);
                                        GlobalChannel = Channel;
                                    }
                                    INT Index = GlobalPoses.Add();
                                    GlobalPoses(Index).Coords = GlobalCoords;
                                    GlobalPoses(Index).Channel = Channel;
                                    GlobalPoses(Index).Bone = i;
                                    GlobalPoses(Index).bTweening = 1;
                                    GlobalPoses(Index).Alpha = Chan.TweenProgress;
                                } else {
                                    FQuat Orientation;
                                    FVector Position;
                                    INT Track = Linkup.BoneLinks(i);
                                    if (!Chan.bAnimBackwards) {
                                        Motion->GetPositionKey(Track, 0, Position);
                                        Motion->GetOrientationKey(Track, 0, Orientation);
                                    } else {
                                        Motion->GetPositionKey(Track, -1, Position);
                                        Motion->GetOrientationKey(Track, -1, Orientation);
                                    }
                                    FVector OldPosition;
                                    FQuat OldOrientation;
                                    OldPosition = CachedPositions(i);
                                    OldOrientation = CachedOrientations(i);
                                    AlignFQuatWith(Orientation, OldOrientation);
                                    FQuat Blended
                                        = SlerpQuat(OldOrientation, Orientation, Fraction);
                                    Blended.Normalize();
                                    FVector Moved
                                        = (Position - OldPosition) * Fraction + OldPosition;
                                    INT Index = Poses.Add();
                                    Poses(Index).Orientation = Blended;
                                    Poses(Index).Position = Moved;
                                    Poses(Index).Channel = Channel;
                                    Poses(Index).Bone = i;
                                }
                            }
                        }
                    }
                }
            }
        }
        BoneActive.Empty(0);
    }

    FBonePose *Next = &Poses(0);
    for (INT i = 0; i < CountOf(Poses); i++) {
        FBonePose *Pose = Next++;
        INT Channel = Pose->Channel;
        MeshAnimChannel &Chan = Channels(Channel);
        if (Chan.bMirror) {
            TArray<INT> &MirrorBones = ((APawn *)GetActor())->MirrorBones;
            if (CountOf(MirrorBones)) {
                USkeletalMesh *ActorMesh = (USkeletalMesh *)GetMesh();
                TArray<FCoords> Bones;
                Bones.Add(CountOf(ActorMesh->RefSkeleton));
                FBonePose *P = Pose;
                for (INT j = i; P->Channel == Channel && j < CountOf(Poses); P++, j++) {
                    Bones(P->Bone) = FQuatCoords(P->Orientation);
                    Bones(P->Bone).Origin = P->Position;
                }
                for (INT j = 1; j < CountOf(Bones); j++) {
                    INT Parent = ActorMesh->RefSkeleton(j).ParentIndex;
                    if (Parent >= 0)
                        Bones(j) = Bones(j).ApplyPivot(Bones(Parent));
                }
                TArray<FCoords> Mirrored;
                Mirrored.Empty(CountOf(Bones));
                appMemcpy(&Mirrored(0), &Bones(0), CountOf(Bones) * sizeof(FCoords));
                for (INT j = 0; j < CountOf(Bones); j++) {
                    check((j >= 0) && (j < CountOf(MirrorBones)));
                    if (MirrorBones(j) != -1) {
                        INT Source = MirrorBones(j);
                        FVector Origin = Bones(Source).Origin;
                        Origin.X = -Origin.X;
                        FCoords Inverted = Bones(Source).Inverse();
                        Inverted.XAxis.X = -Inverted.XAxis.X;
                        Inverted.YAxis.X = -Inverted.YAxis.X;
                        Inverted.ZAxis.X = -Inverted.ZAxis.X;
                        Inverted.ZAxis = -Inverted.ZAxis;
                        Mirrored(j) = Inverted.Inverse();
                        Mirrored(j).Origin = Origin;
                    }
                }
                for (INT j = CountOf(Bones) - 1; j > 0; j--) {
                    check((j >= 0) && (j < CountOf(MirrorBones)));
                    if (MirrorBones(j) != -1) {
                        INT Parent = ActorMesh->RefSkeleton(j).ParentIndex;
                        if (Parent >= 0)
                            Mirrored(j) = Mirrored(j).PivotInverse(Mirrored(Parent));
                    }
                }
                while (i < CountOf(Poses) && Pose->Channel == Channel) {
                    INT s = Pose->Bone;
                    check((s >= 0) && (s < CountOf(MirrorBones)));
                    if (MirrorBones(s) != -1) {
                        FQuat Orientation = FMatrixToQuat(Mirrored(s).Matrix());
                        AlignFQuatWith(Orientation, Pose->Orientation);
                        Pose->Orientation = Orientation;
                        Pose->Position = Mirrored(s).Origin;
                    }
                    Pose++;
                    i++;
                }
                Next = Pose;
                Mirrored.Empty(0);
                Bones.Empty(0);
            }
        } else {
            while (i < CountOf(Poses) && Pose->Channel == Channel) {
                Pose++;
                i++;
            }
            Next = Pose;
        }
    }

    Next = &Poses(0);
    for (INT i = 0; i < CountOf(Poses); i++) {
        FBonePose *Pose = Next++;
        INT Channel = Pose->Channel;
        MeshAnimChannel &Chan = Channels(Channel);
        if (Chan.bMirror) {
            INT NumLinks = Chan.MeshAnimIndex > -1 && CountOf(AnimLinkups)
                ? CountOf(AnimLinkups(Chan.MeshAnimIndex).BoneLinks) : 0;
            FLOAT Alpha = Channel == 0 ? 1.f : Chan.CurrentAlpha;
            if (NumLinks && Alpha > 0.f) {
                MeshAnimLinkup &Linkup = AnimLinkups(Chan.MeshAnimIndex);
                UMeshAnimation *Anim = Linkup.Anim;
                UBOOL bTweening = Chan.AnimFrame < 0.f && unk_16c;
                MotionChunk *Motion = Anim ? Anim->GetMovement(Chan.AnimSequence) : 0;
                FMeshAnimSeq *Sequence = Anim ? Anim->GetAnimSeq(Chan.AnimSequence) : 0;
                if (Chan.MeshAnimIndex != -1 && (Motion || bTweening)) {
                    if (bTweening && Sequence) {
                        FLOAT Fraction = 1.f - Chan.AnimFrame / Chan.CachedAnimFrame;
                        FLOAT FirstFrame = -1.f / Sequence->NumFrames;
                        if (Chan.CachedSequence == Chan.AnimSequence && !(Fraction < 0.f)
                            && !(Fraction > 1.f)) {
                            Chan.CachedAnimFrame = Chan.AnimFrame;
                            Chan.TweenProgress += (1.f - Chan.TweenProgress) * Fraction;
                        } else {
                            Chan.CachedAnimFrame = FirstFrame;
                            Fraction = 0.f;
                            Chan.CachedSequence = Chan.AnimSequence;
                            Chan.TweenProgress = 0.f;
                        }
                        while (i < CountOf(Poses) && Pose->Channel == Channel) {
                            INT Bone = Pose->Bone;
                            if (Linkup.BoneLinks(Bone) >= 0
                                && (!Chan.bGlobalPoseCurrent || Chan.StartBoneIndex != Bone
                                    || !Bone)) {
                                FVector OldPosition;
                                FQuat OldOrientation;
                                OldPosition = CachedPositions(Bone);
                                OldOrientation = CachedOrientations(Bone);
                                AlignFQuatWith(Pose->Orientation, OldOrientation);
                                FQuat Blended
                                    = SlerpQuat(OldOrientation, Pose->Orientation, Fraction);
                                Blended.Normalize();
                                FVector Delta = Pose->Position - OldPosition;
                                Pose->Orientation = Blended;
                                Pose->Position = Delta * Fraction + OldPosition;
                            }
                            Pose++;
                            i++;
                        }
                        Next = Pose;
                    }
                }
            }
        }
    }

    Next = &Poses(0);
    for (INT i = 0; i < CountOf(Poses); i++) {
        FBonePose *Pose = Next++;
        INT Bone = Pose->Bone;
        INT Channel = Pose->Channel;
        if (Channel == 0) {
            CachedOrientations(Bone) = Pose->Orientation;
            CachedPositions(Bone) = Pose->Position;
            BoneState(Bone) = 1;
        } else {
            MeshAnimChannel &Chan = Channels(Channel);
            FLOAT Alpha = Chan.CurrentAlpha;
            if (Chan.CurrentInTime > 0.f) {
                if (Chan.AnimFrame < 0.f)
                    Alpha = 0.f;
                else if (Chan.AnimFrame < Chan.CurrentInTime)
                    Alpha = Alpha * (Chan.AnimFrame / Chan.CurrentInTime);
            }
            if (Alpha < 1.f && !BoneState(Bone)) {
                // FAKEMATCH: the original is RefSkeleton(Bone); see TArray::Item.
                CachedOrientations(Bone) = Item(Mesh->RefSkeleton, Bone).BonePos.Orientation;
                CachedPositions(Bone) = Item(Mesh->RefSkeleton, Bone).BonePos.Position;
                BoneState(Bone) = 1;
            }
            if (Alpha != 0.f) {
                if (Alpha >= 1.f) {
                    CachedOrientations(Bone) = Pose->Orientation;
                    CachedPositions(Bone) = Pose->Position;
                    BoneState(Bone) = 1;
                } else {
                    FQuat OldOrientation = CachedOrientations(Bone);
                    FQuat Orientation = Pose->Orientation;
                    AlignFQuatWith(Orientation, OldOrientation);
                    FQuat Blended = SlerpQuat(OldOrientation, Orientation, Alpha);
                    Blended.Normalize();
                    CachedOrientations(Bone) = Blended;
                    FVector OldPosition = CachedPositions(Bone);
                    FVector Position = Pose->Position;
                    CachedPositions(Bone) = OldPosition + (Position - OldPosition) * Alpha;
                }
            }
        }
    }
    Poses.Empty(0);

    if (bRootOnly) {
        FCoords RootCoords = FQuatCoords(CachedOrientations(0));
        RootCoords.Origin = CachedPositions(0);
        FCoords WorldCoords = RootCoords * MeshToWorld;
        unk_250 = RootCoords;
        unk_280 = WorldCoords;
        RootLocation = WorldCoords.Origin;
        RootRotation = WorldCoords.OrthoRotation();
        bRootDirty = 0;
        StopTimer(GFrameCycles);
        return;
    }

    for (INT i = 0; i < CountOf(Mesh->RefSkeleton); i++) {
        if (!BoneState(i)) {
            CachedOrientations(i) = Mesh->RefSkeleton(i).BonePos.Orientation;
            CachedPositions(i) = Mesh->RefSkeleton(i).BonePos.Position;
        }
        FQuaternionCoords(CachedOrientations(i), CachedPositions(i), CachedCoords(i));
        if (i == 0 && (INT)bLockRoot > 0) {
            FCoords &Root = CachedCoords(0);
            FVector Position = Root.Origin;
            MeshAnimChannel &Chan = Channels(0);
            UMeshAnimation *Anim = AnimLinkups(Chan.MeshAnimIndex).Anim;
            MotionChunk *Motion = Anim ? Anim->GetMovement(Chan.AnimSequence) : 0;
            if (Motion) {
                if (Chan.bAnimBackwards) {
                    if (bLockRoot & 2) {
                        INT Yaw = unk_2b0.OrthoRotation().Yaw;
                        FRotator Delta(0, unk_250.OrthoRotation().Yaw - Yaw, 0);
                        FCoords Turn = GMath.UnitCoords / Delta;
                        Turn = GMath.UnitCoords * Turn;
                        Turn.Origin = GMath_Zero;
                        Root = Turn * Root.Transpose();
                        Root.Origin = (Position - unk_250.Origin).TransformPointBy(Turn);
                        CachedOrientations(0) = RotatorToQuat(Root.OrthoRotation());
                        FQuat Turned = RotatorToQuat(Root.OrthoRotation());
                        CachedOrientations(0).X = -Turned.Z;
                        CachedOrientations(0).Y = -Turned.X;
                        CachedOrientations(0).Z = Turned.Y;
                        CachedOrientations(0).W = -Turned.W;
                    } else {
                        Root.Origin = Position + unk_1f0.Origin * 2.f - unk_2b0.Origin
                            - unk_250.Origin;
                    }
                    if (bLockRoot & 4)
                        Root.Origin.Z = Position.Z + unk_1f0.Origin.Z * 2.f
                            - unk_2b0.Origin.Z - unk_250.Origin.Z;
                } else {
                    if (bLockRoot & 2) {
                        INT Yaw = unk_1f0.OrthoRotation().Yaw;
                        FRotator Delta(0, unk_250.OrthoRotation().Yaw - Yaw, 0);
                        if (Motion->RootTrack.KeyPos.ArrayNum == 0) {
                            if (Chan.bMirror)
                                Delta.Yaw = -Delta.Yaw;
                        } else if (!Chan.bMirror) {
                            Delta.Yaw = -Delta.Yaw;
                        }
                        FCoords Turn = GMath.UnitCoords / Delta;
                        Turn = GMath.UnitCoords * Turn;
                        Turn.Origin = GMath_Zero;
                        Root = Turn * Root.Transpose();
                        Root.Origin = (Position + unk_1f0.Origin - unk_250.Origin)
                                          .TransformPointBy(Turn);
                        CachedOrientations(0) = RotatorToQuat(Root.OrthoRotation());
                        FQuat Turned = RotatorToQuat(Root.OrthoRotation());
                        CachedOrientations(0).X = -Turned.Z;
                        CachedOrientations(0).Y = -Turned.X;
                        CachedOrientations(0).Z = Turned.Y;
                        CachedOrientations(0).W = -Turned.W;
                    } else {
                        Root.Origin = Position + unk_1f0.Origin - unk_250.Origin;
                    }
                    if (bLockRoot & 4)
                        Root.Origin.Z = Position.Z + unk_1f0.Origin.Z - unk_250.Origin.Z;
                }
                CachedPositions(i) = Root.Origin;
            }
        }
    }
    unk_16c = 1;

    for (INT i = 0; i < CountOf(Scalers); i++) {
        INT Bone = Scalers(i).Bone;
        if (Bone >= 0) {
            FLOAT Scale = Scalers(i).ScaleUniform;
            if (CountOf(CachedCoords) > Bone) {
                ScaleBy(CachedCoords(Bone).XAxis, Scale);
                ScaleBy(CachedCoords(Bone).YAxis, Scale);
                ScaleBy(CachedCoords(Bone).ZAxis, Scale);
            }
        }
    }

    for (INT i = 0; i < CountOf(BoneAdjustments); i++) {
        INT Bone = BoneAdjustments(i).BoneIndex;
        if (Bone >= 0 && CountOf(CachedCoords) > Bone) {
            if (BoneAdjustments(i).RotationAlpha > 0.f
                || (BoneAdjustments(i).bRotationFading
                    && BoneAdjustments(i).RotationAlpha == 0.f)) {
                FCoords Turn = GMath.UnitCoords
                    / (BoneAdjustments(i).Turn * BoneAdjustments(i).RotationAlpha);
                Turn = GMath.UnitCoords * Turn;
                FVector Origin = CachedCoords(Bone).Origin;
                CachedCoords(Bone) = Turn * CachedCoords(Bone).Transpose();
                CachedCoords(Bone).Origin = Origin;
                // FAKEMATCH: the original reads the record one way throughout, most likely as
                // BoneAdjustments(i). Which reads go through Control, and the Control nobody
                // reads below, only set the order of the compiler's symbols.
                if (BoneAdjustments(i).bRotationFading) {
                    FBoneControl &Control = BoneAdjustments(i);
                    if (Control.RotationAlpha == 1.f)
                        Control.bRotationFading = 0;
                    else
                        Control.RotationAlpha = Min(1.f, Control.RotationFadeIn * LastDeltaSeconds
                                                             + BoneAdjustments(i).RotationAlpha);
                } else {
                    FBoneControl &Control = BoneAdjustments(i);
                    BoneAdjustments(i).RotationAlpha
                        = Max(0.f, BoneAdjustments(i).RotationAlpha
                                       - BoneAdjustments(i).RotationFadeOut * LastDeltaSeconds);
                }
            }
            if (BoneAdjustments(i).TranslationAlpha > 0.f) {
                CachedCoords(Bone).Origin += BoneAdjustments(i).Trans
                    * BoneAdjustments(i).TranslationAlpha;
                // FAKEMATCH: the original has no Control here either; see above.
                FBoneControl &Control = BoneAdjustments(i);
                if (Control.bTranslationFading) {
                    if (BoneAdjustments(i).TranslationAlpha == 1.f)
                        BoneAdjustments(i).bTranslationFading = 0;
                    else
                        BoneAdjustments(i).TranslationAlpha
                            = Min(1.f, BoneAdjustments(i).TranslationFadeIn * LastDeltaSeconds
                                           + BoneAdjustments(i).TranslationAlpha);
                } else {
                    BoneAdjustments(i).TranslationAlpha
                        = Max(0.f, BoneAdjustments(i).TranslationAlpha
                                       - BoneAdjustments(i).TranslationFadeOut * LastDeltaSeconds);
                }
            }
        }
    }

    FCoords WorldToMesh = MeshCoords.Transpose();
    unk_338 = Cross(GUnitVectors.UnitZ, unk_32c).TransformVectorBy(WorldToMesh);
    unk_344 = unk_32c.TransformVectorBy(WorldToMesh);

    for (INT i = 1; i < CountOf(CachedCoords) && i < CountOf(Mesh->RefSkeleton); i++) {
        INT Parent = Mesh->RefSkeleton(i).ParentIndex;
        CachedCoords(i) = CachedCoords(i).ApplyPivot(CachedCoords(Parent));
        for (INT j = 0; j < CountOf(GlobalPoses); j++) {
            if (GlobalPoses(j).Bone == i) {
                MeshAnimChannel &Chan = Channels(GlobalPoses(j).Channel);
                FLOAT Alpha;
                if (!GlobalPoses(j).bTweening) {
                    Alpha = Chan.CurrentAlpha;
                    if (Chan.CurrentInTime > 0.f) {
                        if (Chan.AnimFrame < 0.f)
                            Alpha = 0.f;
                        else if (Chan.AnimFrame < Chan.CurrentInTime)
                            Alpha = Alpha * (Chan.AnimFrame / Chan.CurrentInTime);
                    }
                } else {
                    FLOAT ChannelAlpha = Chan.CurrentAlpha;
                    if (Chan.CurrentInTime > 0.f) {
                        if (Chan.AnimFrame < 0.f)
                            ChannelAlpha = 0.f;
                        else if (Chan.AnimFrame < Chan.CurrentInTime)
                            ChannelAlpha = ChannelAlpha * (Chan.AnimFrame / Chan.CurrentInTime);
                    }
                    Alpha = ChannelAlpha * GlobalPoses(j).Alpha;
                }
                if (Alpha > 0.f) {
                    FQuat Orientation, OldOrientation;
                    Orientation = FQuat(GlobalPoses(j).Coords);
                    OldOrientation = FQuat(CachedCoords(i));
                    AlignFQuatWith(Orientation, OldOrientation);
                    FQuat Blended = SlerpQuat(OldOrientation, Orientation, Alpha);
                    Blended.Normalize();
                    FCoords Posed = FQuatCoords(Blended);
                    Posed.Origin = CachedCoords(i).Origin;
                    CachedCoords(i) = Posed;
                    FCoords Local = LocalBone(CachedCoords(i),
                                              CachedCoords(Mesh->RefSkeleton(i).ParentIndex));
                    CachedOrientations(i) = FQuat(Local);
                    CachedOrientations(i).Normalize();
                }
            }
        }
        ApplyBoneRotations(i);
        for (INT j = 0; j < CountOf(BoneDirections); j++) {
            if (BoneDirections(j).BoneIndex == i) {
                if (BoneDirections(j).RotationAlpha > 0.f) {
                    FRotator Turned = BoneDirections(j).Turn;
                    FCoords Turn = GMath.UnitCoords / (Turned * BoneDirections(j).RotationAlpha);
                    Turn.XAxis.Normalize();
                    Turn.YAxis.Normalize();
                    Turn.ZAxis.Normalize();
                    if (!BoneDirections(j).Space)
                        Turn = Turn * CachedCoords(i).Transpose();
                    else
                        Turn = MeshCoords.Transpose() * Turn;
                    Turn.Origin = CachedCoords(i).Origin;
                    CachedCoords(i) = Turn;
                }
                if (BoneDirections(j).TranslationAlpha > 0.f) {
                    FVector Offset = BoneDirections(j).Trans;
                    FCoords Inverse = MeshCoords.Inverse();
                    Offset = Offset.TransformVectorBy(Inverse);
                    AddTo(CachedCoords(i).Origin, Offset * BoneDirections(j).TranslationAlpha);
                }
            }
        }
        SpaceBases(i) = CachedCoords(i);
    }
    SpaceBases(0) = CachedCoords(0);
    }
    StopTimer(GFrameCycles);
}
