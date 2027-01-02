// scene_actor_drawing.h -- draws one actor of a scene with the lights that reach it
#ifndef CAMPAIGN_RENDER_SCENE_ACTOR_DRAWING_H
#define CAMPAIGN_RENDER_SCENE_ACTOR_DRAWING_H

#include "scene_drawing.h"

// DrawActor -- draws one actor with its own lists of lights. The name is that of Versus.
static void DrawActor(FLevelRenderState *State, FDynamicActor *DynamicActor, UBOOL bOption, INT Option)
{
    DynamicActor->Render(State->SceneNode, DynamicActor->Lights, FLightLists(DynamicActor), DynamicActor->HeatLights,
                         State->RI, bOption, &State->TranslucentActors, Option);
}

#endif // CAMPAIGN_RENDER_SCENE_ACTOR_DRAWING_H
