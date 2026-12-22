// versus_scene_node_destroy_users.cpp -- ordinary callers of the scene node destructors, as context
//
// Never a unit. Compiled without /GL. A virtual destructor keeps the ordinary member convention in
// retail, where the exception clean-up of a constructor or of a local node passes it the object in
// ecx. These qualified calls hold the link to that convention.
class FLevelSceneNode {
public:
    virtual ~FLevelSceneNode();
};

class FCameraSceneNode : public FLevelSceneNode {
public:
    virtual ~FCameraSceneNode();
};

class FActorSceneNode : public FLevelSceneNode {
public:
    virtual ~FActorSceneNode();
};

// Scaffolding for the link, not part of any unit.
void DestroySceneNodes(FLevelSceneNode *Level, FCameraSceneNode *Camera, FActorSceneNode *Actor)
{
    Level->FLevelSceneNode::~FLevelSceneNode();
    Camera->FCameraSceneNode::~FCameraSceneNode();
    Actor->FActorSceneNode::~FActorSceneNode();
}
