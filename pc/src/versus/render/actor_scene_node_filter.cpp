// actor_scene_node_filter.cpp -- which actors the shadow scene draws
//
// FActorSceneNode draws one actor from a light's point of view (render/actor_scene_node.cpp). The
// slot name and the name of the flag are invented.
#include "../build.h"
#include "../../unreal_types.h"
#include "../actor/actor.h"


class FActorSceneNode {
public:
    virtual UBOOL FilterActor(AActor *Actor);
};

// FActorSceneNode::FilterActor accepts an actor only with the flag set
UBOOL FActorSceneNode::FilterActor(AActor *Actor)
{
    if (Actor && !Actor->bActorShadows)
        return 0;
    return 1;
}
