// spark_emitter_render.cpp -- drawing the live particles of a spark emitter as lines
#include "sprite_emitter.h"
#include "../object/cache_ids.h"

#pragma pack(push, 4)

struct FSparkVertex {
    FVector Position;
    FColor Color;
    FLOAT U, V;
};

#include "particle_data.h"

class USparkEmitter : public UParticleEmitter {
public:
    INT RenderParticles(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights, FRenderInterface *RI);

    FLOAT LineSegmentsRange[2];
    FLOAT TimeBeforeVisibleRange[2];
    FLOAT TimeBetweenSegmentsRange[2];
    TArray<FParticleSparkData> SparkData;
    class UVertexBuffer *VertexBuffer;
    class UIndexBuffer *IndexBuffer;
    INT NumSegments;
    INT VerticesPerParticle;
    INT IndicesPerParticle;
    INT PrimitivesPerParticle;
};

// A vertex stream that owns its vertices.
class FSparkVertexStreamBase : public FVertexStream {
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
    FSparkVertexStreamBase();

    TArray<FSparkVertex> Vertices;
    QWORD CacheId;
};

// The vertices of one emitter, filled in when the device asks for them.
class FSparkVertexStream : public FSparkVertexStreamBase {
public:
    FSparkVertexStream(USparkEmitter *InEmitter, INT InNumParticles)
        : Emitter(InEmitter), NumParticles(InNumParticles) {}
    virtual QWORD GetCacheId();

    USparkEmitter *Emitter;
    INT NumParticles;
};

// USparkEmitter::RenderParticles
INT USparkEmitter::RenderParticles(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                                   TList<FDynamicLight *> *Lights, FRenderInterface *RI)
{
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

        FSparkVertexStream VertexStream(this, NumVisible);

        if (CoordinateSystem == PTCS_Relative) {
            FMatrix ParticleToWorld =
                FRotationMatrix(Owner->Rotation) * FTranslationMatrix(Owner->Location);
            RI->SetTransform(0, ParticleToWorld);
        } else {
            RI->SetTransform(0, GIdentityMatrix);
        }

        Owner->ParticleMaterial->ParticleBlending = DrawStyle;
        Owner->ParticleMaterial->BitmapMaterial = Texture;
        Owner->ParticleMaterial->BlendBetweenSubdivisions = 0;
        Owner->ParticleMaterial->RenderTwoSided = 1;
        Owner->ParticleMaterial->UseTFactor = 0;
        Owner->ParticleMaterial->AlphaTest = AlphaTest;
        Owner->ParticleMaterial->AlphaRef = AlphaRef;
        Owner->ParticleMaterial->AcceptsProjectors = AcceptsProjectors;
        Owner->ParticleMaterial->ZTest = ZTest;
        Owner->ParticleMaterial->ZWrite = ZWrite;
        Owner->ParticleMaterial->Wireframe = 0;

        RI->EnableLighting(0, 1, 0, 0, FSphere(GMath_Zero, 0));
        RI->SetMaterial(Owner->ParticleMaterial, 0);
        INT FirstVertex = RI->SetDynamicStream(0, &VertexStream);
        RI->SetIndexBuffer(0, 0);
        RI->DrawPrimitive(4, FirstVertex, NumVisible * PrimitivesPerParticle, -1, -1);
    }
    return NumVisible;
}

// Scaffolding for the link, not part of the unit.
// The constructor's body is the one at 0x1049f0.
FSparkVertexStreamBase::FSparkVertexStreamBase()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe1;
}
void Driver_Arrays(TArray<FSparkVertex> *Vertices)
{
    Vertices[0].~TArray();
    Vertices[1].~TArray();
}
#pragma pack(pop)
INT (USparkEmitter::*GDriverRender)(FDynamicActor *, FSceneNode *, TList<FDynamicLight *> *,
                                     FRenderInterface *) =
    &USparkEmitter::RenderParticles;
