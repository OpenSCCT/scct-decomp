// draw_type.h -- EDrawType, how an actor is drawn
// The complete list of the script packages. Members of this type are bytes.
#ifndef VERSUS_ACTOR_DRAW_TYPE_H
#define VERSUS_ACTOR_DRAW_TYPE_H

// Engine.Actor.EDrawType
enum EDrawType {
    DT_None,
    DT_Sprite,
    DT_Mesh,
    DT_Brush,
    DT_RopeSprite,
    DT_VerticalSprite,
    DT_Terraform,
    DT_SpriteAnimOnce,
    DT_StaticMesh,
    DT_Rain,
    DT_Particle,
    DT_AntiPortal,
    DT_FluidSurface,
    DT_SoftBody,
};

#endif
