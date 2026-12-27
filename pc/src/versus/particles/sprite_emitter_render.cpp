// sprite_emitter_render.cpp -- drawing the live particles of a sprite emitter
#include "sprite_emitter.h"
#include "../object/cache_ids.h"

#pragma pack(push, 4)

// A vertex stream that owns its vertices.
class FSpriteVertexStreamBase : public FVertexStream {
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
    FSpriteVertexStreamBase();

    TArray<FSpriteParticleVertex> Vertices;
    QWORD CacheId;
};

// The vertices of one emitter, filled in when the device asks for them.
class FSpriteParticleVertexStream : public FSpriteVertexStreamBase {
public:
    FSpriteParticleVertexStream(USpriteEmitter *InEmitter, INT InNumParticles,
                                FSceneNode *InSceneNode)
        : Emitter(InEmitter), NumParticles(InNumParticles), SceneNode(InSceneNode) {}
    virtual QWORD GetCacheId();

    USpriteEmitter *Emitter;
    INT NumParticles;
    FSceneNode *SceneNode;
};

// Two triangles for each particle.
class FSpriteParticleIndexBuffer : public FIndexBuffer {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Dest);
    FSpriteParticleIndexBuffer(INT InNumParticles) : NumParticles(InNumParticles)
    {
        CacheId = GCacheIdCounter++ * 0x100 + 0xe2;
    }

    INT NumParticles;
    QWORD CacheId;
};

// USpriteEmitter::RenderParticles
INT USpriteEmitter::RenderParticles(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                                    TList<FDynamicLight *> *Lights, FRenderInterface *RI)
{
    if (RI->CurrentPass != 0 && RI->CurrentPass != 3
        && (RI->CurrentPass != 1 || (DrawStyle != 3 && DrawStyle != 6)))
        return 0;

    AllParticlesDead = 0;
    if (!Texture)
        return 0;

    INT NumVisible = 0;
    if (0 < ActiveParticles) {
        for (INT i = 0; i < ActiveParticles; i++) {
            if (Particles[i].Flags & 1)
                NumVisible++;
        }
        if (!NumVisible)
            return 0;

        FSpriteParticleVertexStream VertexStream(this, NumVisible, SceneNode);
        FSpriteParticleIndexBuffer IndexBuffer(NumVisible);

        if (CoordinateSystem == PTCS_Relative) {
            FMatrix ParticleToWorld =
                FRotationMatrix(Owner->Rotation) * FTranslationMatrix(Owner->Location);
            RI->SetTransform(0, ParticleToWorld);
        } else {
            RI->SetTransform(0, GIdentityMatrix);
        }

        Owner->ParticleMaterial->ParticleBlending = DrawStyle;
        Owner->ParticleMaterial->BitmapMaterial = Texture;
        Owner->ParticleMaterial->BlendBetweenSubdivisions =
            BlendBetweenSubdivisions && !UseRandomSubdivision;
        Owner->ParticleMaterial->RenderTwoSided = 1;
        Owner->ParticleMaterial->UseTFactor = 0;
        Owner->ParticleMaterial->AlphaTest = AlphaTest;
        Owner->ParticleMaterial->AlphaRef = AlphaRef;
        Owner->ParticleMaterial->AcceptsProjectors = AcceptsProjectors;
        Owner->ParticleMaterial->ZTest = ZTest;
        Owner->ParticleMaterial->ZWrite = ZWrite;
        Owner->ParticleMaterial->Wireframe = 0;

        RI->EnableLighting(0, 1, 0, 0, FSphere(GMath_Zero, 0));
        if (RI->CurrentPass == 3) {
            RI->VirtualSlot15(Owner->HeatOpacity);
        } else if (RI->CurrentPass == 1) {
            RI->VirtualSlot8(0, 0, 1, 0);
            RI->VirtualSlot14(2, Owner->bSideFadeEffect, Owner->HeatIntensity);
        } else if (RI->CurrentPass == 13) {
            RI->VirtualSlot18(Owner->bEMFIsOn, Owner->EMFIntensity, 0);
        } else if (RI->CurrentPass == 14) {
            RI->VirtualSlot19(Owner->bEMFIsOn, Owner->EMFOpacity, 0);
        }

        RI->SetMaterial(Owner->ParticleMaterial, 0);
        INT BaseVertexIndex = RI->SetDynamicStream(0, &VertexStream);
        INT FirstIndex = RI->SetDynamicIndexBuffer(&IndexBuffer, BaseVertexIndex);
        RI->DrawPrimitive(0, FirstIndex, NumVisible * 2, 0, NumVisible * 4 - 1);
        if (RI->CurrentPass == 1) {
            Owner->ParticleMaterial->ParticleBlending = 0;
            RI->SetMaterial(Owner->ParticleMaterial, 0);
            RI->VirtualSlot8(0, 0, 0, 1);
            RI->DrawPrimitive(0, FirstIndex, NumVisible * 2, 0, NumVisible * 4 - 1);
            RI->VirtualSlot8(1, 1, 1, 1);
            Owner->ParticleMaterial->ParticleBlending = DrawStyle;
        }
    }
    return NumVisible;
}

// Scaffolding for the link, not part of the unit.
// The constructor's body is the one at 0x884e0.
FSpriteVertexStreamBase::FSpriteVertexStreamBase()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe1;
}
void Driver_Arrays(TArray<FSpriteParticleVertex> *Vertices)
{
    Vertices[0].~TArray();
    Vertices[1].~TArray();
}
#pragma pack(pop)
INT (USpriteEmitter::*GDriverRender)(FDynamicActor *, FSceneNode *, TList<FDynamicLight *> *,
                                      FRenderInterface *) =
    &USpriteEmitter::RenderParticles;
