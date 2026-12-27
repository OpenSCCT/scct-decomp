// skeletal_mesh_instance.cpp -- the bones and the vertices of a skeletal mesh instance
#include "skeletal_mesh.h"
#include "../core/array_clear_plain.h"
#include "../core/array_empty_all.h"
#include "../core/array_remove.h"
#include "../core/array_shrink.h"
#include "../core/array_shrink_items.h"
#include "../core/timing.h"
#include "../math/min_max.h"

enum { INDEX_NONE = -1 };

#define MAX_CONTROLLERS 256

template <class T> TArray<T>::~TArray() { Remove(0, ArrayNum); }

void SkinMeshVertices(USkeletalMesh *Mesh, USkeletalMeshInstance *Instance, FStreamVertex *Vertices,
                      INT Stride, INT &VertexCount);

// A tag of the mesh can stand for the name of its bone.
__forceinline FName ResolveTag(USkeletalMesh *Mesh, FName Name)
{
    for (INT i = 0; i < Mesh->TagAliases.Num(); i++)
        if (Name == Mesh->TagAliases(i))
            return Mesh->TagNames(i);
    return Name;
}

// The number of the bone with a name or a tag, or -1.
INT USkeletalMeshInstance::MatchRefBone(FName Bone)
{
    USkeletalMesh *SkeletalMesh = (USkeletalMesh *)GetMesh();
    INT Result = INDEX_NONE;
    if (Bone != NAME_None) {
        Bone = ResolveTag(SkeletalMesh, Bone);
        for (INT i = 0; i < ((USkeletalMesh *)GetMesh())->RefSkeleton.Num(); i++) {
            if (((USkeletalMesh *)GetMesh())->RefSkeleton(i).Name == Bone) {
                Result = i;
                break;
            }
        }
    }
    return Result;
}

void USkeletalMeshInstance::SetScale(FVector NewScale)
{
    USkeletalMesh *SkeletalMesh = (USkeletalMesh *)GetMesh();
    SkeletalMesh->Scale = NewScale;
    FLOAT MaxScale = Max(Abs(SkeletalMesh->Scale.X),
                         Max(Abs(SkeletalMesh->Scale.Y), Abs(SkeletalMesh->Scale.Z)));
    SkeletalMesh->LODStrength = MaxScale * SkeletalMesh->BoundingSphere.W * 0.0390625f;
}

// A slot scales one bone; the name None or the scale 1 frees it.
UBOOL USkeletalMeshInstance::SetBoneScale(INT Slot, FLOAT Scale, FName BoneName)
{
    if (Slot < 0 || Slot > MAX_CONTROLLERS)
        return 0;
    if (Scalers.Num() <= Slot) {
        do {
            Scalers.AddZeroed();
            Scalers(Scalers.Num() - 1).Bone = -1;
        } while (Scalers.Num() <= Slot);
        Scalers.Shrink();
    }
    if (Scale != 1.0f && BoneName != NAME_None) {
        INT BoneIndex = MatchRefBone(BoneName);
        if (BoneIndex >= 0) {
            Scalers(Slot).Bone = BoneIndex;
            Scalers(Slot).BoneName = BoneName;
            Scalers(Slot).ScaleUniform = Scale;
        }
    } else {
        Scalers(Slot).Bone = -1;
        Scalers(Slot).BoneName = NAME_None;
    }
    return 1;
}

UBOOL USkeletalMeshInstance::SetBoneLocation(FName BoneName, const FVector &Trans, FLOAT Alpha,
                                             FLOAT FadeIn, FLOAT FadeOut)
{
    if (BoneAdjustments.Num() >= MAX_CONTROLLERS)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex >= 0) {
        INT Index = INDEX_NONE;
        for (INT j = 0; j < BoneAdjustments.Num(); j++) {
            if (BoneAdjustments(j).BoneName == BoneName) {
                Index = j;
                break;
            }
        }
        if (Index < 0) {
            Index = BoneAdjustments.Num();
            BoneAdjustments.Add();
            BoneAdjustments(Index).BoneName = BoneName;
            BoneAdjustments(Index).RotationAlpha = 0.f;
            BoneAdjustments(Index).BoneIndex = BoneIndex;
            BoneAdjustments(Index).bRotationFading = 0;
        }
        BoneAdjustments(Index).TranslationAlpha = Alpha;
        BoneAdjustments(Index).TranslationFadeOut = FadeOut;
        BoneAdjustments(Index).TranslationFadeIn = FadeIn;
        BoneAdjustments(Index).bTranslationFading = BoneAdjustments(Index).TranslationFadeIn > 0.0f;
        BoneAdjustments(Index).Trans = Trans;
        return 1;
    }
    return 0;
}

UBOOL USkeletalMeshInstance::SetBoneRotation(FName BoneName, const FRotator &Turn, INT Space,
                                             FLOAT Alpha, FLOAT FadeIn, FLOAT FadeOut)
{
    if (BoneAdjustments.Num() >= MAX_CONTROLLERS)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex >= 0) {
        INT Index = INDEX_NONE;
        for (INT j = 0; j < BoneAdjustments.Num(); j++) {
            if (BoneAdjustments(j).BoneName == BoneName) {
                Index = j;
                break;
            }
        }
        if (Index < 0) {
            Index = BoneAdjustments.Num();
            BoneAdjustments.Add();
            BoneAdjustments(Index).BoneName = BoneName;
            BoneAdjustments(Index).TranslationAlpha = 0.f;
            BoneAdjustments(Index).BoneIndex = BoneIndex;
            BoneAdjustments(Index).bTranslationFading = 0;
        }
        BoneAdjustments(Index).Space = Space;
        BoneAdjustments(Index).RotationAlpha = Alpha;
        BoneAdjustments(Index).RotationFadeOut = FadeOut;
        BoneAdjustments(Index).RotationFadeIn = FadeIn;
        BoneAdjustments(Index).bRotationFading = BoneAdjustments(Index).RotationFadeIn > 0.0f;
        BoneAdjustments(Index).Turn = Turn;
        return 1;
    }
    return 0;
}

UBOOL USkeletalMeshInstance::SetBoneDirection(FName BoneName, const FRotator &Turn,
                                              const FVector &Trans, FLOAT Alpha, INT Space)
{
    if (BoneDirections.Num() >= MAX_CONTROLLERS)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex >= 0) {
        INT Index = INDEX_NONE;
        for (INT j = 0; j < BoneDirections.Num(); j++) {
            if (BoneDirections(j).BoneName == BoneName) {
                Index = j;
                break;
            }
        }
        if (Index < 0) {
            Index = BoneDirections.Num();
            BoneDirections.Add();
            BoneDirections(Index).BoneName = BoneName;
            BoneDirections(Index).TranslationAlpha = 0.f;
            BoneDirections(Index).BoneIndex = BoneIndex;
        }
        BoneDirections(Index).Space = Space;
        BoneDirections(Index).RotationAlpha = Alpha;
        BoneDirections(Index).TranslationAlpha = Alpha;
        BoneDirections(Index).Turn = Turn;
        BoneDirections(Index).Trans = Trans;
        return 1;
    }
    return 0;
}

// Brings the bones up to date before somebody asks for one.
void USkeletalMeshInstance::ForceBoneRefresh()
{
    AActor *Owner = GetActor();
    if (Owner) {
        INT VertexCount;
        GetFrame(Owner, 0, 0, 0, VertexCount, GetFrame_Bones);
    }
}

FBox USkeletalMeshInstance::GetRenderBoundingBox(const AActor *InOwner)
{
    return GetMesh()->BoundingBox;
}

// No caller's Space has an effect.
FRotator USkeletalMeshInstance::GetBoneRotation(DWORD Bone, INT Space)
{
    if (!CachedCoords.Num() || LastFrame < GFrameCounter) {
        AActor *Owner = GetActor();
        if (Owner) {
            INT VertexCount;
            GetFrame(Owner, 0, 0, 0, VertexCount, GetFrame_Bones);
        }
    }
    if (CachedCoords.Num() && Bone < (DWORD)CachedCoords.Num()) {
        FCoords BoneCoords = CachedCoords(Bone).Transpose();
        FCoords Coords = BoneCoords * MeshCoords;
        FRotator Rotation = Coords.OrthoRotation();
        return Rotation;
    }
    return FRotator(0, 0, 0);
}

// The places of the vertices of the finest level.
void USkeletalMeshInstance::GetMeshVerts(AActor *InOwner, FVector *Out, INT Stride, INT &Count)
{
    USkeletalMesh *SkeletalMesh = (USkeletalMesh *)GetMesh();
    if (SkeletalMesh->LODModels.Num()) {
        TArray<FStreamVertex> Vertices;
        Vertices.AddZeroed(SkeletalMesh->LODModels(0).NumVertices);
        INT VertexCount = 0;
        GetFrame(InOwner, 0, 0, 0, VertexCount, GetFrame_Positions);
        Count = Min(Count, Vertices.Num());
        CurrentLOD = 0;
        SkinMeshVertices(SkeletalMesh, this, &Vertices(0), sizeof(FStreamVertex), VertexCount);
        FVector *Dest = Out;
        for (INT i = 0; i < Count; i++) {
            *Dest = Vertices(i).Position;
            Dest = (FVector *)((BYTE *)Dest + Stride);
        }
    } else {
        Count = 0;
    }
}

// The place of each bone and the direction to its parent. The root is left out unless it is the
// only bone. Returns the number of bones.
INT USkeletalMeshInstance::GetBoneLines(AActor *InOwner, INT Space, TArray<FVector> &Lines)
{
    USkeletalMesh *SkeletalMesh = (USkeletalMesh *)GetMesh();
    if (SkeletalMesh->LODModels.Num()) {
        INT VertexCount = 0;
        GetFrame(InOwner, 0, 0, 0, VertexCount, GetFrame_Positions);
        INT NumBones = Min(SkeletalMesh->RefSkeleton.Num(), CachedCoords.Num());
        INT First = 0;
        if (NumBones > 1) {
            NumBones--;
            First = 1;
        }
        Lines.Empty(NumBones * 2);
        Lines.Add(NumBones * 2);
        for (INT i = 0; i < NumBones; i++) {
            Lines(i * 2) = CachedCoords(First + i).Origin;
            INT Parent = SkeletalMesh->RefSkeleton(First + i).ParentIndex;
            if (Parent != First + i) {
                Lines(i * 2 + 1) = CachedCoords(Parent).Origin - CachedCoords(First + i).Origin;
                Lines(i * 2 + 1).Normalize();
            } else {
                Lines(i * 2 + 1) = GMath_UnitX;
            }
        }
        return NumBones;
    }
    Lines.Empty();
    return 0;
}

INT USkeletalMeshInstance::GetVertexCount()
{
    INT Level = CurrentLOD;
    return ((USkeletalMesh *)GetMesh())->LODModels(Level).NumVertices;
}

void USkeletalMeshInstance::SkinVertices(FStreamVertex *Dest)
{
    SkinMeshVertices((USkeletalMesh *)GetMesh(), this, Dest, 0, (INT &)Dest);
}

// How far the root has turned since the last call. Without a root track the mirrored sequence
// turns the other way, else the one that is not mirrored.
FRotator USkeletalMeshInstance::ConsumeYawDelta()
{
    INT Delta = OldRootRotation.Yaw - RootRotation.Yaw;
    OldRootRotation = RootRotation;
    UMeshAnimation *Anim = AnimLinkups(Channels(0).MeshAnimIndex).Anim;
    MotionChunk *Movement;
    if (Anim && (Movement = Anim->GetMovement(Channels(0).AnimSequence)) != 0
        && Movement->RootTrack.KeyPos.Num() == 0) {
        if (Channels(0).bMirror)
            Delta = -Delta;
    } else if (!Channels(0).bMirror) {
        Delta = -Delta;
    }
    FRotator Turn;
    Turn.Roll = 0;
    Turn.Pitch = 0;
    Turn.Yaw = Delta;
    return Turn;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_SkeletalMeshInstance(USkeletalMeshInstance *Instance, AActor *Owner, FName Name,
                                 FVector *Vectors, FRotator *Turns, INT First, INT Second,
                                 TArray<FVector> &Lines, FLOAT Value)
{
    Escape(&GMalloc);
    Escape(&GMath);
    Escape((void *)&GMath_UnitX);
    Escape(&GFrameCounter);
    INT (USkeletalMeshInstance::*Match)(FName) = &USkeletalMeshInstance::MatchRefBone;
    Escape(&Match);
    Turns[0] = Instance->GetBoneRotation(First, 0);
    Turns[1] = Instance->GetBoneRotation(Second, 0);
    Turns[2] = Instance->ConsumeYawDelta();
    Turns[3] = Instance->ConsumeYawDelta();
    Instance->SetBoneScale(First, Value, Name);
    Instance->SetBoneScale(Second, Value, Name);
    Instance->SetBoneLocation(Name, Vectors[0], Value, Value, Value);
    Instance->SetBoneLocation(Name, Vectors[1], Value, Value, Value);
    Instance->SetBoneRotation(Name, Turns[0], First, Value, Value, Value);
    Instance->SetBoneRotation(Name, Turns[1], First, Value, Value, Value);
    Instance->SetBoneDirection(Name, Turns[0], Vectors[0], Value, First);
    Instance->SetBoneDirection(Name, Turns[1], Vectors[1], Value, First);
    Instance->USkeletalMeshInstance::GetMeshVerts(Owner, Vectors, First, Second);
    Instance->USkeletalMeshInstance::GetMeshVerts(Owner, Vectors, Second, First);
    Instance->GetBoneLines(Owner, 0, Lines);
    Instance->GetBoneLines(Owner, 1, Lines);
}
