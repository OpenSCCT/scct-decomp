// versus_translucent_draw_lists.cpp -- draws a level's translucent surfaces and actors from back to
// front (Versus)
//
// The function as in versus_translucent_render.cpp. This file gives its exception clean-up too.
#include "versus_translucent_draw_lists.h"

// FAKEMATCH: the original calls DrawActor, and the inliner expands only that last call. A second
// copy of its body stands in for the expanded one.
inline void DrawPostActor(FLevelRenderState *State, FDynamicActor *Actor, UBOOL UpdateLights,
                          INT Pass)
{
    State->RI->PushState();
    State->RI->SetCullMode(State->SceneNode->Determinant * Actor->Determinant < 0.f);
    if (UpdateLights && Actor->Lights)
        Actor->UpdateLightFade(State->SceneNode);
    Actor->Render(State->SceneNode, Actor->Lights, Actor->Projectors, State->RI, Pass,
                  &State->PostActors);
    State->RI->PopState();
}

// DrawTranslucent, 0x13bc40 (the name is invented)
// Draws every entry of the back-to-front list with the projectors that fall on it, then the
// actors that were put off until the end and the coronas.
void DrawTranslucent(FLevelRenderState &State, TList<FProjectorRenderBatch *> *SavedProjectors,
                     const FViewFrustum &ViewFrustum)
{
    FLevelSceneNode *SceneNode = State.SceneNode;
    FRenderInterface *RI = State.RI;

    for (TList<FTranslucentElement> *Entry = State.Translucent; Entry; Entry = Entry->Next) {
        FTranslucentElement &Element = Entry->Element;
        if (Element.bIsBsp) {
            RI->PushState();
            FBspDrawList DrawList(State.Model);
            FBspNode &Node = State.Model->Nodes(Element.iNode);
            DrawList.SectionIndex = Node.iSection;
            DrawList.Nodes = &Element.iNode;
            DrawList.AddLitNode(Element.iNode, Element.Lights, Element.NumLights,
                                Element.Projectors, Element.NumProjectors, SceneNode);
            DrawList.Render(SceneNode, RI, 3);
            RI->PopState();
        } else {
            FDynamicActor *Actor = Element.DynamicActor;
            if (Actor->Actor->GlassEffect && SceneNode->Viewport->Actor->RendMap == REN_DynLight) {
                INT SavedPass = RI->CurrentPass;
                RI->SetRenderPass(0);
                State.RI->Slot74();
                DrawActor(&State, Actor, 0, 2);
                RI->Slot28(0);
                RI->SetRenderPass(10);
                RI->Slot74();
                RI->Slot44(Actor->Actor->GlassEffect, Actor->BoundingSphere,
                           SceneNode->ViewOrigin);
                DrawActor(&State, Actor, 0, 2);
                State.RI->Slot78();
                RI->SetRenderPass(11);
                DrawActor(&State, Actor, 0, 2);
                RI->Slot2c();
                RI->SetRenderPass(SavedPass);
            } else if (Actor->unk_c4) {
                GFirstStaticMeshPass = 1;
                GNumStaticMeshPasses = 2;
                DrawActor(&State, Actor, 1, 0);
                GFirstStaticMeshPass = 0;
            } else if (CollectActorLights(&State, Actor, ViewFrustum)) {
                AddStaticMeshAndProjectorBatches(&State.Batches, Element.DynamicActor,
                                                 State.SceneNode, State.RI);
                if (State.Batches.unk_10)
                    State.Batches.Render(SceneNode, RI);
            } else {
                DrawActor(&State, Element.DynamicActor, 1, 0);
            }
        }

        if (!SceneNode->Viewport->bHitTesting)
            for (TList<FProjectorRenderBatch *> *Batch = GProjectorList; Batch;
                 Batch = Batch->Next)
                Batch->Element->Render(SceneNode, RI);
        GProjectorList = 0;
    }
    GProjectorList = SavedProjectors;

    for (TList<FDynamicActor *> *Post = State.PostActors; Post; Post = Post->Next)
        DrawPostActor(&State, Post->Element, 1, 0);

    if (!SceneNode->Parent) {
        RI->PushState();
        GCoronaRenderer.Render(SceneNode, RI);
        RI->PopState();
    }
}

void Escape(void *);

// Scaffolding for the link, not part of the unit. The double makes the linker align the stack
// here and arrange the functions below for it, as in retail.
void Driver_BackToFront(FLevelRenderState *State, TList<FProjectorRenderBatch *> *Projectors,
                            const FViewFrustum &ViewFrustum)
{
    double Time;
    Escape(&Time);
    for (INT i = 0; i < 4; i++) {
        DrawTranslucent(State[i], Projectors, ViewFrustum);
        Escape(State);
        DrawTranslucent(State[i + 1], 0, ViewFrustum);
    }
    DrawTranslucent(State[0], Projectors, ViewFrustum);
    Escape(&Time);
    DrawTranslucent(State[1], Projectors, ViewFrustum);
    DrawTranslucent(State[2], 0, ViewFrustum);
    DrawTranslucent(State[3], Projectors, ViewFrustum);
}
