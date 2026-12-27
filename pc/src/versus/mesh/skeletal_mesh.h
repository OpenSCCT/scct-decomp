// skeletal_mesh.h -- the skinned meshes, their detail models and the state of an instance
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// MeshGetInstanceClass, FindTag, MatchRefBone, UpdateCollisionPoints, GetAnimCount,
// GetAnimIndexed, GetAnimNamed, AnimGetName, AnimGetGroup, AnimIsInGroup, AnimGetFrameCount,
// AnimGetRate, AnimGetNotifyCount, AnimGetNotifyTime, AnimGetNotifyText, AnimGetNotifyObject,
// IsAnimLooping, IsAnimBackwards, IsAnimPastLastFrame, AnimStopLooping, GetActiveAnimSequence,
// GetActiveAnimRate, GetActiveAnimFrame, SetAnimFrameNotify, MeshToWorld,
// FindAnimObjectForSequence, CurrentSkelAnim, ActualizeAnimLinkups, SetAnimLinkup,
// AddAnimLinkup, IsValidChannel, ValidateAnimChannel, GetActiveSequence, GetActiveFrame,
// GetBlendAlpha, ApplyBlendParams, BlendToAlpha, UpdateBlendAlpha, SetBlendAlpha, SetAnimRate,
// CopyAnimation, FindAnimIndex, FindBoneIndex, GetBoneLines, ApplyBoneRotations,
// UpdateRootMotion, ConsumeDelta, ConsumeYawDelta, SetAimMode, UpdateAimAngles, TrackDirection,
// TrackPitch, RotateAboutAxisAndZ, RotateAboutFirstAxis, RotateAboutSecondAxis,
// RotateAboutUnitZ.
#ifndef VERSUS_MESH_SKELETAL_MESH_H
#define VERSUS_MESH_SKELETAL_MESH_H

#include "../core/lazy_array.h"
#include "../core/mesh_records.h"
#include "../core/simple_array.h"
#include "animation_channel.h"
#include "lod_mesh.h"
#include "mesh_animation_data.h"
#include "skeletal_mesh_records.h"
#include "skin_streams.h"

class USkeletalMeshInstance;

// The points that share a number of weights: 0x10 bytes
struct FBoneWeightList {
    TArray<_WORD> Points;                   // +0x00
    INT           FirstWeight;              // +0x0c

    FBoneWeightList();
    ~FBoneWeightList();                     // 0xa63f0
};

// One level of detail: 0x110 bytes
struct FStaticLODModel {
    TArray<DWORD>                SkinningStream;        // +0x00
    TArray<FSkinPoint>           SkinPoints;            // +0x0c
    INT                          NumVertices;           // +0x18
    TArray<FSkinSection>         Sections;              // +0x1c
    TArray<FSkelMeshSection>     RigidSections;         // +0x28
    FRawIndexBuffer              IndexBuffer;           // +0x34
    FRawIndexBuffer              RigidIndexBuffer;      // +0x50
    FSkinVertexStream            RigidVertices;         // +0x6c
    TLazyArray<FSkeletalVertexInfluence> Influences;            // +0x98
    TLazyArray<FMeshWedge>       Wedges;                // +0xb0
    TLazyArray<FMeshFace>        Faces;                 // +0xc8
    TLazyArray<FVector>          Points;                // +0xe0
    FLOAT                        DisplayFactor;         // +0xf8
    FLOAT                        Hysteresis;            // +0xfc
    INT                          NumSharedWedges;       // +0x100
    INT                          MaxInfluences;         // +0x104
    INT                          unk_108;
    INT                          unk_10c;

    FStaticLODModel();                      // 0xc21f0
    ~FStaticLODModel();                     // 0xa60a0
    void Clear();
};

// What the list at +0x2c0 of a mesh holds: 0x10 bytes. The name is a placeholder.
struct FSkeletalMeshRecord_2c0 {
    _WORD unk_0[8];
};

// Engine.SkeletalMesh: 0x2f0 bytes, virtual table 0x309fa0
class USkeletalMesh : public ULodMesh {
public:
    TLazyArray<FVector>          Points;                // +0xf4
    TLazyArray<DWORD>            unk_10c;               // four-byte elements
    TLazyArray<FMeshWedge>       RawWedges;             // +0x124, name invented
    TLazyArray<FMeshTriangle>    Triangles;             // +0x13c
    TLazyArray<FSkeletalVertexInfluence> Influences;            // +0x154
    TLazyArray<_WORD>            CollapseMap;           // +0x16c
    TLazyArray<_WORD>            FaceLevels;            // +0x184
    TArray<FMeshBone>            RefSkeleton;           // +0x19c
    INT                          unk_1a8;
    TArray<FStaticLODModel>      LODModels;             // +0x1ac
    TArray<FVector>              unk_1b8;               // elements of 0xc bytes
    TArray<FBoneWeightList>      WeightLists;           // +0x1c4
    TArray<FBoneWeight>          Weights;               // +0x1d0
    UMeshAnimation              *DefaultAnim;           // +0x1dc
    UMesh                       *DefaultRefMesh;        // +0x1e0
    FSmoothSectionList           LODSections[4];        // +0x1e4, name invented
    TArray<FCollisionPoint>      CollisionPoints;       // +0x294
    TArray<FCollisionCapsule>    CollisionCapsules;     // +0x2a0
    TArray<FCollisionSphere>     CollisionSpheres;      // +0x2ac
    TSArray<FCoords>             InverseReferencePose;  // +0x2b8
    TArray<FSkeletalMeshRecord_2c0> unk_2c0;
    TArray<FName>                TagAliases;            // +0x2cc
    TArray<FName>                TagNames;              // +0x2d8, the bone of each alias
    TArray<FCoords>              TagCoords;             // +0x2e4

    USkeletalMesh();
    virtual ~USkeletalMesh();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
        const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags, DWORD TraceFlags);
    virtual FBox GetRenderBoundingBox(const AActor *Owner);                 // 0x82550
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);           // 0x82570
    virtual UClass *MeshGetInstanceClass();

    INT FindTag(const FName &Tag);
    INT MatchRefBone(const FName &Bone);
    UBOOL SetAttachmentLocation(AActor *Base, AActor *Attachment);
    void GenerateLodModel(INT, FLOAT, FLOAT, INT, UBOOL);                   // 0x1443e0
    void ReconstructRawMesh();
    void UpdateCollisionPoints(USkeletalMesh *Mesh, USkeletalMeshInstance *Instance);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

// An animation set and how its bones map to those of the mesh: 0x18 bytes
struct MeshAnimLinkup {
    UMeshAnimation *Anim;                   // +0x00
    USkeletalMesh  *RefMesh;                // +0x04
    INT             unk_8;
    TArray<INT>     BoneLinks;              // +0x0c
};

INT BuildBoneLinks(MeshAnimLinkup &Linkup, USkeletalMesh *Mesh, USkeletalMesh *Reference);  // 0xb6240

#pragma pack(push, 4)

// Engine.SkeletalMeshInstance: 0x36c bytes, virtual table 0x30a048. The names from +0x2e0 to +0x354
// are invented from what the aiming code does with the members.
class USkeletalMeshInstance : public ULodMeshInstance {
public:
    INT                     unk_78;
    FSkinVertexStream       SmoothVertexStream;     // +0x7c
    TArray<MeshAnimLinkup>  AnimLinkups;            // +0xa8
    TArray<FCoords>         CachedCoords;           // +0xb4
    FCoords                 MeshCoords;             // +0xc0
    INT                     CurrentLOD;             // +0xf0
    FLOAT                   CurrentLODQuality;      // +0xf4
    __int64                 LastLODFrame;           // +0xf8
    TArray<MeshAnimChannel> Channels;               // +0x100
    TArray<FBoneScaler>     Scalers;                // +0x10c
    TArray<FBoneControl>    BoneAdjustments;        // +0x118
    TArray<FBoneControl>    BoneDirections;         // +0x124
    INT                     ScriptNotifyChannel;    // +0x130
    INT                     NotifyChannel;          // +0x134
    TArray<FQuat>           CachedOrientations;     // +0x138
    TArray<FVector>         CachedPositions;        // +0x144
    TArray<DWORD>           unk_150;                // archived and destroyed with the instance
    BYTE                    unk_15c[0x164 - 0x15c];
    INT                     unk_164;                // the constructor clears it
    INT                     unk_168;
    INT                     unk_16c;                // GetFrame sets it, the tweens read it
    INT                     unk_170;                // LockRootMotion clears it
    INT                     unk_174;
    TArray<FCoords>         SpaceBases;             // +0x178
    UBOOL                   bLockRoot;              // +0x184
    FVector                 RootLocation;           // +0x188
    FRotator                RootRotation;           // +0x194
    FVector                 OldRootLocation;        // +0x1a0
    FRotator                OldRootRotation;        // +0x1ac
    FCoords                 RootCoords;             // +0x1b8, name invented
    INT                     bRootDirty;             // +0x1e8
    INT                     unk_1ec;
    FCoords                 unk_1f0;
    FCoords                 unk_220;                // LockRootMotion copies unk_280 here
    FCoords                 unk_250;                // the root of this frame
    FCoords                 unk_280;                // the world coordinates of this frame
    FCoords                 unk_2b0;
    FLOAT                   AimYaw;                 // +0x2e0
    FLOAT                   AimPitch;               // +0x2e4
    FLOAT                   LeanPitch;              // +0x2e8
    FLOAT                   LeanRoll;               // +0x2ec
    FLOAT                   AimYaw2;                // +0x2f0
    FLOAT                   AimPitch2;              // +0x2f4
    FLOAT                   AimYaw3;                // +0x2f8
    FLOAT                   AimPitch3;              // +0x2fc
    FLOAT                   AimYaw4;                // +0x300
    FLOAT                   AimPitch4;              // +0x304
    FLOAT                   AimDeltaTime;           // +0x308
    INT                     AimMode;                // +0x30c
    FLOAT                   AimMinHoriAngle;        // +0x310
    FLOAT                   AimMaxHoriAngle;        // +0x314
    FLOAT                   AimMinVertAngle;        // +0x318
    FLOAT                   AimMaxVertAngle;        // +0x31c
    FVector                 AimViewDir;             // +0x320
    FVector                 AimOriginalDir;         // +0x32c
    FVector                 unk_338;
    FVector                 unk_344;
    FLOAT                   TrackRate;              // +0x350
    FLOAT                   RestRate;               // +0x354
    __int64                 CollisionFrame;         // +0x358
    TArray<FVector>         CollisionPoints;        // +0x360

    USkeletalMeshInstance();
    virtual ~USkeletalMeshInstance();
    virtual void Serialize(FArchive &Ar);
    virtual FBox GetRenderBoundingBox(const AActor *InOwner);
    virtual FSphere GetRenderBoundingSphere(const AActor *InOwner);
    virtual void SetMesh(UMesh *InMesh);
    virtual UBOOL UpdateAnimation(FLOAT DeltaSeconds);
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bLoop,
        UBOOL bBackwards, UBOOL bContinueAtFrame, INT bMirror);
    virtual void PlayAnimAfter(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
        UBOOL bLoop, UBOOL bBackwards);
    virtual INT GetAnimCount();
    virtual void *GetAnimIndexed(INT Index);
    virtual void *GetAnimNamed(FName Sequence);
    virtual FName AnimGetName(void *Anim);
    virtual FName AnimGetGroup(void *Anim);
    virtual UBOOL AnimIsInGroup(void *Anim, FName Group);
    virtual FLOAT AnimGetFrameCount(void *Anim);
    virtual FLOAT AnimGetRate(void *Anim);
    virtual INT AnimGetNotifyCount(void *Anim);
    virtual FLOAT AnimGetNotifyTime(void *Anim, INT Index);
    virtual const TCHAR *AnimGetNotifyText(void *Anim, INT Index);
    virtual UAnimNotify *AnimGetNotifyObject(void *Anim, INT Index);
    virtual UBOOL IsAnimating(INT Channel);
    virtual UBOOL FreezeAnimAt(FLOAT Time, INT Channel);
    virtual UBOOL IsAnimTweening(INT Channel);
    virtual UBOOL IsAnimLooping(INT Channel);
    virtual UBOOL IsAnimBackwards(INT Channel);
    virtual UBOOL IsAnimPastLastFrame(INT Channel);
    virtual UBOOL AnimStopLooping(INT Channel);
    virtual FName GetActiveAnimSequence(INT Channel);
    virtual FLOAT GetActiveAnimRate(INT Channel);
    virtual FLOAT GetActiveAnimFrame(INT Channel);
    virtual void SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag);
    virtual UBOOL SetAnimFrameNotify(FName Sequence, FLOAT Frame, FLOAT Delta, INT Channel);
    virtual UMaterial *GetMaterial(INT Index, AActor *InOwner);
    virtual void GetFrame(AActor *InOwner, FLevelSceneNode *SceneNode, void *Vertices, INT Stride,
        INT &VertexCount, EGetFrameTask Task);
    virtual FMatrix MeshToWorld();
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
        TList<FDynamicLight *> *Lights, TList<FProjectorRenderInfo *> *Projectors,
        FRenderInterface *RI);
    virtual void SetScale(FVector NewScale);
    virtual void MeshBuildBounds();
    virtual void GetMeshVerts(AActor *InOwner, FVector *Out, INT Stride, INT &Count);
    virtual void LinkupsChanged();                              // slot 72, name invented
    virtual UMeshAnimation *FindAnimObjectForSequence(FName Sequence);
    virtual void ForceBoneRefresh();
    virtual UMeshAnimation *CurrentSkelAnim(INT Channel);
    virtual void SkinVertices(FStreamVertex *Dest);             // slot 76, name invented
    virtual INT GetVertexCount();                               // slot 77, name invented

    // Animation sets.
    void ActualizeAnimLinkups();
    UBOOL SetAnimLinkup(UMeshAnimation *Anim, UMesh *RefMesh);
    UBOOL AddAnimLinkup(UMeshAnimation *Anim, UMesh *RefMesh);

    // Channels.
    UBOOL IsValidChannel(INT Channel) { return Channel >= 0 && Channel < Channels.Num(); }
    UBOOL ValidateAnimChannel(INT Channel);
    FName GetActiveSequence(INT Channel)
    {
        if (IsValidChannel(Channel))
            return Channels(Channel).AnimSequence;
        return NAME_None;
    }
    FLOAT GetActiveFrame(INT Channel)
    {
        if (!IsValidChannel(Channel))
            return 0.0f;
        return Channels(Channel).AnimFrame;
    }
    FLOAT GetBlendAlpha(INT Channel)
    {
        if (!IsValidChannel(Channel))
            return 0.0f;
        return Channels(Channel).CurrentAlpha;
    }
    UBOOL ApplyBlendParams(INT Channel, FLOAT Alpha, FLOAT InTime, FLOAT OutTime, FName BoneName,
        UBOOL bGlobalPose);                                     // 0xb6de0
    void BlendToAlpha(INT Channel, FLOAT TargetAlpha, FLOAT Seconds);
    void UpdateBlendAlpha(INT Channel, FLOAT Alpha, FLOAT Seconds);
    void SetBlendAlpha(INT Channel, FLOAT Alpha);
    void SetAnimRate(INT Channel, FLOAT Rate);
    void SetAnimSequence(INT Channel, FName Sequence);
    FLOAT GetSequenceRate(INT Channel);                         // 0xb6f40, name invented
    void CopyAnimation(INT SrcChannel, INT DestChannel);
    UBOOL EnableChannelNotify(INT Channel, UBOOL bEnable);
    UBOOL StopAnimating(UBOOL bClearAll);
    INT FindAnimIndex(FName Sequence);

    // Bones.
    INT MatchRefBone(FName Bone);
    INT FindBoneIndex(FName Bone);
    FCoords GetBoneCoords(DWORD Bone, UBOOL bDontUpdate);
    FRotator GetBoneRotation(DWORD Bone, INT Space);
    INT GetBoneLines(AActor *InOwner, INT Space, TArray<FVector> &Lines);
    void ApplyBoneRotations(INT Bone);
    UBOOL SetBoneScale(INT Slot, FLOAT Scale, FName Bone);
    UBOOL SetBoneDirection(FName Bone, const FRotator &Turn, const FVector &Trans, FLOAT Alpha,
        INT Space);
    UBOOL SetBoneLocation(FName Bone, const FVector &Trans, FLOAT Alpha, FLOAT FadeIn,
        FLOAT FadeOut);
    UBOOL SetBoneRotation(FName Bone, const FRotator &Turn, INT Space, FLOAT Alpha, FLOAT FadeIn,
        FLOAT FadeOut);

    // The motion of the root bone.
    UBOOL LockRootMotion(UBOOL bLock);                          // 0xb82b0
    void UpdateRootMotion(AActor *InOwner, BYTE Mode);
    FVector ConsumeDelta();
    FRotator ConsumeYawDelta();
    FVector GetRootLocation();
    FRotator GetRootRotation();
    FRotator GetRootRotationDelta();

    // Aiming.
    void SetAimMode(INT Mode, const FVector &ViewDir, const FVector &OriginalDir, FLOAT MinHori,
        FLOAT MaxHori, FLOAT MinVert, FLOAT MaxVert);
    void UpdateAimAngles();
    void TrackDirection(FLOAT Scale, FLOAT *Yaw, FLOAT *Pitch, FLOAT MaxRate);
    void TrackPitch(FLOAT Scale, FLOAT *Pitch, FLOAT MaxRate);
    void RotateAboutAxisAndZ(INT Bone, FLOAT Pitch, FLOAT Yaw);
    void RotateAboutFirstAxis(INT Bone, FLOAT Angle);
    void RotateAboutSecondAxis(INT Bone, FLOAT Angle);
    void RotateAboutUnitZ(INT Bone, FLOAT Angle);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

#pragma pack(pop)

#endif // VERSUS_MESH_SKELETAL_MESH_H
