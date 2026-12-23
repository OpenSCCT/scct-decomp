// scene_node_destroy_users.cpp -- ordinary callers of the scene node destructors, as context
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
