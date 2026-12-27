// esb_patch_render.h -- what drawing a soft body patch touches
//
// Actor members carry their script names. The render interface and the scene members have
// descriptive names. Members named unk_<offset> cover ranges the function does not touch.
#ifndef VERSUS_SOFTBODY_ESB_PATCH_RENDER_H
#define VERSUS_SOFTBODY_ESB_PATCH_RENDER_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../render/scene_list.h"
#include "../core/app_cycles.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_add_item.h"
#include "../core/array_remove.h"
#include "soft_body_records.h"
#include "../materials/material.h"
#include "../render/render_streams.h"
#include "../actor/info.h"
#include "../actor/controller.h"
#include "../render/line_batcher.h"
#include "../render/line_batcher_destroy.h"
#include "../object/uclass.h"

template<class T> __declspec(noinline) TArray<T>::~TArray() { Remove(0, ArrayNum); }

template<class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FDynamicLight;
class FRenderInterface;

class FRenderInterfaceTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void SetLight(FRenderInterface *RI, INT Index, FDynamicLight *Light);
    virtual void SetAmbientLight(FRenderInterface *RI, FColor Color);
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void SetCullMode(INT Mode);
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void SetProjectorMaterial(UMaterial *Material, INT Flags);
    virtual void SetHeatMaterial(INT Flags, UBOOL bSideFade, FLOAT Intensity);
    virtual void SetHeatOpacity(FLOAT Opacity);
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void SetEMFMaterial(BYTE bIsOn, FLOAT Intensity, BYTE PawnState);
    virtual void SetEMFOpacity(BYTE bIsOn, FLOAT Opacity, BYTE PawnState);
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);
    virtual void VirtualSlot26();
    virtual void SetFillMode(INT Mode);

    BYTE unk_04[0x10 - 4];
    INT CurrentPass;
    FRenderInterfaceTarget *Target;

    void EnableLighting(UBOOL Dynamic, UBOOL Static = 1, UBOOL Modulate = 0, UBOOL LightingOnly = 0,
                        FSphere LightSphere = FSphere(GMath_Zero, 0.f))
    {
        Target->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetLight(INT Index, FDynamicLight *Light) { Target->SetLight(this, Index, Light); }
    void SetAmbientLight(FColor Color) { Target->SetAmbientLight(this, Color); }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return Target->SetDynamicStream(this, Index, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        Target->SetMaterial(this, Material, Flags);
    }
};

class FSceneNode;

// A projector as the renderer sees it.
class FProjectorRenderInfo {
public:
    UBOOL Render(DOUBLE CurrentTime);                           // 0x9e510
    UMaterial *GetMaterial(FSceneNode *SceneNode, UMaterial *BaseMaterial);    // 0xc5360

    void *Projector;
    INT ReferenceCount;
    DOUBLE LastRenderTime;
    DOUBLE Expires;
    INT unk_18[2];
    BYTE unk_20[4];
    FMatrix Matrix;
    BYTE unk_64[0x11c - 0x64];
    FMatrix WorldToTexture;
    DWORD ProjectorFlags;
};

enum ERendMap {
    REN_Wire = 0x23                 // guess: a view mode that draws without the actor's lights
};

class UViewport : public UObject {
public:
    BYTE unk_28[0x30 - 0x28];
    APlayerController *Actor;
};

class FSceneNode {
public:
    virtual void VirtualSlot0();

    UViewport *Viewport;
};

struct FDynamicActor {
    AActor *Actor;
    BYTE unk_04[0xa8 - 4];
    FSphere BoundingSphere;
    FColor AmbientColor;
    UBOOL unk_bc;
};

// The vertices and the indices a patch is drawn from.
class FESBVertexStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    TArray<BYTE> Vertices;          // the element is not known here
};
class FESBIndexBuffer : public FIndexBuffer {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Dest);
    TArray<unsigned short> Indices;
};

// Holds two particles at their distance.
struct FESBConstraint {
    INT ParticleA;
    INT ParticleB;
    FLOAT unk_08;
};

class UESBPatch : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void Render(FESBVertexStream *Vertices, FESBIndexBuffer *Indices,
                        FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights,
                        TList<FProjectorRenderInfo *> *Projectors, FRenderInterface *RI);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void BuildVertices();   // guess: fills the two buffers

    BYTE unk_28[0x54 - 0x28];
    AActor *Owner;
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;
    TArray<FESBConstraint> Constraints;
};

#endif
