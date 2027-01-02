// emitter_render.cpp -- drawing an emitter actor
#include "emitter_views.h"
#include "particle_emitter.h"
#include "../actor/controllers.h"
#include "../engine/viewport.h"
#include "../render/canvas_batches.h"
#include "../render/scene_node.h"

// A bit of APlayerController::ShowFlags: particles are drawn. The name is invented.
enum { SHOW_Particles = 0x400000 };

// VIEW: part of FLineBatcher, to be joined with render/canvas_batches.h
class FLineBatcherBoxes : public FLineBatcher {
public:
    // Empty in retail. The name is taken over from Versus.
    void DrawBox(const FBox &Box, FColor Color);    // 0x1a4f00
};

// AEmitter::Render: draws every particle emitter that is switched on, and the box around the
// emitter when the viewport shows boxes. The name is taken over from Versus.
void AEmitter::Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Projectors,
                      FEmitterLights *Lights, FRenderInterface *RI)
{
    if (!Initialized) {
        Initialize();
        return;
    }
    if (bDeleteMe)
        return;
    if (UseParticleProjectors)
        CheckForProjectors();
    if (Lights && Emitters.Num())
        RemovePerPixelLights(Lights);
    for (INT i = 0; i < Emitters.Num(); i++) {
        if (Emitters(i)) {
            Emitters(i)->Owner = this;
            if (!Emitters(i)->Disabled
                && (SceneNode->Viewport->Actor->ShowFlags & SHOW_Particles)) {
                CurrentRenderingEmitter = Emitters(i);
                Emitters(i)->RenderParticles(DynamicActor, SceneNode, Projectors, Lights, RI);
            }
        }
    }
    CurrentRenderingEmitter = 0;
    if (*(INT *)SceneNode->Viewport->unk_12c) {
        FLineBatcher Lines(RI, 1);
        RI->SetTransform(0, FMatrix::Identity, 1.f, 1.f);
        ((FLineBatcherBoxes &)Lines).DrawBox(BoundingBox, FColor(255, 255, 0));
    }
}
