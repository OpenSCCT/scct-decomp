// scene_lit_lists.cpp -- draws the main lists of a scene for one pass of the materials
//
// The names of the functions are invented.
#include "scene_actor_drawing.h"

// The pass that fills the depth of a spot light. Only its light is known.
struct FLightPass {
    BYTE unk_0[0x298];
    ALight *LightActor;     // 0x298
};

// VIEW: two functions of scene_draw_lists.cpp and one that is not written yet. The names are invented.
bool IsSurfaceLitBy(FLevelRenderState *State, FLevelSceneNode *SceneNode, FQueuedSurface *Surface,
                     ALight *LightActor);                                               // 0x1f5380
bool HasReflection(FLevelSceneNode *SceneNode, FRenderInterface *RI, USCX_reflection_material *Material,
                   FQueuedSurface *Surface);                                            // 0x1f1ce0
void QueueReflection(FLevelSceneNode *SceneNode, FRenderInterface *RI, USCX_reflection_material *Material,
                     FQueuedSurface *Surface);                                          // 0x1f1ab0
USCX_reflection_material *CastToReflection(UMaterial *Material);                        // 0x1f2a90

// GetSurfaceLights -- hands over the lights that reach a surface
void GetSurfaceLights(FLightLists *Lights, FLevelRenderState *State, INT iSurf)
{
    Lights->SpotDiffuse = State->SpotDiffuseLights[iSurf];
    Lights->SpotSpecular = State->SpotSpecularLights[iSurf];
    Lights->OmniDiffuse = State->OmniDiffuseLights[iSurf];
    Lights->OmniSpecular = State->OmniSpecularLights[iSurf];
}

// IsLitBySpot -- whether a light is among the spot lights that reach an actor
bool IsLitBySpot(FLevelRenderState *, FDynamicActor *DynamicActor, ALight *LightActor)
{
    for (TList<FDynamicLight *> *Light = DynamicActor->SpotLights; Light; Light = Light->Next) {
        if (Light->Element->Actor == LightActor) {
            return true;
        }
    }
    return false;
}

// DrawLitLists -- draws the actors of the main list and the surfaces that wait for one pass of the materials, all of
// them or those that one light reaches
void DrawLitLists(FLevelRenderState *State, FLightPass *Pass, INT Option)
{
    FLevelSceneNode *SceneNode = State->SceneNode;
    FSceneRenderInterface *RI = State->RI;
    TList<FDynamicActor *> *Last = 0;
    UBOOL bKind3 = RI->PassKind == 3;
    UBOOL bKind4 = RI->PassKind == 4;
    UBOOL bSpecialKind = bKind3 || bKind4;
    bool bDepthKind = RI->PassKind == 1;
    UBOOL bDepth = bDepthKind;
    RI->PushState();
    TList<FDynamicActor *> *Link = State->unk_8ec;
    if (bDepth || bKind3) {
        for (; Link && Link != State->unk_8e8; Link = Link->Next) {
            if (Pass && !IsLitBySpot(State, Link->Element, Pass->LightActor)) {
                continue;
            }
            if ((bKind4 && Link->Element->HeatLights) || bKind3
                || (!bSpecialKind && (!bDepth || !Link->Element->unk_a8_b3))) {
                DrawActor(State, Link->Element, 1, Option);
                if (Pass) {
                    Link->Element->bDrawnForLight = 1;
                }
            }
        }
    }
    RI->SetTransform(0, FMatrix::Identity, 1.0f, 1.0f);
    if (!Option) {
        for (TList<FQueuedSurface *> *Surface = State->QueuedSurfaces; Surface; Surface = Surface->Next) {
            if (Pass && !IsSurfaceLitBy(State, SceneNode, Surface->Element, Pass->LightActor)) {
                continue;
            }
            if (bKind3 || (bKind4 && State->HeatLights[Surface->Element->iSurf])
                || (!bSpecialKind && (!bDepth || !Surface->Element->unk_14))) {
                USCX_reflection_material *Reflection =
                    CastToReflection(SceneNode->Model->Surfs(Surface->Element->iSurf).Material);
                INT RendMap;
                if (!SceneNode->AsShadowSceneNode()
                    && ((RendMap = SceneNode->Viewport->Actor->RendMap) == 0xc || RendMap == 0xb || RendMap == 5
                        || RendMap == 0x25)
                    && !RI->PassIndex && Reflection && !bDepth) {
                    QueueReflection(SceneNode, RI, Reflection, Surface->Element);
                } else {
                    if (!HasReflection(SceneNode, RI, Reflection, Surface->Element)) {
                        FLightLists LightLists;
                        GetSurfaceLights(&LightLists, State, Surface->Element->iSurf);
                        DrawSurface(SceneNode, Surface->Element->iSurf, Surface->Element->unk_c, Surface->Element->unk_4,
                                    State->SurfLights[Surface->Element->iSurf], &LightLists,
                                    State->HeatLights[Surface->Element->iSurf], RI, Surface->Element->unk_18,
                                    Surface->Element->unk_1c);
                    }
                    if (RI->PassIndex == 2) {
                        Surface->Element->unk_14 = 1;
                        Surface->Element->unk_18 = 1;
                    }
                    if (bDepth) {
                        Surface->Element->unk_14 = 1;
                    }
                }
            }
        }
    }
    for (; Link; Link = Link->Next) {
        if (Pass && !IsLitBySpot(State, Link->Element, Pass->LightActor)) {
            continue;
        }
        if ((bKind4 && Link->Element->HeatLights) || bKind3
            || (!bSpecialKind && (!bDepth || !Link->Element->unk_a8_b3))) {
            if (Link->Element->Actor->bRenderLast) {
                Last = new(GMem) TList<FDynamicActor *>(Link->Element, Last);
            } else {
                DrawActor(State, Link->Element, 1, Option);
                if (Pass) {
                    Link->Element->bDrawnForLight = 1;
                }
            }
        }
    }
    for (TList<FDynamicActor *> *Late = Last; Late; Late = Late->Next) {
        DrawActor(State, Late->Element, 0, Option);
        if (Pass) {
            Late->Element->bDrawnForLight = 1;
        }
    }
    RI->PopState();
}

// DrawTranslucentLists -- draws what can be seen through, from back to front, then the actors that this has put aside
void DrawTranslucentLists(FLevelRenderState *State, INT Option, bool bKeepRain)
{
    FLevelSceneNode *SceneNode = State->SceneNode;
    FSceneRenderInterface *RI = State->RI;
    TList<FDynamicActor *> **Tail = &State->RainVolumes;
    if (bKeepRain) {
        while (*Tail) {
            Tail = &(*Tail)->Next;
        }
    }
    for (TList<INT> *Link = State->Translucent; Link; Link = Link->Next) {
        INT Index = Link->Element;
        if (Index < 0) {
            RI->SetTransform(0, FMatrix::Identity, 1.0f, 1.0f);
            if (!Option) {
                INT iSurf = -1 - Index;
                FLightLists LightLists;
                GetSurfaceLights(&LightLists, State, iSurf);
                FQueuedSurface *Surface = State->SurfaceLinks[-1 - Index]->Element;
                DrawSurface(SceneNode, iSurf, Surface->unk_c, Surface->unk_4, State->SurfLights[-1 - Index],
                            &LightLists, State->HeatLights[-1 - Index], RI, Surface->unk_18, Surface->unk_1c);
            }
        } else {
            FDynamicActor *DynamicActor = State->DynamicActors[Index];
            UBOOL bPutAside = bKeepRain && ((FActorRenderSlots *)DynamicActor->Actor)->GetEffectKind() == 1;
            if (bPutAside) {
                *Tail = new(GMem) TList<FDynamicActor *>(DynamicActor, 0);
                Tail = &(*Tail)->Next;
            } else {
                DrawActor(State, DynamicActor, 0, Option);
                ResetDynamicActor(DynamicActor);
            }
        }
    }
    for (TList<FDynamicActor *> *Aside = State->TranslucentActors; Aside; Aside = Aside->Next) {
        FDynamicActor *DynamicActor = Aside->Element;
        if (bKeepRain && ((FActorRenderSlots *)DynamicActor->Actor)->GetEffectKind() == 1) {
            *Tail = new(GMem) TList<FDynamicActor *>(DynamicActor, 0);
            Tail = &(*Tail)->Next;
        } else {
            DrawActor(State, DynamicActor, 0, Option);
            ResetDynamicActor(DynamicActor);
        }
    }
}
