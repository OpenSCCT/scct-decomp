// versus_esb_patch_render.cpp -- draws a soft body patch
#include "versus_esb_patch_render.h"

// UESBPatch::Render: slot 23. The patch is drawn once with its material and once more for each
// projector on it. A patch without a texture is drawn as the lines between its particles.
void UESBPatch::Render(FESBVertexStream *Vertices, FESBIndexBuffer *Indices,
                       FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                       TList<FDynamicLight *> *Lights, TList<FProjectorRenderInfo *> *Projectors,
                       FRenderInterface *RI)
{
    if (Owner->Texture) {
        INT Pass = RI->CurrentPass;
        if (!Vertices->Vertices.Num() || !Indices->Indices.Num())
            BuildVertices();
        if (DynamicActor->unk_bc && Pass == 4)
            return;

        RI->PushState();
        RI->SetCullMode(2);
        RI->EnableLighting(1, 0);
        INT BaseVertex = RI->SetDynamicStream(0, Vertices);
        INT FirstIndex = RI->SetDynamicIndexBuffer(Indices, BaseVertex);

        INT NumLights = 0;
        if (SceneNode->Viewport->Actor->RendMap != REN_Wire) {
            RI->EnableLighting(1, 0, 0, 0, DynamicActor->BoundingSphere);
            for (TList<FDynamicLight *> *Light = Lights; Light; Light = Light->Next)
                RI->SetLight(NumLights++, Light->Element);
            RI->SetAmbientLight(DynamicActor->AmbientColor);
        }

        if (Pass == 1)
            RI->SetHeatMaterial(0, Owner->bSideFadeEffect, Owner->HeatIntensity);
        else if (Pass == 3)
            RI->SetHeatOpacity(Owner->HeatOpacity);
        else if (RI->CurrentPass == 13)
            RI->SetEMFMaterial(Owner->bEMFIsOn, Owner->EMFIntensity, 0);
        else if (RI->CurrentPass == 14)
            RI->SetEMFOpacity(Owner->bEMFIsOn, Owner->EMFOpacity, 0);
        RI->SetMaterial(Owner->GetFirstSkin());
        RI->DrawPrimitive(0, FirstIndex, Indices->Indices.Num() / 3, 0, Vertices->Vertices.Num());

        if (Pass == 0 || Pass == 6) {
            AActor *ProjectorBase = DynamicActor->Actor->GetProjectorBase();
            if (ProjectorBase->Projectors.Num()) {
                appCycles();
                for (INT i = 0; i < ProjectorBase->Projectors.Num(); i++) {
                    FProjectorRenderInfo *Info = ProjectorBase->Projectors(i);
                    if (!Info->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                        ProjectorBase->Projectors.Remove(i--);
                    } else {
                        RI->EnableLighting(0, 0);
                        RI->SetProjectorMaterial(Info->GetMaterial(SceneNode, Owner->GetFirstSkin()),
                                                 0);
                        RI->DrawPrimitive(0, FirstIndex, Indices->Indices.Num() / 3, 0,
                                          Vertices->Vertices.Num());
                    }
                }
            }
        }

        if (Projectors && (Pass == 6 || Pass == 0)) {
            appCycles();
            RI->PushState();
            for (TList<FProjectorRenderInfo *> *Node = Projectors; Node; Node = Node->Next) {
                FProjectorRenderInfo *Info = Node->Element;
                if (Info->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                    RI->EnableLighting(0, 0);
                    RI->SetProjectorMaterial(Info->GetMaterial(SceneNode, Owner->GetFirstSkin()), 0);
                    RI->DrawPrimitive(0, FirstIndex, Indices->Indices.Num() / 3, 0,
                                      Vertices->Vertices.Num());
                }
            }
            RI->PopState();
        }

        for (INT i = 0; i < NumLights; i++)
            RI->SetLight(i, 0);
        RI->EnableLighting(0);
        RI->PopState();
    } else {
        FLineBatcher Lines(RI, 1);
        FColor Color;
        if (Owner->bSelected)
            Color = FColor(120, 0, 0);
        else
            Color = FColor(80, 0, 0);
        for (INT i = 0; i < Constraints.Num(); i++)
            Lines.DrawLine(Particles(Constraints(i).ParticleA).Location,
                           Particles(Constraints(i).ParticleB).Location, Color);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Where) { return Where; }
void Driver_PatchRender(EInternal *Where)
{
    Escape(&GMalloc);
    Escape((void *)&GMath_Zero);
    Escape(new (Where) UESBPatch);
}
