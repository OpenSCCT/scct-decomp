// mesh.h -- UMesh and UMeshInstance, the bases of the animated meshes and of their instances
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// MeshGetInstanceClass, MeshGetDefaultInstance, GetActor, SetActor, SetStatus, GetAnimCount,
// GetAnimIndexed, GetAnimNamed, AnimGetName, AnimGetGroup, AnimIsInGroup, AnimGetFrameCount,
// AnimGetRate, AnimGetNotifyCount, AnimGetNotifyTime, AnimGetNotifyText, AnimGetNotifyObject,
// IsAnimLooping, IsAnimPastLastFrame, AnimStopLooping, GetActiveAnimSequence, GetActiveAnimRate,
// GetActiveAnimFrame, SetAnimFrameNotify, MeshToWorld.
#ifndef VERSUS_MESH_MESH_H
#define VERSUS_MESH_MESH_H

#include "../core/containers.h"
#include "../level/primitive.h"
#include "../render/scene_list.h"

struct FDynamicActor;
class FDynamicLight;
class FLevelSceneNode;
class FProjectorRenderInfo;
class FRenderInterface;
class UAnimNotify;
class UMaterial;
class UMeshInstance;

// What GetFrame leaves in the vertex buffer. The names are invented.
enum EGetFrameTask {
    GetFrame_Render, GetFrame_Positions, GetFrame_Bones, GetFrame_RootMotion
};

// Engine.Mesh: 0x54 bytes, virtual table 0x30a7b0
class UMesh : public UPrimitive {
public:
    UMeshInstance *DefaultInstance;         // +0x50, shared by every actor without one of its own

    UMesh();                                // 0xa3e00, body in mesh_construct.h
    virtual ~UMesh();
    virtual void Serialize(FArchive &Ar);
    virtual UClass *MeshGetInstanceClass(); // slot 30

    // Not virtual: 40 callers reach it directly, and no table holds it.
    UMeshInstance *MeshGetInstance(const AActor *Owner);                    // 0xdf4e0
    UMeshInstance *MeshGetDefaultInstance();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

// Engine.MeshInstance: 0x50 bytes, virtual table 0x30aa70. The bodies here answer nothing.
class UMeshInstance : public UPrimitive {
public:
    UMeshInstance() {}
    virtual ~UMeshInstance();
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
        const FVector &Extent, DWORD ExtraNodeFlags);
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
        const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags, DWORD TraceFlags);
    virtual FBox GetRenderBoundingBox(const AActor *Owner);
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);

    virtual AActor *GetActor();                                             // slot 30
    virtual void SetActor(AActor *InOwner);
    virtual UMesh *GetMesh();
    virtual void SetMesh(UMesh *InMesh);
    virtual void SetStatus(INT InStatus);
    virtual INT GetStatus();

    // Playing. A channel is one of the sequences that play together.
    virtual UBOOL UpdateAnimation(FLOAT DeltaSeconds);                      // slot 36
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bLoop,
        UBOOL bBackwards, UBOOL bContinueAtFrame, INT bMirror);
    virtual void PlayAnimAfter(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
        UBOOL bLoop, UBOOL bBackwards);

    // The sequences. An animation is passed on as the address of its record.
    virtual INT GetAnimCount();                                             // slot 39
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

    // The state of a channel.
    virtual UBOOL IsAnimating(INT Channel);                                 // slot 51
    virtual UBOOL StopAnimating();
    virtual UBOOL FreezeAnimAt(FLOAT Time, INT Channel);
    virtual UBOOL IsAnimTweening(INT Channel);
    virtual UBOOL IsAnimLooping(INT Channel);
    virtual UBOOL IsAnimBackwards(INT Channel);         // the name is invented
    virtual UBOOL IsAnimPastLastFrame(INT Channel);
    virtual UBOOL AnimStopLooping(INT Channel);
    virtual FName GetActiveAnimSequence(INT Channel);
    virtual FLOAT GetActiveAnimRate(INT Channel);
    virtual FLOAT GetActiveAnimFrame(INT Channel);
    virtual void SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag);
    // Sends the notifications between Frame - Delta and Frame; the name is invented.
    virtual UBOOL SetAnimFrameNotify(FName Sequence, FLOAT Frame, FLOAT Delta, INT Channel);

    // Drawing.
    virtual FBox GetMeshCollisionBox(const AActor *Owner);                  // 64, name invented
    virtual UMaterial *GetMaterial(INT Index, AActor *Owner);
    virtual void GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, void *Vertices, INT Stride,
        INT &VertexCount, EGetFrameTask Task);
    virtual FMatrix MeshToWorld();
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
        TList<FDynamicLight *> *Lights, TList<FProjectorRenderInfo *> *Projectors,
        FRenderInterface *RI);
    virtual void SetScale(FVector NewScale);
    virtual void MeshBuildBounds();                                         // slot 70

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

#endif // VERSUS_MESH_MESH_H
