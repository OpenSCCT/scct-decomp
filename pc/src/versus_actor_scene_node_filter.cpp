// versus_actor_scene_node_filter.cpp -- which actors the shadow scene draws
//
// FActorSceneNode draws one actor from a light's point of view (versus_vd6_item_0195.cpp). The slot
// name and the name of the flag are invented.
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;

class AActor {
public:
    BYTE  unk_000[0x2e8];
    DWORD unk_2e8_0 : 3;                // 0x2e8
    DWORD unk_2e8_3 : 1;
};

class FActorSceneNode {
public:
    virtual UBOOL FilterActor(AActor *Actor);
};

// FActorSceneNode::FilterActor accepts an actor only with the flag set
UBOOL FActorSceneNode::FilterActor(AActor *Actor)
{
    if (Actor && !Actor->unk_2e8_3)
        return 0;
    return 1;
}
