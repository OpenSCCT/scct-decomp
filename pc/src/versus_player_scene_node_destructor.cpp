// versus_player_scene_node_destructor.cpp -- the scene node UGameEngine::Draw puts on its stack
//
// Only the ends of the class chain are here. The level and camera nodes between them, and every
// member, are left out: the destructor stores the vtable of FSceneNode and touches nothing else.

class FSceneNode {
public:
    virtual ~FSceneNode() {}
};

// Its destructor is the implicit one: an unwind step of UGameEngine::Draw calls it.
class FPlayerSceneNode : public FSceneNode {
public:
    FPlayerSceneNode();
};

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Node(FPlayerSceneNode *Node)
{
    FPlayerSceneNode Local;
    Escape(&Local);
    Escape(Node);
}
