// actor_script_pointers.h -- the pointer wrappers that the scripts declare
// AActor declares the pointers themselves, so nothing uses these. The header gives the fold one
// definition to put in place of the copies. It goes when no source includes it any more.
#ifndef VERSUS_ACTOR_ACTOR_SCRIPT_POINTERS_H
#define VERSUS_ACTOR_ACTOR_SCRIPT_POINTERS_H

#include "../../unreal_types.h"

// Engine.Actor.ProjectorRenderInfoPtr
struct FProjectorRenderInfoPtr {
    INT Ptr;
};

// Engine.Actor.StaticMeshProjectorRenderInfoPtr
struct FStaticMeshProjectorRenderInfoPtr {
    INT Ptr;
};

// Engine.Actor.ActorRenderDataPtr
struct FActorRenderDataPtr {
    INT Ptr;
};

// Engine.Actor.LightRenderDataPtr
struct FLightRenderDataPtr {
    INT Ptr;
};

#endif
