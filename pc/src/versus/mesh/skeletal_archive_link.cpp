// skeletal_archive_link.cpp -- the serializers the skeletal archives call, as link context
//
// Never a unit of its own, only ltcg_context: the callers take their register conventions from
// these bodies. They follow the recorded units in mesh/skeletal_instance_archive.cpp,
// mesh/skeletal_archives_archive_2.cpp, mesh/skeletal_archives_archive_4.cpp,
// mesh/skeletal_archives.cpp, mesh/skeletal_archives_quat_constructor.cpp,
// particles/sprite_emitter.cpp and mesh/mesh_archives_empty.cpp.
#include "skeletal_archive_types.h"
#include "../core/compact_index.inl"

// Plain element arrays are serialized as one block, allocated under this label.

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

inline FArchive &operator<<(FArchive &Ar, FRotator &R)
{
    return Ar << R.Pitch << R.Yaw << R.Roll;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FBoneControl &Bone)
{
    return Ar << Bone.BoneIndex << Bone.BoneName << Bone.Turn << Bone.Trans
              << Bone.RotationAlpha << Bone.TranslationAlpha << Bone.RotationFadeIn << Bone.TranslationFadeIn
              << Bone.RotationFadeOut << Bone.TranslationFadeOut << Bone.bTranslationFading << Bone.bRotationFading;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, MeshAnimChannel &Channel)
{
    if (!Ar.IsPersistent()) {
        Ar << Channel.unk_00;
        Ar << Channel.MeshAnimIndex;
        Ar << Channel.AnimSequence;
        Ar << Channel.AnimRate;
        Ar << Channel.AnimFrame;
        Ar << Channel.LastFrame;
        Ar << Channel.TweenRate;
        Ar << Channel.unk_1c;
        Ar << Channel.OrigRate;
        Ar << Channel.unk_24[0];
        Ar << Channel.unk_24[1];
        Ar << Channel.bAnimFinished;
        Ar << Channel.bAnimLoop;
        Ar << Channel.bNotifies;
        Ar << Channel.unk_38;
        Ar << Channel.unk_3c;
        Ar << Channel.unk_40;
        Ar << Channel.bAnimBackwards;
        Ar << Channel.unk_48;
        Ar << Channel.bGlobalPoseCurrent;
        Ar << Channel.CurrentAlpha;
        Ar << Channel.CurrentInTime;
        Ar << Channel.CurrentOutTime;
        Ar << Channel.unk_60;
        Ar << Channel.unk_5c;
        Ar << Channel.TweenProgress;
        Ar << Channel.StartBoneIndex;
        Ar << Channel.CachedAnimFrame;
        Ar << Channel.CachedSequence;

        // SetBlendParams writes a float at +0x78 and an FName at +0x84.
        // The archive visits +0x78 through its virtual name operator and +0x84 as raw bytes.
        Ar << reinterpret_cast<FName &>(Channel.BlendAlpha);
        Ar << Channel.BlendInTime;
        Ar << Channel.BlendOutTime;
        Ar.Serialize(&Channel.StartBone, sizeof(Channel.StartBone));
        Ar << Channel.bGlobalPose;
        Ar << Channel.bBlendSet;
    }
    return Ar;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FSphere &Sphere)
{
    if (Ar.Ver() <= 61)
        return Ar << (FVector &)Sphere;
    else
        return Ar << (FVector &)Sphere << Sphere.W;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FBox &Bound)
{
    BYTE Flag = (Bound.Min.X - Bound.Max.X != 1.f);
    Ar << Bound.Min << Bound.Max << Flag;
    if (Ar.IsLoading() && !Flag) {
        Bound.Max.X = 0.f;
        Bound.Min.X = 1.f;
    }
    return Ar;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCoords &Coords)
{
    return Ar << Coords.Origin << Coords.XAxis << Coords.YAxis << Coords.ZAxis;
}

inline FArchive &operator<<(FArchive &Ar, FBoneScaler &Scaler)
{
    return Ar << Scaler.Bone << Scaler.BoneName << Scaler.ScaleUniform << Scaler.Coords;
}

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

// Elements that serialize themselves one at a time.
#include "../core/element_array_archive.inl"

template FArchive &operator<<(FArchive &Ar, TArray<MeshAnimChannel> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FBoneScaler> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FBoneControl> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FQuat> &Array);

template <> FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FVector), Array.ArrayMax * sizeof(FVector));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(FVector), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.FArray::Realloc(sizeof(FVector));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(FVector));
    return Ar;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(DWORD), Array.ArrayMax * sizeof(DWORD));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(DWORD), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.FArray::Realloc(sizeof(DWORD));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(DWORD));
    return Ar;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<FCoords> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FCoords), Array.ArrayMax * sizeof(FCoords));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(FCoords), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.FArray::Realloc(sizeof(FCoords));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(FCoords));
    return Ar;
}
