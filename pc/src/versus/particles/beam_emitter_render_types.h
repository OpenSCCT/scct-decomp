// beam_emitter_render_types.h -- what a beam emitter needs to draw itself
//
// Offsets and slots are read from UBeamEmitter::RenderParticles and from the sprite emitter's
// render function, which reaches the same objects (particles/sprite_emitter.h). UParticleMaterial's
// members are those of d3d/material_types.h.
#ifndef VERSUS_PARTICLES_BEAM_EMITTER_RENDER_TYPES_H
#define VERSUS_PARTICLES_BEAM_EMITTER_RENDER_TYPES_H

#include "beam_emitter_types.h"
#include "../math/core_math.h"
#include "../render/raw_streams.h"
#include "emitter.h"
#include "../math/identity_matrix.h"

#pragma pack(push, 4)

void ASMTransformPoint(const FCoords &Coords, const FVector &In, FVector &Out);    // RVA 0x40a30

struct FBeamVertex {
    FVector Position;
    FColor Diffuse;
    FLOAT U;
    FLOAT V;
};

// A vertex stream that owns its vertices. Its name in the executable is not recovered.
class UnnamedClass_b29a0 : public FVertexStream {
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
    UnnamedClass_b29a0();                                   // RVA 0xb29a0

    TArray<FBeamVertex> Vertices;
    unsigned __int64 CacheId;
};

class UParticleMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
    INT ParticleBlending;
    UBOOL BlendBetweenSubdivisions;
    UBOOL RenderTwoSided;
    UBOOL UseTFactor;
    UTexture *BitmapMaterial;
    UBOOL AlphaTest;
    INT AlphaRef;
    UBOOL ZTest;
    UBOOL ZWrite;
    UBOOL Wireframe;
    DWORD AcceptsProjectors : 1;
};

inline FMatrix AEmitter::ParticleToWorld() const
{
    return FRotationMatrix(Rotation) * FTranslationMatrix(Location);
}

class FLevelSceneNode {
public:
    BYTE unk_0[0x194];
    FVector ViewOrigin;    // guess: the camera's position
};

class FRenderInterface;

class FRenderTransformTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void EnableLighting(FRenderInterface *RI, INT Dynamic, INT Static, INT Modulate,
                                INT LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void VirtualSlot7();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UParticleMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);

    void EnableLighting(INT Dynamic, INT Static, INT Modulate, INT LightingOnly,
                        FSphere LightSphere)
    {
        TransformTarget->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetTransform(INT Type, const FMatrix &Matrix)
    {
        TransformTarget->SetTransform(this, Type, Matrix);
    }
    void SetMaterial(UParticleMaterial *Material, INT Flags)
    {
        TransformTarget->SetMaterial(this, Material, Flags);
    }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return TransformTarget->SetDynamicStream(this, Index, Stream);
    }

    BYTE unk_4[0x14 - 0x4];
    FRenderTransformTarget *TransformTarget;
};

#pragma pack(pop)

#endif // VERSUS_BEAM_EMITTER_RENDER_TYPES_H
