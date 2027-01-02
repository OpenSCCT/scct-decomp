// skeletal_views.h -- skeletal meshes and their instances with the members that the code of this folder needs
//
// VIEW: all classes here are those of mesh/skeletal_mesh.h with more members known, to be joined with that header.
#ifndef CAMPAIGN_MESH_SKELETAL_VIEWS_H
#define CAMPAIGN_MESH_SKELETAL_VIEWS_H

#include "analog_views.h"
#include "skeletal_records.h"
#include "../core/map_template.h"
#include "../core/mem_cache.h"
#include "../level/primitive.h"
#include "../render/vertex_streams.h"

// VIEW: part of FCoords, to be joined with math/core_math.h: a place whose axes lie along those of the world.
inline FCoords::FCoords(const FVector &InOrigin)
    : Origin(InOrigin), XAxis(1.f, 0.f, 0.f), YAxis(0.f, 1.f, 0.f), ZAxis(0.f, 0.f, 1.f)
{
}

class UMaterial;
class hkRigidBody;
class FRenderInterface;
class FLevelSceneNode;
struct FMorpher;
struct FSkeletonPose;
struct FHumanIKCharacter;
struct FHumanIKScene;
class UTexture;
class UMeshAnimation;
class UAnimNotify;
class UMeshInstance;
class USkeletalMeshInstance;

enum { INDEX_NONE = -1 };

// Engine.Mesh: 0x5c bytes, 34 virtual functions
class UMesh : public UPrimitive {
public:
    UMeshInstance *DefaultInstance;         // 0x54, the copy for no actor in particular
    BYTE           unk_58;
    BYTE           unk_59;
    BYTE           unk_5a;
    BYTE           unk_5b;

    UMesh() : DefaultInstance(0), unk_58(0), unk_59(0), unk_5a(0) {}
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

// A corner of a triangle: 0xc bytes. The name is invented.
struct FSkinWedge {
    _WORD VertexIndex;
    BYTE  unk_2[0xa];
};

class ULodMesh : public UMesh {
public:
    INT       Revision;                     // 0x5c, of the stored mesh; the name is invented
    INT       unk_60;
    TArray<BYTE> unk_64;
    TArray<UMaterial *> Materials;          // 0x70
    TArray<BYTE> unk_7c;
    TArray<BYTE> unk_88;
    FVector   Scale;                        // 0x94
    FVector   Origin;                       // 0xa0
    FRotator  RotOrigin;                    // 0xac
    TArray<BYTE> unk_b8;
    TArray<BYTE> unk_c4;
    TArray<BYTE> unk_d0;
    TArray<BYTE> unk_dc;
    TArray<FSkinWedge> Wedges;              // 0xe8, the corners of the triangles; the name is invented
    TArray<FLodMaterial> LodMaterials;      // 0xf4, the materials that the sections number; the name is invented
    FLOAT     LodRadius;                    // 0x100, 5/128 of the scaled bounding sphere; the name is invented
    BYTE      unk_104[0x14];

    ULodMesh();                                                                             // 0xf2ff0
    virtual ~ULodMesh() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(ULodMesh, L"Engine")
};

// A bone of the reference skeleton: 0x40 bytes
struct FMeshBone {
    FName   Name;
    BYTE    unk_4[0x14];
    FVector Position;                       // 0x18, relative to the parent; the name is invented
    BYTE    unk_24[0x10];
    INT     ParentIndex;                    // 0x34
    BYTE    unk_38[8];
};

// 0x10 bytes that an animation keeps for its steps (0xeb070). The name is invented.
struct FPlacedNumber { INT unk_0[4]; };

// A bone as a set of animations names it: 0xc bytes. The name is invented.
struct FAnimBone {
    FName Name;
    BYTE  unk_4[8];
};

// One shape of the face in a set of animations: 0x14 bytes. The names are invented.
struct FMorphSource {
    void *Source;
    BYTE  unk_4[4];
    INT   Data[3];                          // 0x8
};

// The vertices of a skeletal mesh on their way to the device: 0x30 bytes (table 0x110cfa3c). A caller may limit how many are
// used. The names are those of the same class of Versus (render/vertex_stream_data.cpp), where they are invented.
#pragma pack(push, 4)
class FSkinVertexStream : public FVertexStream {
public:
    INT                 unk_14;
    TArray<FSkinVertex> Vertices;           // 0x18
    INT                 Revision;           // 0x24
    UBOOL               bLimited;           // 0x28
    INT                 VertexLimit;        // 0x2c

    FSkinVertexStream()
    {
        unk_14 = 0;
        CacheId = MakeCacheID(GNextCacheId, CID_BspVertexStream);
        Revision = 0;
        bLimited = 0;
    }
    virtual INT  GetRevision();                                                             // 0xeac80
    virtual INT  GetStride();                                                               // 0xeaca0
    virtual INT  GetSize();                                                                 // 0xeac90
    virtual void GetStreamData(void *Dest, INT First, INT Count);                           // 0xead00
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);                            // 0xead40
    virtual INT  GetNumVertices();                                                          // 0xeacb0
    virtual INT  LimitVertices(INT Count);                                                  // 0xeacd0
};
#pragma pack(pop)

// The triangles of a mesh that share a material: 0x88 bytes. The names are invented.
struct FSkinSection {
    _WORD             LodMaterial;          // 0x0, into LodMaterials
    _WORD             unk_2;
    _WORD             unk_4;
    _WORD             unk_6;
    _WORD             unk_8;
    _WORD             unk_a;
    _WORD             unk_c;
    _WORD             unk_e;
    _WORD             unk_10;
    _WORD             unk_12;
    INT               unk_14;
    TMap<BYTE, BYTE>  BonePalette;          // 0x18, the place of each bone on the device
    FSkinVertexStream Stream;               // 0x2c
    FRawIndexBuffer   IndexBuffer;          // 0x5c

    FSkinSection();                                                                         // 0xfd280
    ~FSkinSection();                                                                        // 0xf3640
};

// The sections of a mesh as old packages have them: 0x3c bytes. The name is invented.
struct FSkinLevel {
    INT                  unk_0;
    FRawIndexBuffer      IndexBuffer;       // 0x4
    TArray<FSkinSection> Sections;          // 0x30

    FSkinLevel();                                                                           // 0x100c30
    ~FSkinLevel();                                                                          // 0x100c50
};

// A list of numbers with one more number: 0x10 bytes. The name is invented.
struct FNumberedList {
    TArray<_WORD> Numbers;
    INT           unk_c;
};

// How the bones lie in every frame of a recorded movement: 0x28 bytes. The names are invented, the allocations are named
// "CBonePosition".
struct FBoneRecording {
    INT             NumBones;               // 0x0
    INT             NumFrames;              // 0x4
    TArray<FString> BoneNames;              // 0x8
    FString         Title;                  // 0x14
    INT             unk_20;
    FPlaceAndTurn **Frames;                 // 0x24

    FBoneRecording();                                                                       // 0x1d0480
    void Load(const TCHAR *FileName);                                                       // 0x1d0710, the name is invented
    ~FBoneRecording();                                                                      // 0x1d04a0
};

// A named place of 0x14 bytes (0xe8ce0). The name is invented.
struct FNamedSpot       { BYTE unk_0[0x14]; };

// A list of 0x10-byte elements. The name is invented.
struct FEightWordList {
    TArray<FEightWords> List;
};

// A reference to an object of the physics library: 4 bytes.
struct FPoseNumber {
    hkRigidBody *Object;

    FPoseNumber() : Object(0) {}
};

// Up to four bones with their weights: 0x30 bytes. The names are invented.
struct FBoneWeights {
    INT   Bones[4];
    BYTE  unk_10[0x10];
    FLOAT Weights[4];
};

// Engine.SkeletalMesh: 0x3e0 bytes, 34 virtual functions
class USkeletalMesh : public ULodMesh {
public:
    TArray<FVector>   Points;               // 0x118, the vertices of the reference pose
    TArray<FVector>   unk_124;
    TArray<FVector>   unk_130;
    TArray<FVector>   unk_13c;
    TArray<FMeshBone> RefSkeleton;          // 0x148
    TArray<INT>       unk_154;
    TArray<INT>       unk_160;
    TArray<INT>       unk_16c;
    FMorpher         *Morpher;              // 0x178, owned; the name follows the tag "MorpherAllocation"
    INT               unk_17c;
    TArray<FSkinSection> Sections;          // 0x180, the triangles of one material each; the names are invented
    FSkinVertexStream Stream;               // 0x18c
    FRawIndexBuffer   IndexBuffer;          // 0x1bc
    INT               unk_1e8;
    TArray<FNumberedList> unk_1ec;
    TArray<FWordPair> unk_1f8;
    TArray<FBoneWeights> VertexWeights;     // 0x204, the bones that each of Points follows; the name is invented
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
    BYTE              unk_260[0x20];
    INT               LegBone1;             // 0x280, one of six bones that IsFixedBone knows; the names are invented
    INT               LegBone2;             // 0x284
    BYTE              unk_288[0xc];
    INT               AimBone8;             // 0x294
    BYTE              unk_298[0x20];
    INT               LegBone3;             // 0x2b8
    INT               LegBone4;             // 0x2bc
    INT               AimBone9;             // 0x2c0
    INT               AimBone10;            // 0x2c4
    BYTE              unk_2c8[0x28];
    INT               LegBone5;             // 0x2f0
    INT               LegBone6;             // 0x2f4
    TArray<FNumberedPoint> Spots;           // 0x2f8, points beside bones; the name is invented
    TArray<FNamedSpot> unk_304;
    TArray<FFourNumbers> unk_310;
    TArray<FNumberedVectors> RagdollBoxes;  // 0x31c
    TArray<FRagdollHinge> RagdollHinges;    // 0x328
    TArray<FRagdollJoint> RagdollJoints;    // 0x334
    TArray<FNumberPair> unk_340;
    TArray<FNumberPair2> unk_34c;
    FBoneRecording    Recording;            // 0x358
    TArray<FRagdollBody> unk_380;
    TArray<FEightWordList> unk_38c;
    TArray<FCoords>   unk_398;
    TArray<FEightWords> unk_3a4;
    // Other names that a bone answers to, side by side with the names of the bones. The names are invented.
    TArray<FName>     TagAliases;           // 0x3b0
    TArray<FName>     TagNames;             // 0x3bc
    TArray<FCoords>   TagCoords;            // 0x3c8, how each lies at its bone; the name is invented
    FLOAT             unk_3d4;              // a random number at first
    INT               unk_3d8;              // a random number at first
    INT               unk_3dc;              // 1 at first

    USkeletalMesh();                                                                        // 0x100d90
    void LoadRecording(FString FileName);                                                   // 0xe0ea0, the name is invented
    void GetAttachmentCoords(AActor *Attachment, const FCoords &RootCoords, const FCoords &Pivot, const FCoords &Place,
                             FCoords &Result, BYTE bAttachmentPlace);                       // 0xca270, the name is invented
    UBOOL MoveAttachment(AActor *Owner, AActor *Attachment, FName Tag, BYTE bAttachmentPlace); // 0xdc0a0, the name is invented
    virtual ~USkeletalMesh();                                                               // 0x101090
    virtual void Destroy();                                                                 // 9, 0xca090
    virtual FBox GetRenderBoundingBox(const AActor *Owner);                                 // 26, 0xdaf80
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);                           // 27, 0xdb200
    virtual FBox GetCollisionBoundingBox(const AActor *Owner);                              // 28, 0xdb3b0

    // The names of the functions are invented.
    FCoords GetReferenceCoords(INT BoneIndex);                                              // 0xd34f0
    UBOOL LoadMorpher(UMeshAnimation *Source);                                              // 0xd57c0, the name is invented
    UBOOL GetTagCoords(FName Tag, USkeletalMeshInstance *Instance, FCoords &BoneCoords, FCoords &Coords); // 0xdbf40
    void GetChildBones(INT BoneIndex, TArray<INT> &Children);                               // 0xe1bd0
    void UpdateSpots(USkeletalMesh *SkeletalMesh, USkeletalMeshInstance *Instance);         // 0xe1c60, the name is invented
    void EmptyHitShapes();                                                                  // 0xe7dd0
    void EmptyRagdoll();                                                                    // 0xe7e60
    UBOOL SetTag(FName Alias, FName BoneName, const FCoords &Coords);                              // 0xe4fa0
    void ClearTags();                                                                       // 0xe5050
    void BuildBonePalette(INT SectionIndex);                                                // 0xe7f40
    FName GetBoneName(INT BoneIndex);                                                       // 0xd4ea0
    INT FindBone(FName BoneName);                                                           // 0xd4ec0
    INT FindMorph(INT Index, FLOAT Time);                                                   // 0xca0d0
    INT GetMorphSize();                                                                     // 0xca0f0
    void CollectStreamedTextures(TArray<UTexture *> &Textures);                                             // 0xd4e70

    DECLARE_LAZY_CLASS_IN(USkeletalMesh, L"Engine")
};

// Something that happens at a certain time of an animation: 0x10 bytes. The names are invented.
struct FMeshAnimNotify {
    FLOAT        Time;                      // 0x0, as a part of the animation
    FName        Function;                  // 0x4, a script function of the actor
    FName        unk_8;
    UAnimNotify *Object;                    // 0xc

    FMeshAnimNotify() : Time(0.f), Function((EName)0), unk_8((EName)0), Object(0) {}
};

// One animation of a set: 0x48 bytes. The name is invented.
struct FAnimSequence {
    FName           Name;                   // 0x0
    TArray<FName>   Groups;                 // 0x4; the name is invented
    INT             StartFrame;             // 0x10; the name is a guess
    INT             NumFrames;              // 0x14, read by AActor::execGetAnimNumFrame
    FLOAT           Rate;                   // 0x18, frames per second; the name is invented
    TArray<FMeshAnimNotify> Notifies;       // 0x1c; the name is invented
    DWORD           Flags;                  // 0x28, bit 0: moves the root; the name is invented
    BYTE            BlendMode;              // 0x2c, copied to FAnimChannel; the name is invented
    BYTE            unk_2d;
    TArray<FPlacedNumber> unk_30;
    TArray<FPlacedNumber> unk_3c;

    ~FAnimSequence();                                                                       // 0xe4e20
    void PostLoad(UObject *Outer);                                                          // 0x16bbf0, the name is invented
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

    ~FMotionChunk();                                                                        // 0xebb20
};

// Engine.MeshAnimation: 27 virtual functions. Its members are still open.
// Numbers that belong to a set of animations: 0x3c bytes. The name is invented.
struct FAnimSettings {
    INT   unk_0[10];
    FLOAT unk_28;                           // 1 at first
    INT   unk_2c[4];

    FAnimSettings();                                                                        // 0x103260
};

class UMeshAnimation : public UObject {
public:
    INT                   unk_28;
    TArray<FAnimBone>     Bones;            // 0x2c; the name is invented
    TArray<FMotionChunk>  Movements;        // 0x38, one for each of Sequences; the name is invented
    TArray<FAnimSequence> Sequences;        // 0x44; the name is invented
    FAnimSettings        *Settings;         // 0x50, made by MakeSettings; the name is invented
    INT                   NumMorphs;        // 0x54; the names of the two are invented
    FMorphSource         *Morphs;           // 0x58

    UMeshAnimation();                                                                       // 0xfe740
    virtual void PostLoad();                                                                // 0xd0370
    virtual void Serialize(FArchive &Ar);                                                   // 10, 0xfe800
    virtual ~UMeshAnimation() { ConditionalDestroy(); }
    static void InternalConstructor(void *Place);                                           // 0x100320
    virtual FAnimSequence *GetAnimSequence(FName Name);                                     // 24, 0xfe780
    virtual void MakeSettings();                                                            // 25, 0x103210; the name is invented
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
    virtual void Render(FLevelSceneNode *SceneNode, void *Lights, FRenderInterface *RI);   // 38; the name is invented
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    // 41: AActor::PlayAnim hands its own parameters on.
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bLoop, UBOOL bBackward,
                           UBOOL bContinueAtFrame, UBOOL bForceMatchFrame, UBOOL bSkipTweenTarget);
    virtual INT GetAnimCount();                                                             // 42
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
    // What a pawn keeps of the animations while it has no instance. The names of the two are invented.
    virtual void SaveAnimState();                                                           // 65
    virtual void RestoreAnimState();                                                        // 66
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
    virtual void GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, void *Vertices, INT Stride, INT &NumBones,
                          INT Option);                                                      // 74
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
    virtual void GetMeshVerts(AActor *InOwner, FVector *Out, INT Stride, INT &Count);       // 79

    TArray<UMaterial *> &GetMaterials() { return ((ULodMesh *)GetMesh())->Materials; }

    DECLARE_LAZY_CLASS_IN(ULodMeshInstance, L"Engine")
};
#pragma pack(pop)

// The time that FrameTime is compared with. The name is invented.
extern SQWORD GFrameTime;                   // 0x111c8b38

// One channel of an instance: 0x80 bytes. Channel 0 moves the whole body, the others are blended over it.
struct FAnimChannel {
    FName AnimSequence;                     // 0x00
    FName unk_4;
    FLOAT AnimRate;                         // 0x08
    FLOAT AnimFrame;                        // 0x0c
    FLOAT AnimLast;                         // 0x10, the last frame; the name is invented
    FLOAT unk_14;
    FLOAT ForcedFrame;                      // 0x18; the name is invented
    FLOAT unk_1c;
    FLOAT unk_20;
    FLOAT OrigRate;                         // 0x24, frames per second over the number of frames
    union {
        DWORD Flags;                        // 0x28, all of the following at once
        struct {
            DWORD unk_28_0 : 1;
            DWORD bLooping : 1;                     // the name is a guess
            DWORD unk_28_2 : 2;
            DWORD bBackward : 1;
            DWORD bNotifyDisabled : 1;
            DWORD unk_28_6 : 1;
            DWORD bPaused : 1;
            DWORD unk_28_8 : 1;
            DWORD unk_28_9 : 1;
            DWORD bBlending : 1;
            DWORD unk_28_b : 21;
        };
    };
    FLOAT StartFrame;                       // 0x2c; the name is invented
    FLOAT BlendAlpha;                       // 0x30
    FLOAT BlendInTime;                      // 0x34
    FLOAT BlendOutTime;                     // 0x38
    FLOAT BlendTime;                        // 0x3c
    FLOAT BlendTarget;                      // 0x40
    BYTE  AnimSet;                          // 0x44, an index into AnimSets
    BYTE  BlendMode;                        // 0x45; the name is invented
    BYTE  StartBone;                        // 0x46
    BYTE  unk_47;
    INT   unk_48;
    FName unk_4c;
    // For the instance's GetRootMotion. The names are invented.
    FVector  LastRootPosition;              // 0x50
    FVector  LastRootMove;                  // 0x5c
    FRotator LastRootRotation;              // 0x68
    FRotator LastRootTurn;                  // 0x74

    FAnimChannel();                                                                         // 0xcde90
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
    FIKBone *GetBone(INT Index);                                                            // 0xd5af0, the name is invented
    FIKBone *FindBone(INT BoneIndex);                                                       // 0xd5b10, the name is invented
};

// Which bone of a set of animations moves which bone of a mesh: 0x10 bytes. The names are invented.
struct FAnimLink {
    TSArray<INT>    BoneMap;                // -1 for a bone that the animations do not know
    UMeshAnimation *Animation;
    USkeletalMesh  *Mesh;

    FAnimLink() {}
};

// The triangles that an instance draws in place of a section: 0x30 bytes. The name is invented.
struct FSkinStream {
    _WORD           unk_0;
    _WORD           unk_2;
    FRawIndexBuffer IndexBuffer;            // 0x4

    FSkinStream()
    {
        unk_0 = 0;
        unk_2 = 0;
    }
};

// Elements of the arrays of an instance whose size alone is known. All names are invented.
struct FCachedPlace { INT unk_0[8]; };
// A body of the ragdoll with its kind: 8 bytes (0xca470).
struct FPoseFrame {
    BYTE         Kind;
    hkRigidBody *Body;

    FPoseFrame() : Body(0) {}
};
struct FPoseVector  { FLOAT unk_0[4]; };
struct FPoseQuat    { FLOAT unk_0[4]; };
struct FPoseChannel { INT unk_0[2]; };
struct FPoseState   { INT unk_0[18]; };

// VIEW: part of TSArray, to be joined with core/containers.h: the copy of an array without capacity, which retail keeps out
// of line (0xdc6d0 and others).
template<class T> class TCopiedSArray : public TSArray<T> {
public:
    TCopiedSArray &operator=(const TCopiedSArray &Other);
};

// Engine.SkeletalMeshInstance: 0x39c bytes, 80 virtual functions
#pragma pack(push, 4)
class USkeletalMeshInstance : public ULodMeshInstance {
public:
    TCopiedSArray<UMeshAnimation *> AnimSets;     // 0x78
    TCopiedSArray<FAnimLink> AnimLinks;        // 0x80, one for each of AnimSets; the name is invented
    INT                   unk_88;
    TCopiedSArray<FSkinStream> SkinStreams;      // 0x8c; the name is invented
    TCopiedSArray<FAnimChannel> Channels;         // 0x94
    TCopiedSArray<FBoneScaler> Scalers;          // 0x9c
    TCopiedSArray<FBoneControl> BoneAdjustments;  // 0xa4
    TCopiedSArray<FBoneControl> BoneDirections;   // 0xac
    TCopiedSArray<FTagAnim> TagAnims;         // 0xb4
    INT                   NotifyChannel;    // 0xbc, read by AActor::execGetNotifyChannel
    INT                   NotifyObject;     // 0xc0
    INT                   unk_c4;
    TArray<FQuat>         BoneQuats;        // 0xc8, how each bone is turned against its parent; the name is invented
    TArray<FQuat>         unk_d4;
    TArray<FVector>       BonePositions;    // 0xe0, the places of the bones at their parents; the name is invented
    TArray<FVector>       unk_ec;
    TArray<BYTE>          unk_f8;
    INT                   unk_104;
    FName                 unk_108;
    UObject              *unk_10c;
    FLOAT                 unk_110;
    FLOAT                 unk_114;
    FLOAT                 unk_118;
    FName                 unk_11c;
    TCopiedSArray<FIKBoneChain> BoneChains;       // 0x120
    FCoords               unk_128;
    INT                   unk_158;
    BYTE                  unk_15c[4];
    UBOOL                 bMirrored;        // 0x160, left and right change places; the name is invented
    INT                   unk_164;
    TArray<FCoords>       MeshCoords;       // 0x168, the bones in the space of the mesh; the name is invented
    FLOAT                 BodyTurn;         // 0x174, follows BodyTurnTarget; the names of the two are invented
    FLOAT                 BodyTurnTarget;   // 0x178
    TArray<FCachedPlace>  unk_17c;
    TArray<FCoords>       BoneCoords;       // 0x188; the name is invented
    TArray<FVector>       unk_194;
    FCoords               RootCoords;       // 0x1a0; the name is invented
    INT                   unk_1d0;
    FLOAT                 StepDamping;      // 0x1d4, how far the hips are moved for the feet to reach the floor
    FLOAT                 StepDampingTarget; // 0x1d8; the name is invented
    FVector               unk_1dc;
    INT                   unk_1e8;
    BYTE                  unk_1ec[8];
    TArray<INT>           unk_1f4;
    SQWORD                SpotTime;         // 0x200, when Spots were last computed; the names of the two are invented
    TArray<FVector>       Spots;            // 0x208, where the mesh's Spots are in the world
    TArray<FPoseFrame>    unk_214;
    TArray<FPoseNumber>   unk_220;
    TArray<FPoseNumber>   unk_22c;
    TArray<FPoseVector>   unk_238;
    TArray<FPoseQuat>     unk_244;
    TArray<FPoseChannel>  unk_250;
    TArray<FPoseState>    unk_25c;
    TArray<INT>           unk_268;
    TArray<BYTE>          AimedBones;       // 0x274, one for each bone (FAimedBone); the name is invented
    FHumanIKCharacter    *Character;        // 0x280, given back to the scene; the names of the three are invented
    FHumanIKScene        *CharacterState;   // 0x284, the same
    FSkeletonPose        *Pose;             // 0x288, owned
    INT                   unk_28c;
    FVector               unk_290;
    FVector               unk_29c;
    // How level the floor was below the feet of late, the newest value last. The name follows the native
    // SetNumFeetIKFloorNormal.
    TArray<FLOAT>         FeetIKFloorNormals; // 0x2a8
    INT                   unk_2b4;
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
    FVector               unk_314;
    FVector               unk_320;
    FVector               AimYawAxis;       // 0x32c
    FVector               AimRollAxis;      // 0x338
    FLOAT                 AimSpeed;         // 0x344
    FLOAT                 AimReturnSpeed;   // 0x348
    // The way the animation moves its root is taken out of the bones and given to the actor. The names are invented.
    UBOOL                 bRootLocked;      // 0x34c
    INT                   unk_350;
    FCoords               RootLockCoords;   // 0x354, from the mesh to the world when the root was locked
    FVector               RootMove;         // 0x384, since the last call
    FRotator              RootTurn;         // 0x390

    USkeletalMeshInstance();                                                                // 0xffa40
    virtual ~USkeletalMeshInstance() { ConditionalDestroy(); }
    virtual void Destroy();                                                                 // 9, 0xca010
    virtual INT GetAnimCount();                                                             // 42, 0xdac70, the name is a guess
    virtual void *GetAnimIndexed(INT Index);                                                // 43, 0xd1b50
    virtual void Serialize(FArchive &Ar);                                                   // 10, 0xfe850
    virtual void SetActor(AActor *NewOwner);                                                // 33, 0x100cb0
    virtual UMaterial *GetMaterial(INT Index, AActor *Owner);                               // 73, 0xd5210
    virtual INT SwitchAnim(FName Sequence, FLOAT NewFrame, INT Channel, UBOOL bLoop);       // 72, 0xdae00
    virtual FMatrix MeshToWorld(UBOOL bIgnorePivot);                                        // 75, 0xd4ef0
    virtual void SetScale(FVector NewScale);                                                // 77, 0xd0910
    virtual void MeshBuildBounds();                                                         // 78, 0xd1e20
    virtual void Render(FLevelSceneNode *SceneNode, void *Lights, FRenderInterface *RI);    // 38, 0xf5200
    virtual void SaveAnimState();                                                           // 65, 0xf26f0
    virtual void RestoreAnimState();                                                        // 66, 0xf27b0
    virtual void GetMeshVerts(AActor *InOwner, FVector *Out, INT Stride, INT &Count);       // 79, 0xfe2e0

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

    void UpdateAnimLinks();                                                                 // 0xdab80, the name is invented
    void GetSkinCoords(USkeletalMesh *SkinMesh, TArray<FCoords> &Result);                   // 0xe8150, the name is invented
    void SetBoneConstants(FRenderInterface *RI, USkeletalMesh *SkinMesh, INT SectionIndex,
                          TArray<FCoords> &SkinCoords);                                     // 0xe84b0, the name is invented
    void FreeUpperBodyTracks();                                                             // 0xe5120, the name is invented
    void GetBonePlaces(TArray<FVector> &Places, TArray<INT> &Parents);                      // 0xdb520, the name is invented
    void UpdateBodyTurn(FLOAT DeltaTime);                                                   // 0xda9d0, the name is invented
    UBOOL IsFixedBone(INT BoneIndex);                                                       // 0xc97b0, the name is invented
    UBOOL GetChannelFlag8(INT Channel);                                                     // 0xd0c50, the name is invented
    UBOOL IsAnimPaused(INT Channel);                                                        // 0xd0cc0, the name is invented
    FLOAT GetStartFrame(INT Channel);                                                       // 0xd0e00, the name is invented
    FCoords ApplyPivotTo(const FCoords &Coords, const FCoords &Pivot);                      // 0xc9940, the name is invented
    FCoords ApplyPivotInverseTo(const FCoords &Coords, const FCoords &Pivot);               // 0xc9960, the name is invented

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

// Engine.AnimInfo: 0x2cc bytes, 24 virtual functions. Keeps the state of an instance while the actor has none. The members
// are those of USkeletalMeshInstance.
class UAnimInfo : public UObject {
public:
    TCopiedSArray<UMeshAnimation *> AnimSets;     // 0x28
    TCopiedSArray<FAnimLink> AnimLinks;        // 0x30
    INT                   unk_38;
    TCopiedSArray<FAnimChannel> Channels;         // 0x3c
    TCopiedSArray<FBoneScaler> Scalers;          // 0x44
    TCopiedSArray<FBoneControl> BoneAdjustments;  // 0x4c
    TCopiedSArray<FBoneControl> BoneDirections;   // 0x54
    TCopiedSArray<FTagAnim> TagAnims;         // 0x5c, neither kept nor saved
    INT                   NotifyChannel;    // 0x64
    INT                   unk_68;
    TArray<FQuat>         BoneQuats;        // 0x6c
    TArray<FQuat>         unk_78;
    TArray<FVector>       BonePositions;    // 0x84
    TArray<FVector>       unk_90;
    TArray<BYTE>          unk_9c;
    INT                   unk_a8;
    FName                 unk_ac;
    UObject              *unk_b0;
    FLOAT                 unk_b4;
    FLOAT                 unk_b8;
    FLOAT                 unk_bc;
    FName                 unk_c0;
    TCopiedSArray<FIKBoneChain> BoneChains;       // 0xc4
    INT                   unk_cc;
    UBOOL                 bMirrored;        // 0xd0
    INT                   unk_d4;
    TArray<FCoords>       MeshCoords;       // 0xd8
    FLOAT                 BodyTurn;         // 0xe4
    FLOAT                 BodyTurnTarget;   // 0xe8
    TArray<FCachedPlace>  unk_ec;
    TArray<FCoords>       BoneCoords;       // 0xf8
    TArray<FVector>       unk_104;
    FCoords               RootCoords;       // 0x110
    INT                   unk_140;
    FLOAT                 StepDamping;      // 0x144
    FLOAT                 StepDampingTarget; // 0x148
    BYTE                  unk_14c[0xc];
    INT                   unk_158;
    INT                   unk_15c;
    TArray<FLOAT>         FeetIKFloorNormals; // 0x160
    INT                   unk_16c;
    FVector               unk_170;
    FVector               unk_17c;
    FLOAT                 AimYaw1;          // 0x188
    FLOAT                 AimPitch1;        // 0x18c
    FLOAT                 AimRoll;          // 0x190
    FLOAT                 AimPitch2;        // 0x194
    FLOAT                 AimYaw2;          // 0x198
    FLOAT                 AimYaw3;          // 0x19c
    FLOAT                 AimPitch3;        // 0x1a0
    FLOAT                 AimYaw4;          // 0x1a4
    FLOAT                 AimPitch4;        // 0x1a8
    FLOAT                 AimYaw5;          // 0x1ac
    FLOAT                 AimPitch5;        // 0x1b0
    FLOAT                 AimDeltaTime;     // 0x1b4
    DWORD                 AimFlags;         // 0x1b8
    FLOAT                 AimMinYaw;        // 0x1bc
    FLOAT                 AimMaxYaw;        // 0x1c0
    FLOAT                 AimMinPitch;      // 0x1c4
    FLOAT                 AimMaxPitch;      // 0x1c8
    FVector               AimTarget;        // 0x1cc
    FVector               AimForward;       // 0x1d8
    FVector               unk_1e4;
    FVector               unk_1f0;
    FVector               AimYawAxis;       // 0x1fc
    FVector               AimRollAxis;      // 0x208
    FLOAT                 AimSpeed;         // 0x214
    FLOAT                 AimReturnSpeed;   // 0x218
    UBOOL                 bRootLocked;      // 0x21c
    INT                   unk_220;
    FCoords               RootLockCoords;   // 0x224
    FVector               RootMove;         // 0x254
    FRotator              RootTurn;         // 0x260
    TArray<FPoseFrame>    unk_26c;
    TArray<FPoseNumber>   unk_278;
    TArray<FPoseNumber>   unk_284;
    TArray<FPoseVector>   unk_290;
    TArray<FPoseQuat>     unk_29c;
    TArray<FPoseChannel>  unk_2a8;
    TArray<FPoseState>    unk_2b4;
    TArray<BYTE>          AimedBones;       // 0x2c0

    UAnimInfo();                                                                            // 0x100430
    virtual ~UAnimInfo();                                                                   // 0x1005e0
    virtual void Serialize(FArchive &Ar);                                                   // 10, 0xff440
    // The names of the two are invented.
    void SaveInstance(USkeletalMeshInstance *Instance);                                     // 0xfea60
    void RestoreInstance(USkeletalMeshInstance *Instance);                                  // 0xfef50

    DECLARE_LAZY_CLASS_IN(UAnimInfo, L"Engine")
};

FArchive &operator<<(FArchive &Ar, FCoords &Coords);                                        // 0xc8680
FArchive &operator<<(FArchive &Ar, FBoneControl &Control);                                  // 0xca160
FArchive &operator<<(FArchive &Ar, FBoneScaler &Scaler);                                    // 0xce120

// How an archive stores the arrays of an instance. All of them are instances of the templates in core/array_archive.h.
FArchive &operator<<(FArchive &Ar, TSArray<UMeshAnimation *> &Array);                       // 0xdc620
FArchive &operator<<(FArchive &Ar, TSArray<FAnimLink> &Array);                              // 0xf2950
FArchive &operator<<(FArchive &Ar, TSArray<FSkinStream> &Array);                            // 0xfcd70
FArchive &operator<<(FArchive &Ar, TSArray<FAnimChannel> &Array);                           // 0xdc750
FArchive &operator<<(FArchive &Ar, TSArray<FBoneScaler> &Array);                            // 0xdc8e0
FArchive &operator<<(FArchive &Ar, TSArray<FBoneControl> &Array);                           // 0xdca40
FArchive &operator<<(FArchive &Ar, TSArray<FIKBoneChain> &Array);                           // 0xfe3d0
FArchive &operator<<(FArchive &Ar, TArray<FQuat> &Array);                                   // 0xe9440
FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array);                                 // 0x69150
FArchive &operator<<(FArchive &Ar, TArray<BYTE> &Array);                                    // 0x67460
FArchive &operator<<(FArchive &Ar, TArray<INT> &Array);                                     // 0x811a0
FArchive &operator<<(FArchive &Ar, TArray<FLOAT> &Array);                                   // 0xe9270
FArchive &operator<<(FArchive &Ar, TArray<FPoseNumber> &Array);                             // 0xe98c0
FArchive &operator<<(FArchive &Ar, TArray<FCoords> &Array);                                 // 0xe94b0
FArchive &operator<<(FArchive &Ar, TArray<FCachedPlace> &Array);                            // 0xe9530
FArchive &operator<<(FArchive &Ar, TArray<FPoseFrame> &Array);                              // 0xe96c0
FArchive &operator<<(FArchive &Ar, TArray<FPoseVector> &Array);                             // 0xe9a90
FArchive &operator<<(FArchive &Ar, TArray<FPoseQuat> &Array);                               // 0xe9c90
FArchive &operator<<(FArchive &Ar, TArray<FPoseChannel> &Array);                            // 0xe9070
FArchive &operator<<(FArchive &Ar, TArray<FPoseState> &Array);                              // 0xe9e90
FArchive &operator<<(FArchive &Ar, TArray<FAnimBone> &Array);                               // 0xea670
FArchive &operator<<(FArchive &Ar, TArray<FMotionChunk> &Array);                            // 0xfe530
FArchive &operator<<(FArchive &Ar, TArray<FAnimSequence> &Array);                           // 0xfcf60

#endif // CAMPAIGN_MESH_SKELETAL_VIEWS_H
