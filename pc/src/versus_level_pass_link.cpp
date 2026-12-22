// versus_level_pass_link.cpp -- link context for versus_level_pass.cpp (Versus)
//
// The two visibility tests of the level scene node, as their recorded source versus_level_draw.cpp
// has them, so that the link gives them the register conventions of the executable.
#include "versus_build.h"
#include "versus_arrays.h"
#include "versus_pawn_action_events.h"
#include "versus_scene_level_types.h"
#include "versus_scene_node_types.h"
#include "versus_scene_model_types.h"
#include "versus_level_render_state.h"

struct FBspSection;

class UStaticMesh : public UPrimitive {
public:
    BYTE unk_50[0x140 - 0x50];
    UBOOL UseSimpleLineCollision, UseSimpleBoxCollision, UseVertexColor;
};

struct FTranslucentListNode {
    UBOOL bIsBsp;
    union {
        INT iNode;
        FDynamicActor *DynamicActor;
    };
    BYTE unk_08[0x18 - 0x08];
    FTranslucentListNode *Next;
};

enum { DT_StaticMesh = 8 };

// FLevelSceneNode::IsBspSectionVisible, 0x1171f0
UBOOL FLevelSceneNode::IsBspSectionVisible(INT Section) const
{
    if (RenderState->SectionDrawLists[Section])
        return 1;
    for (FTranslucentListNode *Node = RenderState->Translucent; Node; Node = Node->Next)
        if (Node->bIsBsp && Section == RenderState->Model->Nodes(Node->iNode).iSection)
            return 1;
    return 0;
}

// FLevelSceneNode::IsActorVisible, 0x117250
UBOOL FLevelSceneNode::IsActorVisible(AActor *Actor, bool UseStaticMeshLists) const
{
    TList<FDynamicActor *> *List;
    if (UseStaticMeshLists && Actor->DrawType == DT_StaticMesh && Actor->bStatic &&
        !Actor->Projectors.ArrayNum && Actor->StaticMesh && !Actor->StaticMesh->UseVertexColor) {
        for (List = RenderState->StaticActors; List; List = List->Next)
            if (List->Element->Actor == Actor)
                return 1;
    } else {
        for (List = RenderState->Actors; List; List = List->Next)
            if (List->Element->Actor == Actor)
                return 1;
    }
    for (FTranslucentListNode *Node = RenderState->Translucent; Node; Node = Node->Next)
        if (!Node->bIsBsp && Node->DynamicActor->Actor == Actor)
            return 1;
    return 0;
}
