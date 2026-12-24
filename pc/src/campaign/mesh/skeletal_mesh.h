// skeletal_mesh.h -- meshes, their skeletons and what each actor keeps for its own copy of a mesh
#ifndef CAMPAIGN_MESH_SKELETAL_MESH_H
#define CAMPAIGN_MESH_SKELETAL_MESH_H

#include "../core/mem_cache.h"
#include "../level/primitive.h"

class UMaterial;
class UTexture;
class UMeshAnimation;
class UMeshInstance;
class USkeletalMeshInstance;

enum { INDEX_NONE = -1 };

// Engine.Mesh: 0x5c bytes, 34 virtual functions
class UMesh : public UPrimitive {
public:
    UMeshInstance *DefaultInstance;         // 0x54, the copy for no actor in particular
    BYTE           unk_58[4];

    virtual ~UMesh() { ConditionalDestroy(); }
    virtual UClass *MeshGetInstanceClass();                                                 // 32
    // The copy of the mesh that belongs to Owner. It is made when there is none, and kept in Owner->MeshInstance.
    virtual UMeshInstance *MeshGetInstance(const AActor *Owner);                            // 33, 0x16bdf0

    DECLARE_LAZY_CLASS_IN(UMesh, L"Engine")
};

// Engine.LodMesh: 0x118 bytes, 34 virtual functions
class ULodMesh : public UMesh {
public:
    BYTE      unk_5c[0x14];
    TArray<UMaterial *> Materials;          // 0x70
    BYTE      unk_7c[0x18];
    FVector   Scale;                        // 0x94
    FVector   Origin;                       // 0xa0
    FRotator  RotOrigin;                    // 0xac
    BYTE      unk_b8[0x48];
    FLOAT     LodRadius;                    // 0x100, 5/128 of the scaled bounding sphere; the name is invented
    BYTE      unk_104[0x14];

    virtual ~ULodMesh() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(ULodMesh, L"Engine")
};

// A bone of the reference skeleton: 0x40 bytes
struct FMeshBone {
    FName   Name;
    BYTE    unk_4[0x14];
    FVector Position;                       // 0x18, relative to the parent; the name is invented
    BYTE    unk_24[0x1c];
};

// Engine.SkeletalMesh: 0x3e0 bytes, 34 virtual functions
class USkeletalMesh : public ULodMesh {
public:
    TArray<FVector>   Points;               // 0x118, the vertices of the reference pose
    BYTE              unk_124[0x24];
    TArray<FMeshBone> RefSkeleton;          // 0x148
    BYTE              unk_154[0xbc];
    UMeshAnimation   *Animation;            // 0x210, the set used when an instance has none of its own
    BYTE              unk_214[0xc];
    // The numbers of the bones that aiming turns, found by name when the mesh is loaded.
    INT               AimBone1;             // 0x220; the names are invented
    INT               AimBone2;             // 0x224
    INT               AimBone3;             // 0x228
    INT               AimBone4;             // 0x22c
    BYTE              unk_230[0xc];
    INT               AimBone5;             // 0x23c
    BYTE              unk_240[0xc];
    INT               AimBone6;             // 0x24c
    BYTE              unk_250[0xc];
    INT               AimBone7;             // 0x25c
    BYTE              unk_260[0x34];
    INT               AimBone8;             // 0x294
    BYTE              unk_298[0x28];
    INT               AimBone9;             // 0x2c0
    INT               AimBone10;            // 0x2c4
    BYTE              unk_2c8[0xe8];
    // Other names that a bone answers to, side by side with the names of the bones. The names are invented.
    TArray<FName>     TagAliases;           // 0x3b0
    TArray<FName>     TagNames;             // 0x3bc
    BYTE              unk_3c8[0x18];

    virtual ~USkeletalMesh() { ConditionalDestroy(); }
    virtual FBox GetRenderBoundingBox(const AActor *Owner);                                 // 26, 0xdaf80
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);                           // 27, 0xdb200

    // The names of the functions are invented.
    FCoords GetReferenceCoords(INT BoneIndex);                                              // 0xd34f0
    FName GetBoneName(INT BoneIndex);                                                       // 0xd4ea0
    INT FindBone(FName BoneName);                                                           // 0xd4ec0
    void CollectStreamedTextures(TArray<UTexture *> &Textures);                                             // 0xd4e70

    DECLARE_LAZY_CLASS_IN(USkeletalMesh, L"Engine")
};

// One animation of a set: 0x48 bytes. The name is invented.
struct FAnimSequence {
    FName Name;         // 0x0
    BYTE unk_4[0x10];
    INT  NumFrames;     // 0x14, read by AActor::execGetAnimNumFrame
    BYTE unk_18[0x14];
    BYTE BlendMode;     // 0x2c, copied to FAnimChannel; the name is invented
    BYTE unk_2d[0x1b];
};

// The keys of all bones for one animation: 0x3c bytes. The name is invented.
struct FMotionChunk {
    BYTE unk_0[0x34];
    INT  unk_34;
    BYTE unk_38[4];
};

// Engine.MeshAnimation: 27 virtual functions. Its members are still open.
class UMeshAnimation : public UObject {
public:
    BYTE                  unk_28[0x10];
    TArray<FMotionChunk>  Movements;        // 0x38, one for each of Sequences; the name is invented
    TArray<FAnimSequence> Sequences;        // 0x44; the name is invented
    void                 *unk_50;           // 0x3c bytes, made by slot 25

    virtual ~UMeshAnimation() { ConditionalDestroy(); }
    virtual FAnimSequence *GetAnimSequence(FName Name);                                     // 24, 0xfe780
    virtual void VirtualSlot25();                                                           // 25, 0x103210
    virtual FMotionChunk *GetMovement(FName Name);                                          // 26, 0xfe7c0

    DECLARE_LAZY_CLASS_IN(UMeshAnimation, L"Engine")
};

// Engine.MeshInstance: 0x54 bytes, 79 virtual functions. The names come from the natives of AActor and APawn that call
// the functions.
class UMeshInstance : public UPrimitive {
public:
    virtual ~UMeshInstance() { ConditionalDestroy(); }
    virtual AActor *GetActor();                                                             // 32
    virtual void SetActor(AActor *NewOwner);                                                // 33
    virtual UMesh *GetMesh();                                                               // 34
    virtual void SetMesh(UMesh *NewMesh);                                                   // 35
    virtual void Release(DWORD Flags);                                                      // 36; the name is invented
    virtual DWORD GetInstanceFlags();                                                       // 37; the name is invented
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void *GetAnimIndexed(INT Index);                                                // 43
    // The names of 44, 47, 50 and 51 are invented after what their callers do with the results.
    virtual void *GetChannelAnim(INT Channel);                                              // 44
    virtual void *FindAnim(FName Sequence);                                                 // 45
    virtual void VirtualSlot46();
    virtual DWORD GetAnimFlags(void *Anim);                                                 // 47
    virtual void VirtualSlot48();
    virtual UBOOL AnimIsInGroup(void *Anim, FName Group);                                   // 49
    virtual FLOAT GetAnimFrames(void *Anim);                                                // 50
    virtual FLOAT GetAnimRate(void *Anim);                                                  // 51
    virtual INT GetAnimNotifyCount(void *Anim);                                             // 52
    virtual FLOAT GetAnimNotifyTime(void *Anim, INT NotifyIndex);                           // 53
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual UBOOL IsAnimating(INT Channel);                                                 // 56; the name is a guess
    virtual void StopAnimating();                                                           // 57
    virtual void MirrorAnim(UBOOL bMirror, UBOOL bMirrorLegOnly);                           // 58
    virtual UBOOL IsMirrorAnim();                                                           // 59
    virtual UBOOL IsAnimTweening(INT Channel);                                              // 60
    virtual void VirtualSlot61();
    virtual UBOOL IsAnimBackward(INT Channel);                                              // 62
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual FName GetActiveAnimSequence(INT Channel);                                       // 67
    virtual FLOAT GetActiveAnimRate(INT Channel);                                           // 68
    virtual FLOAT GetActiveAnimFrame(INT Channel);                                          // 69
    virtual FLOAT GetActiveAnimBlend(INT Channel);                                          // 70
    virtual void VirtualSlot71();
    // Starts Sequence at the frame where the channel is and returns the first notify after it. The name is invented.
    virtual INT SwitchAnim(FName Sequence, FLOAT MaxTime, INT Channel, UBOOL bLoop);        // 72
    virtual UMaterial *GetMaterial(INT Index, AActor *Owner);                               // 73
    // Brings the bones of the current frame up to date. The name and the parameters are invented.
    virtual void GetFrame(AActor *Owner, INT unk1, INT unk2, INT unk3, INT &NumBones, INT Option);  // 74
    virtual FMatrix MeshToWorld(UBOOL bIgnorePivot);                                        // 75
    virtual void VirtualSlot76();
    virtual void SetScale(FVector NewScale);                                                // 77
    virtual void MeshBuildBounds();                                                         // 78

    DECLARE_LAZY_CLASS_IN(UMeshInstance, L"Engine")
};

// Engine.LodMeshInstance: 0x78 bytes, 80 virtual functions
#pragma pack(push, 4)
class ULodMeshInstance : public UMeshInstance {
public:
    ULodMesh *Mesh;                         // 0x54
    AActor *Owner;                          // 0x58
    BYTE    unk_5c[4];
    SQWORD  FrameTime;                      // 0x60, when the bones were last computed; the name is invented
    BYTE    unk_68[8];
    UBOOL   bNoOrigin;                      // 0x70, the mesh is placed by its bones; the name is invented
    UBOOL   bNoPivot;                       // 0x74, the actor's location is the place of the mesh; the name is invented

    virtual ~ULodMeshInstance() { ConditionalDestroy(); }
    virtual void VirtualSlot79();

    TArray<UMaterial *> &GetMaterials() { return ((ULodMesh *)GetMesh())->Materials; }

    DECLARE_LAZY_CLASS_IN(ULodMeshInstance, L"Engine")
};
#pragma pack(pop)

// The time that FrameTime is compared with. The name is invented.
extern SQWORD GFrameTime;                   // 0x111c8b38

// One channel of an instance: 0x80 bytes. Channel 0 moves the whole body, the others are blended over it.
struct FAnimChannel {
    FName AnimSequence;                     // 0x00
    BYTE  unk_4[4];
    FLOAT AnimRate;                         // 0x08
    FLOAT AnimFrame;                        // 0x0c
    FLOAT AnimLast;                         // 0x10, the last frame; the name is invented
    BYTE  unk_14[4];
    FLOAT ForcedFrame;                      // 0x18; the name is invented
    BYTE  unk_1c[8];
    FLOAT OrigRate;                         // 0x24, frames per second over the number of frames
    DWORD unk_28_0 : 1;                     // 0x28
    DWORD bLooping : 1;                     // the name is a guess
    DWORD unk_28_2 : 2;
    DWORD bBackward : 1;
    DWORD bNotifyDisabled : 1;
    DWORD unk_28_6 : 1;
    DWORD bPaused : 1;
    DWORD unk_28_8 : 2;
    DWORD bBlending : 1;
    DWORD unk_28_b : 21;
    FLOAT StartFrame;                       // 0x2c; the name is invented
    FLOAT BlendAlpha;                       // 0x30
    FLOAT BlendInTime;                      // 0x34
    FLOAT BlendOutTime;                     // 0x38
    FLOAT BlendTime;                        // 0x3c
    FLOAT BlendTarget;                      // 0x40
    BYTE  AnimSet;                          // 0x44, an index into AnimSets
    BYTE  BlendMode;                        // 0x45; the name is invented
    BYTE  StartBone;                        // 0x46
    BYTE  unk_47[0x39];
};

// The scale of one bone: 0x3c bytes
struct FBoneScaler {
    INT     Bone;
    FName   BoneName;
    FLOAT   ScaleUniform;
    FCoords Coords;
};

// What a script asks of one bone: 0x9c bytes
struct FBoneControl {
    BYTE     BoneIndex;                     // 0x00
    BYTE     bTranslationFading;            // 0x01
    BYTE     bRotationFading;               // 0x02
    INT      Space;                         // 0x04
    FName    BoneName;                      // 0x08
    FRotator Turn;                          // 0x0c
    FVector  Trans;                         // 0x18
    FLOAT    RotationAlpha;                 // 0x24
    FLOAT    TranslationAlpha;              // 0x28
    FLOAT    RotationFadeIn;                // 0x2c
    FLOAT    TranslationFadeIn;             // 0x30
    FLOAT    RotationFadeOut;               // 0x34
    FLOAT    TranslationFadeOut;            // 0x38
    FCoords  LockedCoords;                  // 0x3c, where the bone was when it was locked; the name is invented
    FCoords  LockedMeshCoords;              // 0x6c, where the mesh was; the name is invented
};

// A turn and a shift that are added to a named place of the mesh over some time (APawn's TagAnim): 0x60 bytes. The names
// are invented.
struct FTagAnim {
    FName    Tag;                           // 0x00
    FLOAT    Alpha;                         // 0x04
    FLOAT    StartAlpha;                    // 0x08
    FLOAT    TargetAlpha;                   // 0x0c
    FLOAT    Duration;                      // 0x10
    FLOAT    Elapsed;                       // 0x14
    FRotator StartTurn;                     // 0x18
    FRotator TargetTurn;                    // 0x24
    FRotator Turn;                          // 0x30
    FVector  StartTrans;                    // 0x3c
    FVector  TargetTrans;                   // 0x48
    FVector  Trans;                         // 0x54
};

// Two bones whose turns are exchanged when an animation is mirrored: 8 bytes. The names are invented.
struct FMirroredBones {
    _WORD Bone;
    _WORD Other;
    BYTE  unk_4[4];
};

// A row of bones that inverse kinematics move together, such as a leg. The names come from the natives of APawn that
// set the members.
struct FIKBoneChain {
    BYTE    bActive;                // 0x0
    INT     unk_4;
    FLOAT   FullExtensionDelta;     // 0x8
    BYTE    unk_c[0xc];
    FVector unk_18;
    FVector unk_24;
    FVector unk_30;
    FLOAT   LowZVal;                // 0x3c
    FLOAT   CollisionZDelta;        // 0x40
    INT     unk_44;
    FLOAT   BlendVal;               // 0x48
    FLOAT   unk_4c;
    FLOAT   BlendTarget;            // 0x50
    FLOAT   BlendTime;              // 0x54
    INT     unk_58;
    INT     unk_5c;
    INT     unk_60;
    INT     unk_64;
    INT     unk_68;
    INT     unk_6c;
    INT     unk_70;
    INT     unk_74;

    void Init();                                                                            // 0xca5b0
    void SetTarget(USkeletalMeshInstance *Instance, const FVector &WorldPosDelta, const FVector &WorldPos,
                   const FVector &Normal);                                                  // 0xca640
    void BlendTo(FLOAT Value, FLOAT Time, bool bForceReset);                                // 0xca690
    void BlendAnimDiffTo(FLOAT Value, FLOAT Time, bool bForceReset);
    void AddBone(USkeletalMeshInstance *Instance, FName BoneName);                          // 0xf26c0
};

// Engine.SkeletalMeshInstance: 0x39c bytes, 80 virtual functions
#pragma pack(push, 4)
class USkeletalMeshInstance : public ULodMeshInstance {
public:
    TSArray<UMeshAnimation *> AnimSets;     // 0x78
    BYTE                  unk_80[0x14];
    TSArray<FAnimChannel> Channels;         // 0x94
    TSArray<FBoneScaler>  Scalers;          // 0x9c
    TSArray<FBoneControl> BoneAdjustments;  // 0xa4
    TSArray<FBoneControl> BoneDirections;   // 0xac
    TSArray<FTagAnim>     TagAnims;         // 0xb4
    INT                   NotifyChannel;    // 0xbc, read by AActor::execGetNotifyChannel
    BYTE                  unk_c0[0x10];
    TSArray<FMirroredBones> MirroredBones;  // 0xd0
    BYTE                  unk_d8[0x48];
    TSArray<FIKBoneChain> BoneChains;       // 0x120
    BYTE                  unk_128[0x40];
    TSArray<FCoords>      MeshCoords;       // 0x168, the bones in the space of the mesh; the name is invented
    BYTE                  unk_170[0x18];
    TSArray<FCoords>      BoneCoords;       // 0x188; the name is invented
    BYTE                  unk_190[8];
    INT                   unk_198;
    BYTE                  unk_19c[4];
    FCoords               RootCoords;       // 0x1a0; the name is invented
    BYTE                  unk_1d0[4];
    FLOAT                 StepDamping;      // 0x1d4
    BYTE                  unk_1d8[0x9c];
    TSArray<BYTE>         AimedBones;       // 0x274, bit 0 for each bone that aiming turns; the name is invented
    BYTE                  unk_27c[0x2c];
    TSArray<FLOAT>        BoneWeights;      // 0x2a8; the name is invented
    BYTE                  unk_2b0[0x34];
    // How the upper body is turned towards what the pawn aims at. The names are invented.
    FLOAT                 AimDeltaTime;     // 0x2e4
    DWORD                 AimFlags;         // 0x2e8
    FLOAT                 AimMinYaw;        // 0x2ec
    FLOAT                 AimMaxYaw;        // 0x2f0
    FLOAT                 AimMinPitch;      // 0x2f4
    FLOAT                 AimMaxPitch;      // 0x2f8
    FVector               AimTarget;        // 0x2fc, the direction to look in
    FVector               AimForward;       // 0x308, the direction the mesh faces
    BYTE                  unk_314[0x18];
    FVector               AimYawAxis;       // 0x32c
    FVector               AimRollAxis;      // 0x338
    BYTE                  unk_344[4];
    FLOAT                 AimReturnSpeed;   // 0x348
    BYTE                  unk_34c[0x50];

    virtual ~USkeletalMeshInstance() { ConditionalDestroy(); }
    virtual void *GetAnimIndexed(INT Index);                                                // 43, 0xd1b50
    virtual UMaterial *GetMaterial(INT Index, AActor *Owner);                               // 73, 0xd5210
    virtual INT SwitchAnim(FName Sequence, FLOAT MaxTime, INT Channel, UBOOL bLoop);        // 72, 0xdae00
    virtual FMatrix MeshToWorld(UBOOL bIgnorePivot);                                        // 75, 0xd4ef0
    virtual void SetScale(FVector NewScale);                                                // 77, 0xd0910
    virtual void MeshBuildBounds();                                                         // 78, 0xd1e20

    // The names of the functions come from the natives that call them.
    INT MatchRefBone(FName BoneName);                                                       // 0xd0850
    UBOOL ValidateAnimChannel(INT Channel);                                                 // 0xd09c0
    void PauseAnim(INT Channel, UBOOL bPause);                                              // 0xd0cf0
    void SetStartFrame(INT Channel, FLOAT Frame);                                           // 0xd0d60
    void SetStartFrameFromNow(INT Channel, FLOAT Frames);                                   // 0xd0d90
    UBOOL SetBoneScale(INT Slot, FLOAT BoneScale, FName BoneName);                          // 0xd0e30
    UBOOL SetBoneLocation(FName BoneName, FVector BoneTrans, FLOAT FadeIn, FLOAT FadeOut, FLOAT Alpha); // 0xd0f30
    UBOOL LockBone(FName BoneName, INT Space, FLOAT FadeIn, FLOAT FadeOut, FLOAT Alpha);    // 0xd1050
    UBOOL IsBoneSettled(FName BoneName);                                                    // 0xd1180
    void ApplyTagAnim(FName Tag, FCoords &Coords);                                          // 0xd1230
    void UpdateTagAnims(FLOAT DeltaTime);                                                   // 0xd1350
    UBOOL TagAnim(FName Tag, FRotator Turn, FVector Trans, FLOAT Duration, FLOAT Alpha, bool bRestart); // 0xd14c0
    UBOOL SetBoneRotation(FName BoneName, FRotator BoneTurn, INT Space, FLOAT FadeIn, FLOAT FadeOut, FLOAT Alpha,
                          UBOOL unk9);                                                      // 0xd16e0
    UBOOL SetBoneDirection(FName BoneName, FRotator BoneTurn, FVector BoneTrans, FLOAT Alpha, INT Space); // 0xd1810
    FLOAT GetBoneDirectionAlpha(FName BoneName);                                            // 0xd1930
    void CopyChannel(INT From, INT To);                                                     // 0xd19a0
    UBOOL SetStartBone(INT Channel, FName BoneName);                                        // 0xd1a00
    UBOOL ApplyBlendParams(INT Channel, FLOAT Alpha, FLOAT InTime, FLOAT OutTime, FName BoneName); // 0xd1a50
    UBOOL SetChannelBone(INT Channel, FName BoneName);                                      // 0xd1a00
    FLOAT GetChannelFrames(INT Channel);                                                    // 0xd1cc0
    FLOAT GetChannelRate(INT Channel);                                                      // 0xd1d00
    DWORD GetBreathingFlags();                                                              // 0xd20a0
    DWORD GetFlags2000();                                                                   // 0xd2160
    DWORD GetFlags4000();                                                                   // 0xd2210
    void ResetBoneWeights();                                                                // 0xd2310
    UBOOL AreFeetApart();                                                                   // 0xd2350
    void SwapMirroredBones();                                                               // 0xd23d0
    FCoords GetMeshCoords(INT BoneIndex, UBOOL bUpdate);                                    // 0xd2410
    FVector GetBonePosition(INT BoneIndex, UBOOL bUpdate);                                  // 0xd24b0
    FRotator GetBoneRotation(INT BoneIndex, INT Space);                                     // 0xd2830
    FRotator GetBoneRotation(FName BoneName, INT Space);                                    // 0xd2940
    FCoords GetBoneCoords(INT BoneIndex, UBOOL bUpdate);                                    // 0xd2570
    INT GetMovementField34(INT Channel);                                                    // 0xd29c0
    UBOOL EnableChannelNotify(INT Channel, UBOOL bEnable);                                  // 0xd2a10
    void ReturnAimAngle(FLOAT &Angle);                                                      // 0xd3780
    void ReturnAimAngles(FLOAT &Yaw, FLOAT &Pitch);                                         // 0xd3800
    void UpdateAimPitch(FLOAT Weight, FLOAT Speed, FLOAT &Pitch);                           // 0xd3980
    void UpdateAimYaw(FLOAT Weight, FLOAT Speed, FLOAT &Yaw);                               // 0xd3a60
    void TurnBoneAboutYawAxis(INT BoneIndex, FLOAT Angle);                                  // 0xd3f00
    void TurnBoneAboutUpAxis(INT BoneIndex, FLOAT Angle);                                   // 0xd3fc0
    void TurnBoneYawUp(INT BoneIndex, FLOAT YawAngle, FLOAT UpAngle);                       // 0xd40a0
    void TurnBoneRollPitch(INT BoneIndex, FLOAT RollAngle, FLOAT PitchAngle);               // 0xd4190
    void TurnBoneRollPitch2(INT BoneIndex, FLOAT RollAngle, FLOAT PitchAngle);              // 0xd42b0
    void TurnBone(INT BoneIndex, FVector Axis, FLOAT Angle);                                // 0xd43d0
    void AimAt(DWORD Flags, const FVector &Target, const FVector &Forward, FLOAT MinYaw, FLOAT MaxYaw, FLOAT MinPitch,
               FLOAT MaxPitch);                                                             // 0xd4be0
    void SetAnimRate(INT Channel, FLOAT AnimRate);                                          // 0xd52b0
    void ForceBackward(INT Channel, UBOOL bBackward);                                       // 0xd5460
    void ForceFrame(INT Channel, FLOAT Frame);                                              // 0xd54a0
    void SetAnimFrame(INT Channel, FLOAT Frame, INT Option);                                // 0xd54d0
    void SetAnimSequence(INT Channel, FName Sequence);                                      // 0xd5670
    void AnimBlendToAlpha(INT Channel, FLOAT TargetAlpha, FLOAT Time, UBOOL bForce);        // 0xd5740
    void AllocateBoneWeights(INT Option);                                                   // 0xec400
    UMeshAnimation *FindAnimSet(FName Sequence);                                            // 0xdad90

    // The set of animations that a channel plays from. The name is invented.
    UMeshAnimation *GetChannelAnimSet(INT Channel);                                         // 0xd1af0

    DECLARE_LAZY_CLASS_IN(USkeletalMeshInstance, L"Engine")
};
#pragma pack(pop)

#endif // CAMPAIGN_MESH_SKELETAL_MESH_H
