// versus_actor_scene_node_render.cpp -- draws one actor through its own scene node (0x1172f0)
#define VERSUS_BOX_CENTER_CALLED   // retail calls the copy out of line
#include "versus_actor_scene_node_render.h"

enum { MAX_CANDIDATE_LIGHTS = 256 };

// FActorSceneNode::Render (0x1172f0)
void FActorSceneNode::Render(FRenderInterface *RI, UBOOL Nested)
{
    FMemMark Mark(GSceneMem);
    RI->PushState();

    INT RendMap = Viewport->Actor->RendMap;
    if (RendMap == REN_25) {
        Viewport->Actor->RendMap = REN_DynLight;
        RI->SetRenderPass(0);
    } else if (RendMap == REN_EMF) {
        RI->SetRenderPass(13);
    } else {
        RI->SetRenderPass(0);
    }

    if (Viewport->Actor->UseFixedVisibility)
        RI->SetTransform(TT_WorldToCamera, Viewport->Actor->RenderWorldToCamera);
    else
        RI->SetTransform(TT_WorldToCamera, WorldToCamera);
    RI->SetTransform(TT_CameraToScreen, CameraToScreen);

    FDynamicActor *DynamicActor = Actor->GetActorRenderData();

    // The static lights of the leaves that the actor stands in.
    FDynamicLightList *LightList = 0;
    if (Viewport->IsLit() && RendMap != REN_EMF) {
        INT NumLights = 0;
        FDynamicLight *Lights[MAX_CANDIDATE_LIGHTS];
        for (INT i = 0; i < Actor->Leaves.Num(); i++) {
            FLeafLights &LeafLights = Model->LeafLights(Actor->Leaves(i));
            if (LeafLights.iStaticLights == INDEX_NONE || NumLights >= MAX_CANDIDATE_LIGHTS)
                continue;
            for (INT j = LeafLights.iStaticLights; Model->StaticLights(j); j++) {
                AActor *LightActor = Model->StaticLights(j);
                FDynamicLight *Light = LightActor->GetLightRenderData();
                if (LightActor->bAffectOwnZoneOnly &&
                    LightActor->Region.ZoneNumber != Actor->Region.ZoneNumber)
                    continue;
                if (Actor->DrawType == DT_StaticMesh && Actor->bStatic && !Actor->bLightChanged &&
                    !Light->Dynamic && !Light->Changed)
                    continue;
                if (!LightActor->LightType || LightActor->LightBrightness == 0.f)
                    continue;
                if (LightActor->LightEffect == LE_ESpotShadow) {
                    FSpotShadowLight *SpotLight = (FSpotShadowLight *)Light;
                    if (!SpotLight->Frustum.SphereCheck(DynamicActor->BoundingSphere))
                        continue;
                } else {
                    if (Light->Actor->bSpecialLit != Actor->bSpecialLit)
                        continue;
                    DOUBLE DistanceSquared =
                        (Light->Position - DynamicActor->BoundingSphere).SizeSquared();
                    if (LightActor->LightEffect != LE_Sunlight &&
                        DistanceSquared > Square(DynamicActor->BoundingSphere.W + Light->Radius))
                        continue;
                }
                UBOOL bFound = 0;
                for (INT k = 0; k < NumLights; k++)
                    if (Lights[k] == Light) {
                        bFound = 1;
                        break;
                    }
                if (bFound)
                    continue;
                Lights[NumLights++] = Light;
                if (NumLights >= MAX_CANDIDATE_LIGHTS)
                    break;
            }
        }
        LightList = SelectActorLights(this, DynamicActor, DynamicActor->BoundingSphere, Lights,
                                      NumLights);
    }

    TList<FProjectorRenderInfo *> *Projectors = 0;
    if (Actor->bAcceptsProjectors && RendMap != REN_EMF) {
        for (INT i = 0; i < Level->StaticProjectors.Num(); i++) {
            FProjectorRenderInfo *Info = Level->StaticProjectors(i);
            if (!Info->Render(Level->GetLevelInfo()->TimeSeconds)) {
                Level->StaticProjectors(i--) =
                    Level->StaticProjectors(Level->StaticProjectors.Num() - 1);
                Level->StaticProjectors.Remove(Level->StaticProjectors.Num() - 1);
            } else if (ShouldDrawProjector(Info->Projector)) {
                if (!Info->Projector->bProjectActor && Actor->Mesh)
                    continue;
                if (!Info->Projector->bProjectStaticMesh && Actor->StaticMesh)
                    continue;
                const FBox &Box = DynamicActor->BoundingBox;
                FVector Center = Box.GetCenter();
                FVector Extent = Box.GetExtent();
                if (Info->BoxCheck(Center, Extent))
                    Projectors = new (GSceneMem) TList<FProjectorRenderInfo *>(Info, Projectors);
            }
        }
    }

    DynamicActor->Render(this, LightList, Projectors, RI, 0, 0);
    Viewport->Actor->RendMap = RendMap;
    RI->SetRenderPass(0);
    RI->PopState();
    Mark.Pop();
}

// Scaffolding for the link, not part of the unit. The function is reached through the virtual
// function table only, as in the executable.
void Escape(void *);
void Driver_RenderActorScene()
{
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    FActorSceneNode SceneNode;
    Escape(&SceneNode);
}
