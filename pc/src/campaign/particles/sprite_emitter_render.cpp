// sprite_emitter_render.cpp -- drawing the particles of a sprite emitter
#include "../materials/shader_materials.h"
#include "particle_emitter.h"
#include "particle_buffers.h"

// DrawSprites: hands the corners of the live sprites to the device and lets Material draw them. The name is invented.
template<class VertexType, class StreamType> void DrawSprites(FRenderInterface *RI, USpriteEmitter *Emitter,
                                                              FLevelSceneNode *SceneNode, FSpritePass *Pass,
                                                              UMaterial *Material)
{
    FTexFlipParams FlipParams;
    const FTexFlipParams *Flip = Material->GetFlipParams(FlipParams) ? &FlipParams : 0;
    TSpriteVertexStream<VertexType, StreamType> Stream(Emitter, Pass->NumParticles, SceneNode, Flip);
    FQuadIndexBuffer Indices(Pass->NumParticles);
    Pass->FirstIndex = RI->SetDynamicStream(&Stream, &Indices, true);
    Material->SetupPass(RI, Pass);
}

template void DrawSprites<FParticleVertex, FParticleVertexStream>(FRenderInterface *RI, USpriteEmitter *Emitter,
                                                                  FLevelSceneNode *SceneNode, FSpritePass *Pass,
                                                                  UMaterial *Material);          // 0x127fa0
template void DrawSprites<FLitParticleVertex, FLitParticleVertexStream>(FRenderInterface *RI, USpriteEmitter *Emitter,
                                                                        FLevelSceneNode *SceneNode, FSpritePass *Pass,
                                                                        UMaterial *Material);    // 0x128110
