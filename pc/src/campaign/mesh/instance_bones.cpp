// instance_bones.cpp -- what scripts and pawns ask of single bones of a USkeletalMeshInstance
#include "skeletal_mesh.h"
#include "../math/app_math.h"

// USkeletalMeshInstance::SetBoneLocation: moves a bone. The name comes from the native that calls it.
UBOOL USkeletalMeshInstance::SetBoneLocation(FName BoneName, FVector BoneTrans, FLOAT FadeIn, FLOAT FadeOut, FLOAT Alpha)
{
    if (BoneAdjustments.Num() >= 256)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex >= 0) {
        INT Control = INDEX_NONE;
        for (INT i = 0; i < BoneAdjustments.Num(); ++i) {
            if (BoneAdjustments(i).BoneName == BoneName) {
                Control = i;
                break;
            }
        }
        if (Control < 0) {
            Control = BoneAdjustments.Num();
            BoneAdjustments.Add();
            BoneAdjustments(Control).BoneName = BoneName;
            BoneAdjustments(Control).RotationAlpha = 0;
            BoneAdjustments(Control).BoneIndex = BoneIndex;
            BoneAdjustments(Control).bRotationFading = 0;
        }
        BoneAdjustments(Control).TranslationAlpha = Alpha;
        BoneAdjustments(Control).TranslationFadeOut = FadeOut;
        BoneAdjustments(Control).TranslationFadeIn = FadeIn;
        BoneAdjustments(Control).bTranslationFading = BoneAdjustments(Control).TranslationFadeIn > 0.0f;
        BoneAdjustments(Control).Trans = BoneTrans;
        return 1;
    }
    return 0;
}

// USkeletalMeshInstance::LockBone: holds a bone where it is now. The name comes from the native that calls it.
UBOOL USkeletalMeshInstance::LockBone(FName BoneName, INT Space, FLOAT FadeIn, FLOAT FadeOut, FLOAT Alpha)
{
    if (BoneDirections.Num() >= 256)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneCoords.Num() > BoneIndex && BoneIndex >= 0) {
        INT Control = INDEX_NONE;
        for (INT i = 0; i < BoneDirections.Num(); ++i) {
            if (BoneDirections(i).BoneName == BoneName) {
                Control = i;
                break;
            }
        }
        if (Control < 0) {
            Control = BoneDirections.Num();
            BoneDirections.Add();
            BoneDirections(Control).BoneName = BoneName;
            BoneDirections(Control).TranslationAlpha = 0;
            BoneDirections(Control).BoneIndex = BoneIndex;
        }
        BoneDirections(Control).Space = 4;
        BoneDirections(Control).RotationAlpha = Alpha;
        BoneDirections(Control).TranslationAlpha = Alpha;
        BoneDirections(Control).LockedCoords = BoneCoords(BoneIndex);
        BoneDirections(Control).LockedMeshCoords = RootCoords;
        return 1;
    }
    return 0;
}

// USkeletalMeshInstance::IsBoneSettled: whether no script turns the bone any more. The name is invented.
UBOOL USkeletalMeshInstance::IsBoneSettled(FName BoneName)
{
    if (BoneAdjustments.Num() >= 256)
        return 1;
    if (MatchRefBone(BoneName) >= 0) {
        for (INT i = 0; i < BoneAdjustments.Num(); ++i) {
            if (BoneAdjustments(i).BoneName == BoneName) {
                if (BoneAdjustments(i).RotationAlpha > 0.f
                    || (BoneAdjustments(i).bRotationFading && BoneAdjustments(i).RotationAlpha == 0.f))
                    return 0;
                else
                    return 1;
            }
        }
        return 1;
    }
    return 1;
}

// USkeletalMeshInstance::ApplyTagAnim: adds the turn and the shift of a tag animation to the place of a tag. The name is
// invented.
void USkeletalMeshInstance::ApplyTagAnim(FName Tag, FCoords &Coords)
{
    for (INT i = 0; i < TagAnims.Num(); i++) {
        FTagAnim &Anim = TagAnims(i);
        if (Anim.Tag == Tag) {
            FCoords Turned = GMath.UnitCoords / Anim.Turn;
            Turned = GMath.UnitCoords * Turned;
            FVector Origin = Coords.Origin;
            Coords = Turned * Coords.Transpose();
            Coords.Origin = Origin;
            const FVector &Trans = Anim.Trans;
            Coords.Origin += Trans;
            return;
        }
    }
}

// USkeletalMeshInstance::UpdateTagAnims: moves the tag animations on. The name is invented.
void USkeletalMeshInstance::UpdateTagAnims(FLOAT DeltaTime)
{
    for (INT i = 0; i < TagAnims.Num(); i++) {
        FTagAnim &Anim = TagAnims(i);
        Anim.Elapsed += DeltaTime;
        if (Anim.Elapsed >= Anim.Duration) {
            Anim.StartAlpha = Anim.TargetAlpha;
            Anim.Alpha = Anim.TargetAlpha;
            Anim.Duration = 0;
            Anim.Elapsed = 0;
        } else {
            Anim.Alpha = Anim.StartAlpha + (Anim.TargetAlpha - Anim.StartAlpha) / Anim.Duration * Anim.Elapsed;
        }
        Anim.Turn = Anim.StartTurn + (Anim.TargetTurn - Anim.StartTurn) * Anim.Alpha;
        Anim.Trans = Anim.StartTrans + (Anim.TargetTrans - Anim.StartTrans) * Anim.Alpha;
    }
}

// USkeletalMeshInstance::SetBoneRotation: turns a bone. The name comes from the native that calls it.
UBOOL USkeletalMeshInstance::SetBoneRotation(FName BoneName, FRotator BoneTurn, INT Space, FLOAT FadeIn, FLOAT FadeOut,
                                             FLOAT Alpha, UBOOL unk9)
{
    if (BoneAdjustments.Num() >= 256)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex >= 0) {
        INT Control = INDEX_NONE;
        for (INT i = 0; i < BoneAdjustments.Num(); ++i) {
            if (BoneAdjustments(i).BoneName == BoneName) {
                Control = i;
                break;
            }
        }
        if (Control < 0) {
            Control = BoneAdjustments.Num();
            BoneAdjustments.Add();
            BoneAdjustments(Control).BoneName = BoneName;
            BoneAdjustments(Control).TranslationAlpha = 0;
            BoneAdjustments(Control).BoneIndex = BoneIndex;
            BoneAdjustments(Control).bTranslationFading = 0;
        }
        BoneAdjustments(Control).Space = Space;
        BoneAdjustments(Control).RotationAlpha = Alpha;
        BoneAdjustments(Control).RotationFadeOut = FadeOut;
        BoneAdjustments(Control).RotationFadeIn = FadeIn;
        BoneAdjustments(Control).bRotationFading = BoneAdjustments(Control).RotationFadeIn > 0.0f;
        BoneAdjustments(Control).Turn = BoneTurn;
        return 1;
    }
    return 0;
}

// USkeletalMeshInstance::SetBoneDirection: points a bone. The name comes from the native that calls it.
UBOOL USkeletalMeshInstance::SetBoneDirection(FName BoneName, FRotator BoneTurn, FVector BoneTrans, FLOAT Alpha, INT Space)
{
    if (BoneDirections.Num() >= 256)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex >= 0) {
        INT Control = INDEX_NONE;
        for (INT i = 0; i < BoneDirections.Num(); ++i) {
            if (BoneDirections(i).BoneName == BoneName) {
                Control = i;
                break;
            }
        }
        if (Control < 0) {
            Control = BoneDirections.Num();
            BoneDirections.Add();
            BoneDirections(Control).BoneName = BoneName;
            BoneDirections(Control).TranslationAlpha = 0;
            BoneDirections(Control).BoneIndex = BoneIndex;
        }
        BoneDirections(Control).Space = Space;
        BoneDirections(Control).RotationAlpha = Alpha;
        BoneDirections(Control).TranslationAlpha = Alpha;
        BoneDirections(Control).Turn = BoneTurn;
        BoneDirections(Control).Trans = BoneTrans;
        return 1;
    }
    return 0;
}

// USkeletalMeshInstance::GetBoneDirectionAlpha: how far a bone follows SetBoneDirection. The name is invented.
FLOAT USkeletalMeshInstance::GetBoneDirectionAlpha(FName BoneName)
{
    if (MatchRefBone(BoneName) >= 0) {
        INT Control = INDEX_NONE;
        for (INT i = 0; i < BoneDirections.Num(); ++i) {
            if (BoneDirections(i).BoneName == BoneName) {
                Control = i;
                break;
            }
        }
        if (Control < 0)
            return 0.f;
        return BoneDirections(Control).RotationAlpha;
    }
    return 0.f;
}

// USkeletalMeshInstance::ResetBoneWeights: gives every bone the full weight. The name is invented.
void USkeletalMeshInstance::ResetBoneWeights()
{
    if (!BoneWeights.Num())
        AllocateBoneWeights(1);
    for (INT i = 0; i < BoneWeights.Num(); i++)
        BoneWeights(i) = 1.f;
}

// USkeletalMeshInstance::SwapMirroredBones: exchanges the two bones of every pair. The name is invented.
void USkeletalMeshInstance::SwapMirroredBones()
{
    for (INT i = 0; i < MirroredBones.Num(); i++) {
        INT Bone = MirroredBones(i).Bone;
        MirroredBones(i).Bone = MirroredBones(i).Other;
        MirroredBones(i).Other = Bone;
    }
}

// USkeletalMeshInstance::GetMeshCoords: where a bone is, in the space of the mesh. The name is invented.
FCoords USkeletalMeshInstance::GetMeshCoords(INT BoneIndex, UBOOL bUpdate)
{
    if (!MeshCoords.Num() || (FrameTime < GFrameTime && bUpdate)) {
        AActor *Actor = GetActor();
        if (Actor)
            GetFrame(Actor, 0, 0, 0, bUpdate, 2);
    }
    if (MeshCoords.Num() && (DWORD)BoneIndex < (DWORD)MeshCoords.Num())
        return MeshCoords(BoneIndex);
    return GMath.UnitCoords;
}

// USkeletalMeshInstance::GetBonePosition: where a bone is, in the space of the actor. The name is invented.
FVector USkeletalMeshInstance::GetBonePosition(INT BoneIndex, UBOOL bUpdate)
{
    if (!MeshCoords.Num() || (FrameTime < GFrameTime && bUpdate)) {
        AActor *Actor = GetActor();
        if (Actor)
            GetFrame(Actor, 0, 0, 0, bUpdate, 2);
    }
    FCoords Coords = MeshCoords(BoneIndex) * RootCoords;
    return Coords.Origin;
}

// USkeletalMeshInstance::GetBoneRotation: how a bone is turned. The name comes from the native that calls it.
FRotator USkeletalMeshInstance::GetBoneRotation(INT BoneIndex, INT Space)
{
    INT NumBones;

    if (!BoneCoords.Num() || FrameTime < GFrameTime) {
        AActor *Actor = GetActor();
        if (Actor)
            GetFrame(Actor, 0, 0, 0, NumBones, 2);
    }
    if (BoneCoords.Num() && (DWORD)BoneIndex < (DWORD)BoneCoords.Num()) {
        FCoords Local = BoneCoords(BoneIndex).Transpose();
        FCoords Coords = Local * RootCoords;
        FRotator Turn = Coords.OrthoRotation();
        return Turn;
    }
    return FRotator(0, 0, 0);
}

// USkeletalMeshInstance::GetBoneRotation: the same for the name of a bone.
FRotator USkeletalMeshInstance::GetBoneRotation(FName BoneName, INT Space)
{
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex < 0)
        return FRotator(0, 0, 0);
    return GetBoneRotation(BoneIndex, Space);
}
