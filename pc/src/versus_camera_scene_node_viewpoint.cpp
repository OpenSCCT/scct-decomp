// versus_camera_scene_node_viewpoint.cpp -- the view of the level from an actor's viewpoint
#define VERSUS_PLANE_FLOATS_CALLED   // retail calls the copy out of line
#include "versus_game_engine_draw_layout.h"

class AZoneInfo;

struct FPointRegion {
    AZoneInfo *Zone;
    INT        iLeaf;
    BYTE       ZoneNumber;
};

class UModel : public UObject {
public:
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location) const;
};

// FCameraSceneNode::FCameraSceneNode: ViewActor's level is seen from where CameraActor looks
//
// FAKEMATCH: the header declares UpdateMatrices __stdcall. It is an ordinary member (0x116670) that
// the link gives its object on the stack.
FCameraSceneNode::FCameraSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget,
                                   AActor *InViewActor, AActor *CameraActor, FLOAT InFovAngle)
    : FLevelSceneNode(InViewport, InRenderTarget)
{
    CameraActor->GetViewpoint(ViewOrigin, ViewRotation);
    Model->PointRegion((AZoneInfo *)InViewActor->Level, ViewOrigin);
    ViewActor = InViewActor;
    ViewZone = Viewport->Precaching
        ? 0 : Model->PointRegion((AZoneInfo *)InViewActor->Level, ViewOrigin).ZoneNumber;
    FovAngle = InFovAngle;
    UpdateMatrices();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CameraSceneNodeViewpoint(UViewport *Viewport, FRenderTarget *Target, AActor *Actor,
                                     AActor *Camera, FCameraSceneNode *Mem)
{
    Escape(new(Mem) FCameraSceneNode(Viewport, Target, Actor, Camera, 90.f));
    Escape(new(Mem + 1) FCameraSceneNode(Viewport, Target, Camera, Actor, 75.f));
}
