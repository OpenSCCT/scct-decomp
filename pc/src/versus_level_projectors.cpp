// versus_level_projectors.cpp -- draws a level's surfaces and actors with their projectors (Versus)
#include "versus_build.h"
#include "versus_pawn_action_events.h"
#include "versus_scene_node_types.h"
#include "versus_level_render_state.h"
#include "versus_viewport_types.h"
#include "versus_render_transform_target.h"
#include "versus_projector_batch.h"

class FBspDrawList {
public:
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI, DWORD Flags);
};

extern TList<FProjectorRenderBatch *> *GProjectorList;

// The special vision modes, which draw their actors without fading lights and without projectors.
inline UBOOL IsSpecialRendMap(INT RendMap)
{
    return RendMap == 0x23 || RendMap == 0x24 || RendMap == 0x26;
}

// DrawActor, 0x1371d0
void DrawActor(FLevelRenderState *State, FDynamicActor *Actor, UBOOL UpdateLights, INT Pass)
{
    State->RI->PushState();
    State->RI->SetCullMode(State->SceneNode->Determinant * Actor->Determinant < 0.f);
    if (UpdateLights && Actor->Lights)
        Actor->UpdateLightFade(State->SceneNode);
    Actor->Render(State->SceneNode, Actor->Lights, Actor->Projectors, State->RI, Pass,
                  &State->PostActors);
    State->RI->PopState();
}

// DrawLevelProjectors, 0x13b900
void DrawLevelProjectors(FLevelRenderState &State, UBOOL AllSections, UBOOL Pass)
{
    FRenderInterface *RI = State.RI;
    TList<INT> *Section;
    TList<FDynamicActor *> *List;

    RI->PushState();
    RI->TransformTarget->SetTransform(RI, 0, GIdentityMatrix);

    if (AllSections) {
        for (Section = State.SectionList; Section; Section = Section->Next)
            State.SectionDrawLists[Section->Element]->Render(State.SceneNode, RI, 7);
    } else {
        for (Section = State.SectionList; Section; Section = Section->Next)
            if (!State.SectionProjectors[Section->Element])
                State.SectionDrawLists[Section->Element]->Render(State.SceneNode, RI, 3);
            else
                State.SectionDrawLists[Section->Element]->Render(State.SceneNode, RI, 2);
    }

    if (!IsSpecialRendMap(State.SceneNode->Viewport->Actor->RendMap)) {
        for (List = State.Actors; List; List = List->Next)
            DrawActor(&State, List->Element, 1, Pass);
    } else {
        for (List = State.Actors; List; List = List->Next)
            DrawActor(&State, List->Element, 0, Pass);
    }
    if (AllSections) {
        for (List = State.LightFriendlyActors; List; List = List->Next)
            DrawActor(&State, List->Element, 0, Pass);
        for (List = State.RegularActors; List; List = List->Next)
            DrawActor(&State, List->Element, 0, Pass);
    }

    if (!State.SceneNode->Viewport->bHitTesting &&
        !IsSpecialRendMap(State.SceneNode->Viewport->Actor->RendMap)) {
        for (TList<FProjectorRenderBatch *> *Batch = GProjectorList; Batch; Batch = Batch->Next)
            Batch->Element->Render(State.SceneNode, RI);
    }
    GProjectorList = 0;
    RI->PopState();
}

void Escape(void *);

// Scaffolding for the link, not part of the unit. The double makes the linker align the stack
// here and pad the functions below, as both retail functions are padded. Which retail caller
// aligns the stack is not established.
void Driver_LevelProjectors(FLevelRenderState *State, FDynamicActor *Actor, UBOOL A, INT Pass)
{
    double Time;
    Escape(&Time);
    for (INT i = 0; i < 4; i++) {
        DrawLevelProjectors(State[i], 0, 1);
        DrawLevelProjectors(State[i], 1, 0);
        Escape(State);
        if (A) {
            if (Pass) {
                DrawActor(State, Actor, A, Pass);
                Escape(State);
                DrawActor(State, Actor, 1, 0);
            } else {
                DrawActor(State, Actor, A, 2);
            }
        }
    }
    DrawLevelProjectors(State[0], 1, 0);
    DrawLevelProjectors(State[1], A, Pass);
    Escape(&Time);
    DrawLevelProjectors(State[2], A, 0);
    DrawLevelProjectors(State[3], 0, Pass);
}
