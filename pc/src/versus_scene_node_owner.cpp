// versus_scene_node_owner.cpp -- the scene that a spotlight's shadow scene belongs to
//
// The classes and the member are those of versus_spot_shadow_scene.h.

#include "versus_build.h"
#include "unreal_types.h"

class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual FSceneNode *AsSceneNode();
};

class FLevelSceneNode : public FSceneNode {
public:
    BYTE unk_4[0x1d8 - 0x4];
};

class FSpotShadowSceneNode : public FLevelSceneNode {
public:
    virtual FSceneNode *AsSceneNode();

    FLevelSceneNode *ViewScene;     // 0x1d8
};

// 0x117c90: FSpotShadowSceneNode::AsSceneNode
FSceneNode *FSpotShadowSceneNode::AsSceneNode()
{
    return ViewScene;
}
