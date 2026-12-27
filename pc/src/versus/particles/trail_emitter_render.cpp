// trail_emitter_render.cpp -- drawing the live trails of a trail emitter
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "trail_emitter_render_types.h"
#include "../object/cache_ids.h"

inline unsigned __int64 MakeCacheID(INT Kind) { return GCacheIdCounter++ * 0x100 + Kind; }

// The index buffer of one emitter's trails
FTrailIndexBuffer::FTrailIndexBuffer(UTrailEmitter *InEmitter, INT InNumIndices)
    : Emitter(InEmitter), NumIndices(InNumIndices)
{
    CacheId = MakeCacheID(CID_RenderIndices);
}

// UTrailEmitter::RenderParticles
INT UTrailEmitter::RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                   void *Lights, FRenderInterface *RI)
{
    Inactive = 0;
    if (!Texture)
        return 0;

    INT NumVisible = 0;
    if (ActiveParticles > 0) {
        INT NumTriangles = 0;
        INT NumVertices = 0;
        INT NumIndices = 0;
        for (INT i = 0; i < ActiveParticles; i++) {
            if ((Particles(i).Flags & 1) && TrailInfo(i).NumPoints > 1) {
                NumVisible++;
                NumTriangles += TrailInfo(i).NumPoints * 2 - 2;
                NumVertices += TrailInfo(i).NumPoints * 2;
                NumIndices += (TrailInfo(i).NumPoints * 2 - 2) * 3;
            }
        }
        if (!NumVisible || !NumVertices || !NumIndices)
            return 0;

        if (UseCrossedSheets) {
            NumTriangles *= 2;
            NumVertices *= 2;
            NumIndices *= 2;
        }

        FTrailVertexStream VertexStream(this, NumVertices, SceneNode);
        FTrailIndexBuffer IndexBuffer(this, NumIndices);

        RI->SetTransform(0, GIdentityMatrix);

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
        INT BaseVertexIndex = RI->SetDynamicStream(0, &VertexStream);
        INT FirstIndex = RI->SetDynamicIndexBuffer(&IndexBuffer, BaseVertexIndex);
        RI->DrawPrimitive(0, FirstIndex, NumTriangles, 0, NumVertices - 1);
    }
    return NumVisible;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_RenderParticles()
{
    Escape((void *)&GMath_Zero);
    Escape(&GIdentityMatrix);
}
INT (UTrailEmitter::*GDriverRender)(FDynamicActor *, FLevelSceneNode *, void *,
                                    FRenderInterface *) = &UTrailEmitter::RenderParticles;
