// versus_actor_scene_node_slots.cpp -- slot 1 of the scene node vtable 0x10c04304
//
// The class, member and slot names are invented from their roles.
#include "versus_build.h"
#include "unreal_types.h"


class FSceneNode;

class UViewport {
public:
    BYTE unk_0[0x144];
    FSceneNode *SceneNode;                  // 0x144
};

class FSceneNode {
public:
    virtual void VirtualSlot0();
    virtual FSceneNode *GetViewportSceneNode();

    UViewport *Viewport;                    // 0x04
};

class FCameraSceneNode : public FSceneNode {
public:
    virtual FSceneNode *GetViewportSceneNode();
};

// FCameraSceneNode::GetViewportSceneNode (0xe3d80): the node the viewport draws with, or this one
FSceneNode *FCameraSceneNode::GetViewportSceneNode()
{
    if (Viewport->SceneNode)
        return Viewport->SceneNode;
    return this;
}
