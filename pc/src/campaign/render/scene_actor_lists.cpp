// scene_actor_lists.cpp -- draws the lists of actors that a scene has collected
//
// The names of the functions are invented.
#include "scene_actor_drawing.h"

// DrawMainLists -- draws the actors of the main list and the surfaces that wait between its two halves
void DrawMainLists(FLevelRenderState *State, FRenderInterface *RI, INT Option)
{
    RI->SetTransform(2, State->SceneNode->CameraToScreen, 1.0f, 1.0f);
    RI->SetTransform(1, State->SceneNode->WorldToCamera, 1.0f, 1.0f);
    TList<FDynamicActor *> *Link;
    for (Link = State->unk_8ec; Link && Link != State->unk_8e8; Link = Link->Next) {
        DrawActor(State, Link->Element, 0, Option);
    }
    RI->SetTransform(0, FMatrix::Identity, 1.0f, 1.0f);
    if (!Option) {
        for (TList<FQueuedSurface *> *Surface = State->QueuedSurfaces; Surface; Surface = Surface->Next) {
            DrawSurface(State->SceneNode, Surface->Element->iSurf, Surface->Element->unk_c, Surface->Element->unk_4, 0, 0,
                        0, RI, Surface->Element->unk_18, Surface->Element->unk_1c);
        }
    }
    for (; Link; Link = Link->Next) {
        DrawActor(State, Link->Element, 0, Option);
    }
}

// DrawGlassActors -- draws the actors of one of the lists in a pass of its own
void DrawGlassActors(FLevelRenderState *State, FRenderInterface *RI, INT Option)
{
    RI->PassType = 2;
    for (TList<FDynamicActor *> *Link = State->unk_8c8; Link; Link = Link->Next) {
        DrawActor(State, Link->Element, 0, Option);
        ResetDynamicActor(Link->Element);
    }
    RI->PassType = 1;
}

// DrawLateActors -- draws the actors of the list for the ordinary pass
void DrawLateActors(FLevelRenderState *State, FRenderInterface *RI, INT Option)
{
    for (TList<FDynamicActor *> *Link = State->unk_8b4; Link; Link = Link->Next) {
        DrawActor(State, Link->Element, 0, Option);
        ResetDynamicActor(Link->Element);
    }
}

// DrawRainVolumes -- draws the volumes of rain that were put aside
void DrawRainVolumes(FLevelRenderState *State, INT Option)
{
    State->RI->PassType = 2;
    for (TList<FDynamicActor *> *Link = State->RainVolumes; Link; Link = Link->Next) {
        DrawActor(State, Link->Element, 0, Option);
        ResetDynamicActor(Link->Element);
    }
    State->RI->PassType = 1;
}

// DrawUnk8f0 -- draws a list of actors without fog and marks the stencil
void DrawUnk8f0(FLevelRenderState *State, INT, UBOOL bSkip)
{
    if (State->unk_8f0) {
        FSceneRenderInterface *RI = State->RI;
        FLevelSceneNode *SceneNode = State->SceneNode;
        if (!bSkip && !SceneNode->AsShadowSceneNode() && !State->SceneNode->VirtualSlot8()) {
            RI->VirtualSlot95(true);
            UBOOL bFog;
            FLOAT FogStart;
            FLOAT FogEnd;
            BYTE Unused1;
            FColor FogColor;
            BYTE Unused2;
            RI->GetFog(bFog, FogStart, FogEnd, Unused1, FogColor, Unused2);
            // The sixth value goes in the place of the color.
            RI->SetFog(0, 0, 0, 0, (FColor &)Unused2, 1);
            RI->SetStencilMode(2);
            for (TList<FDynamicActor *> *Link = State->unk_8f0; Link; Link = Link->Next) {
                DrawActor(State, Link->Element, 1, 0);
            }
            RI->SetStencilMode(0);
            RI->SetFog(bFog, FogStart, FogEnd, Unused1, FogColor, Unused2);
            RI->VirtualSlot95(false);
        }
    }
}

// DrawUnk8f4 -- draws the other list of actors without fog and marks the stencil
void DrawUnk8f4(FLevelRenderState *State, INT, UBOOL bSkip)
{
    if (State->unk_8f4) {
        FSceneRenderInterface *RI = State->RI;
        FLevelSceneNode *SceneNode = State->SceneNode;
        if (!bSkip && !SceneNode->AsShadowSceneNode() && !State->SceneNode->VirtualSlot8()) {
            UBOOL bFog;
            FLOAT FogStart;
            FLOAT FogEnd;
            BYTE Unused1;
            FColor FogColor;
            BYTE Unused2;
            RI->GetFog(bFog, FogStart, FogEnd, Unused1, FogColor, Unused2);
            // The sixth value goes in the place of the color.
            RI->SetFog(0, 0, 0, 0, (FColor &)Unused2, 1);
            RI->SetStencilMode(2);
            for (TList<FDynamicActor *> *Link = State->unk_8f4; Link; Link = Link->Next) {
                DrawActor(State, Link->Element, 1, 0);
            }
            RI->SetStencilMode(0);
            RI->SetFog(bFog, FogStart, FogEnd, Unused1, FogColor, Unused2);
        }
    }
}

// DrawUnk988 -- draws the actors that came last, those with a transparent pass behind the others. Rain can be put
// aside for DrawRainVolumes.
void DrawUnk988(FLevelRenderState *State, FRenderInterface *RI, INT Option, bool bKeepRain)
{
    TList<FDynamicActor *> *Transparent = 0;
    while (State->unk_988) {
        ResetDynamicActor(State->unk_988->Element);
        if (State->unk_988->Element->Actor->bHasTransparentRenderPass) {
            TList<FDynamicActor *> *Next = State->unk_988->Next;
            State->unk_988->Next = Transparent;
            Transparent = State->unk_988;
            State->unk_988 = Next;
        } else {
            FDynamicActor *DynamicActor = State->unk_988->Element;
            DynamicActor->Render(State->SceneNode, DynamicActor->Lights, FLightLists(DynamicActor),
                                 DynamicActor->HeatLights, State->RI, 0, &State->TranslucentActors, Option);
            State->unk_988 = State->unk_988->Next;
        }
    }
    TList<FDynamicActor *> **Tail = &State->RainVolumes;
    if (bKeepRain) {
        while (*Tail) {
            Tail = &(*Tail)->Next;
        }
    }
    RI->PassType = 2;
    for (; Transparent; Transparent = Transparent->Next) {
        FDynamicActor *DynamicActor = Transparent->Element;
        if (bKeepRain && DynamicActor->Actor->IsA(AERainVolume::StaticClass())) {
            *Tail = new(GMem) TList<FDynamicActor *>(DynamicActor, 0);
            Tail = &(*Tail)->Next;
        } else {
            DynamicActor->Render(State->SceneNode, DynamicActor->Lights, FLightLists(DynamicActor),
                                 DynamicActor->HeatLights, State->RI, 0, &State->TranslucentActors, Option);
        }
    }
    RI->PassType = 1;
}

// DrawGlowingLists -- draws a list of actors and one of surfaces with the glow that the level asks for
void DrawGlowingLists(FLevelRenderState *State, FRenderInterface *RI, INT Option)
{
    FLOAT SavedGlowBoost = GlowBoost(RI);
    if (State->SceneNode->unk_20c && State->Level->GetLevelInfo()) {
        GlowBoost(RI) = State->Level->GetLevelInfo()->NV_GlowBoost;
    }
    for (TList<FDynamicActor *> *Link = State->unk_8c0; Link; Link = Link->Next) {
        DrawActor(State, Link->Element, 0, Option);
    }
    INT SavedRendMap = State->SceneNode->Viewport->Actor->RendMap;
    State->SceneNode->Viewport->Actor->RendMap = 6;
    RI->SetTransform(0, FMatrix::Identity, 1.0f, 1.0f);
    if (!Option) {
        for (TList<FQueuedSurface *> *Surface = State->unk_8c4; Surface; Surface = Surface->Next) {
            DrawSurface(State->SceneNode, Surface->Element->iSurf, Surface->Element->unk_c, Surface->Element->unk_4, 0, 0,
                        0, RI, Surface->Element->unk_18, Surface->Element->unk_1c);
        }
    }
    State->SceneNode->Viewport->Actor->RendMap = SavedRendMap;
    GlowBoost(RI) = SavedGlowBoost;
}

// DrawUnlitLists -- draws the surfaces and the actors of the main list with their own lights alone
void DrawUnlitLists(FLevelRenderState *State, FRenderInterface *RI, INT Option)
{
    RI->PassType = 1;
    FLightLists NoLights;
    RI->SetTransform(0, FMatrix::Identity, 1.0f, 1.0f);
    if (!Option) {
        for (TList<FQueuedSurface *> *Surface = State->QueuedSurfaces; Surface; Surface = Surface->Next) {
            DrawSurface(State->SceneNode, Surface->Element->iSurf, Surface->Element->unk_c, Surface->Element->unk_4,
                        State->SurfLights[Surface->Element->iSurf], &NoLights, 0, RI, 0, 0);
        }
    }
    for (TList<FDynamicActor *> *Link = State->unk_8ec; Link; Link = Link->Next) {
        DrawActor(State, Link->Element, 0, Option);
        ResetDynamicActor(Link->Element);
    }
}

// DrawUnk980 -- draws a list of actors with the glow that the level asks for and marks the stencil
void DrawUnk980(FLevelRenderState *State, UBOOL bSkip)
{
    if (State->unk_980) {
        FLevelSceneNode *SceneNode = State->SceneNode;
        FSceneRenderInterface *RI = State->RI;
        FLOAT SavedGlowBoost = GlowBoost(RI);
        if (SceneNode->unk_20c && State->Level->GetLevelInfo()) {
            GlowBoost(RI) = State->Level->GetLevelInfo()->NV_GlowBoost;
        }
        if (!bSkip && !SceneNode->AsShadowSceneNode() && !State->SceneNode->VirtualSlot8()) {
            RI->SetStencilMode(2);
            for (TList<FDynamicActor *> *Link = State->unk_980; Link; Link = Link->Next) {
                DrawActor(State, Link->Element, 1, 0);
            }
            RI->SetStencilMode(0);
        }
        GlowBoost(RI) = SavedGlowBoost;
    }
}
