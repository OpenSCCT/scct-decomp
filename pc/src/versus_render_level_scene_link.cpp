// versus_render_level_scene_link.cpp -- link context for versus_render_level_scene.cpp:
// small functions it calls, so that link-time code generation gives them the retail register
// conventions
#include "versus_render_level_scene.h"

void Escape(void *);
INT Sink(INT A, INT B, INT C, INT D);

// FAKEMATCH: the original is FCanvasUtil::FCanvasUtil, 0x111ad0. This body does the same, but
// it does not build to retail's bytes in this link.
FCanvasUtil::FCanvasUtil(FRenderTarget *Target, FRenderInterface *InRI)
{
    CacheId = MakeCacheID(0xe1);
    PrimitiveType = 4;
    Material = 0;
    NumPrimitives = 0;
    Vertices.Empty(sizeof(FCanvasVertex), 1362);
    Init(InRI, (FLOAT)Target->GetWidth(), (FLOAT)Target->GetHeight());
}

#pragma auto_inline(off)

// AddAntiPortals, 0x136100
void AddAntiPortals(FLevelRenderState *State, INT ZoneIndex)
{
    if (!State->SceneNode->Viewport->Precaching &&
        ZoneIndex < State->Level->ZoneAntiPortals.Num() &&
        State->SceneNode->Viewport->Actor->RendMap != REN_Heat &&
        State->SceneNode->Viewport->Actor->RendMap != REN_EMF) {
        for (INT i = 0; i < State->Level->ZoneAntiPortals(ZoneIndex).Num(); i++) {
            FDynamicActor *DynamicActor =
                State->Level->ZoneAntiPortals(ZoneIndex)(i)->GetActorRenderData();
            if (DynamicActor->VisibilityTag != GVisibilityTag &&
                State->Zones[ZoneIndex].FilterBox(DynamicActor->BoundingBox) &&
                FDynamicActor::CheckCullDistance(DynamicActor, State->SceneNode->Viewport,
                                                 State->SceneNode->ViewOrigin)) {
                FConvexVolume *Volume = BuildAntiPortalVolume(State->SceneNode->ViewOrigin,
                                                              DynamicActor);
                State->Zones[ZoneIndex].AntiPortals = new(GSceneMem)
                    TList<FConvexVolume *>(Volume, State->Zones[ZoneIndex].AntiPortals);
                DynamicActor->VisibilityTag = GVisibilityTag;
            }
        }
    }
}

// FLevelRenderState::RenderSpecialActors, 0x13bff0
void FLevelRenderState::RenderSpecialActors(FRenderInterface *InRI)
{
    InRI->SetRenderPass(9);
    for (TList<FDynamicActor *> *List = LightBeamActors; List; List = List->Next) {
        FDynamicActor *DynamicActor = List->Element;
        FDynamicLight *Light = DynamicActor->Actor->LightRenderData;
        if (Light && Light->bInFrustum) {
            InRI->CurrentLight = Light;
            DynamicActor->Render(SceneNode, 0, 0, RI, 0, 0);
        }
    }
}

// CanActorReceiveLight, 0x137310
__declspec(noinline) UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor)
{
    if (!LightActor->bDynamicLight && Actor->bSkipStaticLights)
        return 0;
    if (LightActor->bDynamicLight && Actor->bSkipDynamicLights)
        return 0;
    for (INT i = 0; i < Actor->ExcludedLights.Num(); i++)
        if (Actor->ExcludedLights(i) == LightActor)
            return 0;
    return Actor->GlassEffect == 0;
}

extern FVector *GAmbientLight;

// FCanvasUtil::Flush, 0x111c60
void FCanvasUtil::Flush()
{
    if (NumPrimitives > 0) {
        RI->PushState();
        RI->Slot24(0, 0, 0, FColor(0, 0, 0));
        RI->SetTransform(0, GIdentityMatrix);
        RI->SetTransform(1, GIdentityMatrix);
        RI->SetTransform(2, ScreenToClip);
        INT FirstVertex = RI->SetDynamicStream(0, this);
        RI->SetLight(0, 1, 0, 0, FPlane(*GAmbientLight, 0));
        RI->SetMaterial(Material, 0);
        RI->Slot5c(0, 0);
        RI->SetCullMode(2);
        RI->DrawPrimitive(PrimitiveType, FirstVertex, NumPrimitives, 0, Vertices.ArrayNum - 1);
        RI->PopState();
        Vertices.ArrayNum = 0;
        NumPrimitives = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LevelSceneRenderLink(AActor *Actor, FLevelRenderState *State, FRenderInterface *RI,
                                 FDynamicActor *A, FDynamicActor *B, FViewFrustum *Frustum,
                                 FRenderTarget *Target)
{
    FCanvasUtil Canvas(Target, RI);
    Canvas.DrawTile(0.f, 0.f, 1.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0, FColor(0, 0, 0));
    Canvas.Flush();
    Escape((void *)CanActorReceiveLight(Actor, A->Actor));
    Escape(Actor);
    Escape((void *)(CanActorReceiveLight(B->Actor, Actor) + 1));
    Escape(&GMalloc);
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    Escape(Actor->GetActorRenderData());
    Escape(Actor->GetLightRenderData());
    Actor->Invalidate();
    Escape(Actor);
    Actor->Invalidate();
    Escape((void *)Frustum[0].Intersects(Frustum[1]));
    Escape((void *)CompareBounds(A, B, &Frustum->Vertices[0]));
    Escape((void *)CompareBounds(B, A, &Frustum->Vertices[1]));
    State->RenderSpecialActors(RI);
    FProjectorRenderInfo *Info = State->Level->DynamicProjectors(0);
    Escape((void *)Info->Render(1.0));
    Info->Detach(State->Level, (UBOOL)A, 1);
    AddAntiPortals(State, (INT)B);
    DrawTranslucent(*State, 0, *Frustum);
}

#pragma auto_inline(on)
