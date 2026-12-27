// skeletal_instance_archive.cpp -- how the channels and bone controls of a skinned mesh instance are saved
#include "skeletal_mesh.h"
#include "../core/app_memzero.h"
#include "../core/archive_bytes.h"
#include "../core/lazy_archive.h"
#include "../core/element_array_archive.inl"

FArchive &operator<<(FArchive &Ar, FCoords &Coords);
template <> FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array);
template <> FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array);
template <> FArchive &operator<<(FArchive &Ar, TArray<FCoords> &Array);

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

inline FArchive &operator<<(FArchive &Ar, FRotator &R)
{
    return Ar << R.Pitch << R.Yaw << R.Roll;
}

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

inline FArchive &operator<<(FArchive &Ar, FBoneScaler &Scaler)
{
    return Ar << Scaler.Bone << Scaler.BoneName << Scaler.ScaleUniform << Scaler.Coords;
}

FArchive &operator<<(FArchive &Ar, FBoneControl &Control)
{
    return Ar << Control.BoneIndex << Control.BoneName << Control.Turn << Control.Trans
              << Control.RotationAlpha << Control.TranslationAlpha << Control.RotationFadeIn
              << Control.TranslationFadeIn << Control.RotationFadeOut << Control.TranslationFadeOut
              << Control.bTranslationFading << Control.bRotationFading;
}

FArchive &operator<<(FArchive &Ar, MeshAnimChannel &Channel)
{
    if (!Ar.IsPersistent()) {
        Ar << (FName &)Channel.unk_0;
        Ar << Channel.MeshAnimIndex;
        Ar << Channel.AnimSequence;
        Ar << Channel.AnimRate;
        Ar << Channel.AnimFrame;
        Ar << Channel.AnimLast;
        Ar << Channel.TweenRate;
        Ar << Channel.RateAfterTween;
        Ar << Channel.OrigRate;
        Ar << Channel.unk_24;
        Ar << Channel.unk_28;
        Ar << Channel.bAnimFinished;
        Ar << Channel.bAnimLoop;
        Ar << Channel.bNotifies;
        Ar << Channel.bBlending;
        Ar << Channel.unk_3c;
        Ar << Channel.unk_40;
        Ar << Channel.bAnimBackwards;
        Ar << Channel.bNotifyDisabled;
        Ar << Channel.bGlobalPose;
        Ar << Channel.CurrentAlpha;
        Ar << Channel.CurrentInTime;
        Ar << Channel.CurrentOutTime;
        Ar << Channel.BlendTarget;
        Ar << Channel.BlendTimeLeft;
        Ar << Channel.TweenProgress;
        Ar << Channel.StartBoneIndex;
        Ar << Channel.CachedAnimFrame;
        Ar << Channel.CachedSequence;
        Ar << Channel.QueuedSequence;
        Ar << Channel.QueuedRate;
        Ar << Channel.QueuedTween;
        Ar << Channel.bQueuedLoop;
        Ar << Channel.bQueuedBackwards;
        Ar << Channel.bQueued;
    }
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TArray<FBoneScaler> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<MeshAnimChannel> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FBoneControl> &Array);

// The pose is built anew after a load, and only an archive that does not persist holds it.
void USkeletalMeshInstance::Serialize(FArchive &Ar)
{
    UPrimitive::Serialize(Ar);
    if (!Ar.IsPersistent()) {
        Ar << Channels;
        Ar << Scalers;
        Ar << BoneAdjustments;
        Ar << CurrentLOD;
        Ar << (INT &)CurrentLODQuality;
        Ar << CachedOrientations;
        Ar << CachedPositions;
        Ar << unk_150;
        TArray<FVector> OldPositions;
        TArray<DWORD> OldIndices;
        Ar << OldPositions;
        Ar << OldIndices;
        Ar << CachedCoords;
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_SkeletalInstanceArchive(FArchive &Ar, USkeletalMeshInstance *Instance)
{
    Escape(&GMalloc);
    Instance[0].USkeletalMeshInstance::Serialize(Ar);
    Instance[1].USkeletalMeshInstance::Serialize(Ar);
}
