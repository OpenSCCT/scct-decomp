// versus_camera_scene_node_link.cpp -- bodies the camera scene node's constructors need in the link
//
// Not a reconstruction and never a unit: the link takes register conventions from these bodies.
#include "versus_build.h"
#include "versus_pawn_action_events.h"
#include "versus_scene_level_types.h"
#include "versus_scene_model_types.h"
#include "versus_canvas.h"
#include "versus_viewport_types.h"
#include "versus_scene_node_types.h"

void Escape(void *);

// FAKEMATCH: the original is UModel::BuildRenderData, 0x1090c0
__declspec(noinline) void UModel::BuildRenderData()
{
    Escape(this);
    Escape(&Sections);
}

// FLevelSceneNode::FLevelSceneNode, 0x115450
__declspec(noinline) FLevelSceneNode::FLevelSceneNode(UViewport *InViewport,
                                                      FRenderTarget *InTarget)
    : FSceneNode(InViewport, InTarget)
{
    Level = InViewport->Actor->XLevel;
    Model = Level->Model;
    ViewZone = -1;
    InvisibleZone = -1;
    ViewActor = 0;
    StencilRef = 0;
    if (!Model->Sections.ArrayNum)
        Model->BuildRenderData();
    if (!Level->unk_4ae0)
        Level->BuildRenderData();
}
