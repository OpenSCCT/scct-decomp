// skeletal_mesh.h -- meshes, their skeletons and what each actor keeps for its own copy of a mesh
#ifndef CAMPAIGN_MESH_SKELETAL_MESH_H
#define CAMPAIGN_MESH_SKELETAL_MESH_H

#include "analog_track.h"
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
// The names are invented.
struct FLodMaterial {
    INT unk_0;
    INT MaterialIndex;                      // into Materials
};

class ULodMesh : public UMesh {
public:
    BYTE      unk_5c[0x14];
    TArray<UMaterial *> Materials;          // 0x70
    BYTE      unk_7c[0x18];
    FVector   Scale;                        // 0x94
    FVector   Origin;                       // 0xa0
    FRotator  RotOrigin;                    // 0xac
    BYTE      unk_b8[0x3c];
    TArray<FLodMaterial> LodMaterials;      // 0xf4, the materials that the sections number; the name is invented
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

struct FSkinSection {
    _WORD LodMaterial;                      // into LodMaterials
    BYTE  unk_2[0x86];
};

// Engine.SkeletalMesh: 0x3e0 bytes, 34 virtual functions
class USkeletalMesh : public ULodMesh {
public:
    TArray<FVector>   Points;               // 0x118, the vertices of the reference pose
    BYTE              unk_124[0x24];
    TArray<FMeshBone> RefSkeleton;          // 0x148
    BYTE              unk_154[0x2c];
    TArray<FSkinSection> Sections;          // 0x180, the triangles of one material each; the names are invented
    BYTE              unk_18c[0x84];
    UMeshAnimation   *Animation;            // 0x210, the set used when an instance has none of its own
    INT               PelvisBone;           // 0x214, read by AEPawn::GetPelvinSpineOrigin; the name is invented
    BYTE              unk_218[8];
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
    BYTE unk_18[0x10];
    DWORD Flags;        // 0x28, bit 0: moves the root; the name is invented
    BYTE BlendMode;     // 0x2c, copied to FAnimChannel; the name is invented
    BYTE unk_2d[0x1b];
};

// How the keys of all tracks of an animation are stored. The names are invented.
enum EMotionFlags {
    MOTION_ShortQuats = 1,                  // FCompressedQuat32 in place of FCompressedQuat48
    MOTION_FloatPositions = 2,              // FVector in place of FCompressedPosition
    MOTION_WordTimes = 4                    // _WORD in place of BYTE
};

// The keys of all bones for one animation: 0x3c bytes. The name is invented.
struct FMotionChunk {
    FLOAT TrackTime;                        // 0x0, the last frame; the name is invented
    BYTE  unk_4[4];
    DWORD Flags;                            // 0x8, EMotionFlags; the name is invented
    BYTE  unk_c[0xc];
    TArray<FAnalogTrackSmall> AnimTracks;   // 0x18, one for each bone; the name is invented
    FAnalogTrackSmall RootTrack;            // 0x24, the way the whole actor goes; the name is invented
    TArray<FAnalogTrackSmall> OtherTracks;  // 0x30; the name is invented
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
    // 41: AActor::PlayAnim hands its own parameters on.
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bLoop, UBOOL bBackward,
                           UBOOL bContinueAtFrame, UBOOL bForceMatchFrame, UBOOL bSkipTweenTarget);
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
    // Goes on with Sequence at NewFrame and returns its first notify between the old frame and the new one. The name is
    // invented.
    virtual INT SwitchAnim(FName Sequence, FLOAT NewFrame, INT Channel, UBOOL bLoop);       // 72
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
    BYTE  unk_47[9];
    // For the instance's GetRootMotion. The names are invented.
    FVector  LastRootPosition;              // 0x50
    FVector  LastRootMove;                  // 0x5c
    FRotator LastRootRotation;              // 0x68
    FRotator LastRootTurn;                  // 0x74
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

// Whether aiming turns a bone: 1 byte. The names are invented.
struct FAimedBone {
    BYTE bAimed : 1;
};

// A row of bones that inverse kinematics move together, such as a leg. The names come from the natives of APawn that
// set the members.
struct FIKBone {
    INT   BoneIndex;
    FLOAT Length;                   // to the next bone; the names are invented
};

// Bits of FIKBoneChain::Flags. The names are invented.
enum {
    IKF_Active  = 1,                // the chain is wanted
    IKF_Changed = 2,                // Active was set anew
    IKF_Shown   = 4                 // the chain still moves its bones
};

struct FIKBoneChain {
    BYTE    Flags;                  // 0x0
    BYTE    ChainID;                // 0x1; the name comes from the natives
    BYTE    unk_2[2];
    FLOAT   ActivationTime;         // 0x4, how long the chain takes to come or to go; the name is invented
    FLOAT   FullExtensionDelta;     // 0x8
    TArray<FIKBone> Bones;          // 0xc; the name is invented
    FVector WorldPosDelta;          // 0x18
    FVector WorldPos;               // 0x24
    FVector WorldNormal;            // 0x30
    FLOAT   LowZVal;                // 0x3c
    FLOAT   CollisionZDelta;        // 0x40
    INT     CompFlag;               // 0x44; the name comes from the natives
    FLOAT   BlendVal;               // 0x48
    FLOAT   BlendStart;             // 0x4c; the name is invented
    FLOAT   BlendTarget;            // 0x50
    FLOAT   BlendTime;              // 0x54
    FLOAT   BlendElapsed;           // 0x58; the name is invented
    FLOAT   AnimDiffBlendVal;       // 0x5c; the names of the five members for BlendAnimDiffTo are invented
    FLOAT   AnimDiffBlendStart;     // 0x60
    FLOAT   AnimDiffBlendTarget;    // 0x64
    FLOAT   AnimDiffBlendTime;      // 0x68
    FLOAT   AnimDiffBlendElapsed;   // 0x6c
    FLOAT   FloorDelta;             // 0x70, follows WorldPosDelta.Z; the name is invented
    INT     unk_74;

    FIKBoneChain() { Init(); }

    // Forgets where the chain has to reach. The name is invented.
    __forceinline void ResetTarget()
    {
        WorldPosDelta = GDefaultVector;
        WorldPos = GDefaultVector;
        WorldNormal = GDefaultVector;
        FloorDelta = 0.f;
    }
    void Init();                                                                            // 0xca5b0
    void SetTarget(USkeletalMeshInstance *Instance, const FVector &WorldPosDelta, const FVector &WorldPos,
                   const FVector &Normal);                                                  // 0xca640
    void Activate(USkeletalMeshInstance *Instance, UBOOL bActivate, INT Chain, FLOAT Time); // 0xca720, the name is invented
    void UpdateActive(USkeletalMeshInstance *Instance);                                     // 0xd5860, the name is invented
    __forceinline void UpdateBlend(FLOAT DeltaTime);                                        // the name is invented
    void BlendTo(FLOAT Value, FLOAT Time, bool bForceReset);                                // 0xca690
    void BlendAnimDiffTo(FLOAT Value, FLOAT Time, bool bForceReset);
    void AddBone(USkeletalMeshInstance *Instance, FName BoneName);                          // 0xf26c0
    void AddBoneIndex(USkeletalMeshInstance *Instance, INT BoneIndex);                      // 0xe8920, the name is invented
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
    BYTE                  unk_c0[8];
    TSArray<FQuat>        BoneQuats;        // 0xc8, how each bone is turned against its parent; the name is invented
    TSArray<FMirroredBones> MirroredBones;  // 0xd0
    BYTE                  unk_d8[8];
    TSArray<FVector>      BonePositions;    // 0xe0, the places of the bones at their parents; the name is invented
    BYTE                  unk_e8[0x38];
    TSArray<FIKBoneChain> BoneChains;       // 0x120
    BYTE                  unk_128[0x38];
    UBOOL                 bMirrored;        // 0x160, left and right change places; the name is invented
    BYTE                  unk_164[4];
    TSArray<FCoords>      MeshCoords;       // 0x168, the bones in the space of the mesh; the name is invented
    BYTE                  unk_170[0x18];
    TSArray<FCoords>      BoneCoords;       // 0x188; the name is invented
    BYTE                  unk_190[8];
    INT                   unk_198;
    BYTE                  unk_19c[4];
    FCoords               RootCoords;       // 0x1a0; the name is invented
    BYTE                  unk_1d0[4];
    FLOAT                 StepDamping;      // 0x1d4, how far the hips are moved for the feet to reach the floor
    FLOAT                 StepDampingTarget; // 0x1d8; the name is invented
    BYTE                  unk_1dc[0x98];
    TSArray<FAimedBone>   AimedBones;       // 0x274, one for each bone; the name is invented
    BYTE                  unk_27c[0x2c];
    // How level the floor was below the feet of late, the newest value last. The name follows the native
    // SetNumFeetIKFloorNormal.
    TArray<FLOAT>         FeetIKFloorNormals; // 0x2a8
    BYTE                  unk_2b4[4];
    // How the upper body is turned towards what the pawn aims at. The names are invented. Each pair of angles belongs to
    // one way of aiming; the ways that are not in use return to 0.
    FLOAT                 AimYaw1;          // 0x2b8
    FLOAT                 AimPitch1;        // 0x2bc
    FLOAT                 AimRoll;          // 0x2c0
    FLOAT                 AimPitch2;        // 0x2c4
    FLOAT                 AimYaw2;          // 0x2c8
    FLOAT                 AimYaw3;          // 0x2cc
    FLOAT                 AimPitch3;        // 0x2d0
    FLOAT                 AimYaw4;          // 0x2d4
    FLOAT                 AimPitch4;        // 0x2d8
    FLOAT                 AimYaw5;          // 0x2dc
    FLOAT                 AimPitch5;        // 0x2e0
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
    FLOAT                 AimSpeed;         // 0x344
    FLOAT                 AimReturnSpeed;   // 0x348
    // The way the animation moves its root is taken out of the bones and given to the actor. The names are invented.
    UBOOL                 bRootLocked;      // 0x34c
    BYTE                  unk_350[4];
    FCoords               RootLockCoords;   // 0x354, from the mesh to the world when the root was locked
    FVector               RootMove;         // 0x384, since the last call
    FRotator              RootTurn;         // 0x390

    virtual ~USkeletalMeshInstance() { ConditionalDestroy(); }
    virtual void *GetAnimIndexed(INT Index);                                                // 43, 0xd1b50
    virtual UMaterial *GetMaterial(INT Index, AActor *Owner);                               // 73, 0xd5210
    virtual INT SwitchAnim(FName Sequence, FLOAT NewFrame, INT Channel, UBOOL bLoop);       // 72, 0xdae00
    virtual FMatrix MeshToWorld(UBOOL bIgnorePivot);                                        // 75, 0xd4ef0
    virtual void SetScale(FVector NewScale);                                                // 77, 0xd0910
    virtual void MeshBuildBounds();                                                         // 78, 0xd1e20

    // The names of the functions come from the natives that call them.
    INT MatchRefBone(FName BoneName);                                                       // 0xd0850
    UBOOL ValidateAnimChannel(INT Channel);                                                 // 0xd09c0
    UBOOL IsAnimPastFrame(INT Channel, FLOAT Frame);                                        // 0xd0ba0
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
    void ResetFeetIKFloorNormals();                                                         // 0xd2310
    UBOOL AreFeetApart();                                                                   // 0xd2350
    void UpdateBoneChains(FLOAT DeltaTime);                                                 // 0xf42f0, the name is invented
    void UpdateFeet(FLOAT DeltaTime);                                                       // 0xec5b0, the name is invented
    void UpdateHands(FLOAT DeltaTime);                                                      // 0xd1fb0, the name is invented
    void SaveRootCoords();                                                                  // 0xca3e0, the name is invented
    void SwapMirroredBones();                                                               // 0xd23d0
    FCoords GetMeshCoords(INT BoneIndex, UBOOL bUpdate);                                    // 0xd2410
    FVector GetBonePosition(INT BoneIndex, UBOOL bUpdate);                                  // 0xd24b0
    FRotator GetBoneRotation(INT BoneIndex, INT Space);                                     // 0xd2830
    FRotator GetBoneRotation(FName BoneName, INT Space);                                    // 0xd2940
    FCoords GetBoneCoords(INT BoneIndex, UBOOL bUpdate);                                    // 0xd2570
    FCoords GetBoneCoords(FName BoneName, UBOOL bUpdate);                                   // 0xe1a70
    INT GetMovementField34(INT Channel);                                                    // 0xd29c0
    // Adds a set of animations to those of the instance. The name is that of its caller, AActor::execLinkSkelAnim.
    UBOOL LinkSkelAnim(UMeshAnimation *Anim);                                               // 0xdac30
    UBOOL EnableChannelNotify(INT Channel, UBOOL bEnable);                                  // 0xd2a10
    void ReturnAimAngle(FLOAT &Angle);                                                      // 0xd3780
    void ReturnAimAngles(FLOAT &Yaw, FLOAT &Pitch);                                         // 0xd3800
    void UpdateAimPitch(FLOAT Weight, FLOAT Speed, FLOAT &Pitch);                           // 0xd3980
    void UpdateAimYaw(FLOAT Weight, FLOAT Speed, FLOAT &Yaw);                               // 0xd3a60
    void UpdateAimYawAndPitch(FLOAT Weight, FLOAT Speed, FLOAT &Yaw, FLOAT &Pitch);         // 0xd3c00
    void UpdateAim();                                                                       // 0xd45c0
    void TurnBoneAboutYawAxis(INT BoneIndex, FLOAT Angle);                                  // 0xd3f00
    void TurnBoneAboutUpAxis(INT BoneIndex, FLOAT Angle);                                   // 0xd3fc0
    void TurnBoneYawUp(INT BoneIndex, FLOAT YawAngle, FLOAT UpAngle);                       // 0xd40a0
    void TurnBoneRollPitch(INT BoneIndex, FLOAT RollAngle, FLOAT PitchAngle);               // 0xd4190
    void TurnBoneRollPitch2(INT BoneIndex, FLOAT RollAngle, FLOAT PitchAngle);              // 0xd42b0
    void TurnBone(INT BoneIndex, FVector Axis, FLOAT Angle);                                // 0xd43d0
    void AimAt(DWORD Flags, const FVector &Target, const FVector &Forward, FLOAT MinYaw, FLOAT MaxYaw, FLOAT MinPitch,
               FLOAT MaxPitch);                                                             // 0xd4be0
    void SetAnimRate(INT Channel, FLOAT AnimRate);                                          // 0xd52b0
    void SetBlendAlpha(INT Channel, FLOAT Alpha);                                           // 0xd5310
    FLOAT GetBlendAlpha(INT Channel);                                                       // 0xd5380
    void ForceBackward(INT Channel, UBOOL bBackward);                                       // 0xd5460
    void ForceFrame(INT Channel, FLOAT Frame);                                              // 0xd54a0
    void SetAnimFrame(INT Channel, FLOAT Frame, INT Option);                                // 0xd54d0
    void SetTweenTarget(INT Channel, FLOAT TweenTarget);                                    // 0xd55d0
    void SetAnimSequence(INT Channel, FName Sequence);                                      // 0xd5670
    void AnimBlendToAlpha(INT Channel, FLOAT TargetAlpha, FLOAT Time, UBOOL bForce);        // 0xd5740
    void ClearTagAnim(FName Tag);                                                           // 0xdaa70
    INT GetNumDummyAttachs(const FName &AnimName);                                          // 0xdb430
    void SetNumFeetIKFloorNormal(INT Num);                                                  // 0xec400
    void AddFeetIKFloorNormal(FLOAT NormalZ);                                               // 0xec450, the name is invented
    FLOAT GetFeetIKFloorNormal();                                                           // 0xec4f0, the name is invented
    UMeshAnimation *FindAnimSet(FName Sequence);                                            // 0xdad90

    // Places in one space given in another. The object is not used. The names are invented.
    FCoords CoordsFromSpace(const FCoords &Coords, const FCoords &Space);                   // 0xc9810
    FCoords CoordsToSpace(const FCoords &Coords, const FCoords &Space);                     // 0xc98a0
    FCoords PivotCoordsFromSpace(const FCoords &Coords, const FCoords &Pivot, const FCoords &Space); // 0xc9980
    FCoords PivotCoordsToSpace(const FCoords &Coords, const FCoords &Pivot, const FCoords &Space);   // 0xc99c0
    void ResetRootBone();                                                                   // 0xd3580
    // The names of these seven are invented.
    FLOAT GetTrackTime(UBOOL bBackward, UBOOL bLooping, FLOAT Frame, FLOAT LastFrame, FLOAT TrackTime); // 0xd8b30
    void GetTrackKey(const FAnalogTrackSmall &Track, FLOAT TrackTime, FLOAT Time, FQuat &Quat, FVector &Position,
                     UBOOL bShortQuats, UBOOL bFloatPositions, UBOOL bWordTimes);           // 0xe5270
    bool GetRootPlace(FName Sequence, FLOAT Fraction, FVector &Position, FQuat &Quat);      // 0xe57c0
    UBOOL GetRootTrack(FVector &Position, FRotator &Rotation, INT Channel);                 // 0xecc10
    UBOOL GetRootTrackStart(FVector &Position, FRotator &Rotation, INT Channel);            // 0xecd20
    UBOOL GetRootMotion(FVector &Move, FRotator &Turn, UBOOL bUpdate, UBOOL bInWorld, INT Unused); // 0xecdd0
    UBOOL GetRootMotionFromStart(FVector &Move, FRotator &Turn);                            // 0xed290
    INT LockRootTrack(UBOOL bLock);                                                         // 0xed480
    UBOOL GetOtherTrack(BYTE Moment, INT Index, FVector &Position, FRotator &Rotation, FQuat &Quat, FLOAT &Alpha,
                        UBOOL &bBackward, INT Channel);                                     // 0xed730, the name is invented

    // The set of animations that a channel plays from. The name is invented.
    UMeshAnimation *GetChannelAnimSet(INT Channel);                                         // 0xd1af0

    DECLARE_LAZY_CLASS_IN(USkeletalMeshInstance, L"Engine")
};
#pragma pack(pop)

FArchive &operator<<(FArchive &Ar, FCoords &Coords);                                        // 0xc8680
FArchive &operator<<(FArchive &Ar, FBoneControl &Control);                                  // 0xca160
FArchive &operator<<(FArchive &Ar, FBoneScaler &Scaler);                                    // 0xce120

#endif // CAMPAIGN_MESH_SKELETAL_MESH_H
