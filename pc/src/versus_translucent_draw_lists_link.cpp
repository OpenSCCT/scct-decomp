// versus_translucent_draw_lists_link.cpp -- link context for versus_translucent_draw_lists.cpp (Versus)
#include "versus_translucent_draw_lists.h"

// DrawActor
// FAKEMATCH: the original is DrawActor, 0x1371d0, without the noinline: retail calls it four times
// from DrawTranslucent. Its recorded source is versus_level_projectors.cpp.
__declspec(noinline) void DrawActor(FLevelRenderState *State, FDynamicActor *Actor,
                                    UBOOL UpdateLights, INT Pass)
{
    State->RI->PushState();
    State->RI->SetCullMode(State->SceneNode->Determinant * Actor->Determinant < 0.f);
    if (UpdateLights && Actor->Lights)
        Actor->UpdateLightFade(State->SceneNode);
    Actor->Render(State->SceneNode, Actor->Lights, Actor->Projectors, State->RI, Pass,
                  &State->PostActors);
    State->RI->PopState();
}

INT Sink(INT A, INT B, INT C, INT D);

// FBspDrawList::AddLitNode
// FAKEMATCH: the original clips the node against its lights and projectors, 0x14e9f0
// (versus_bsp_lit_node.cpp). This body only gives the call the same convention: the object on the
// stack.
__declspec(noinline) void FBspDrawList::AddLitNode(INT iNode, FDynamicLight **Lights,
                                                   INT NumLights,
                                                   FProjectorRenderInfo **Projectors,
                                                   INT NumProjectors, FLevelSceneNode *SceneNode)
{
    INT Local[24];
    for (INT i = 0; i < NumLights; i++) {
        INT A = Sink(1, 2, iNode, (INT)Local);
        INT B = Sink((INT)Lights[i], 2, 3, A), C = Sink((INT)this, NumLights, 3, B);
        INT D = Sink(1, (INT)SceneNode, C, B);
        for (INT j = 0; j < NumProjectors; j++)
            Sink((INT)Projectors[j], A * B, C + D, Model->Nodes(iNode).iSection);
        NumNodes += A + B * C + D;
    }
}
