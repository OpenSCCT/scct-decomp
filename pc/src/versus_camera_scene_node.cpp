// versus_camera_scene_node.cpp -- the view of the level from a camera at a given place
#include "versus_build.h"
#include "versus_pawn_action_events.h"
#include "versus_scene_level_types.h"
#include "versus_scene_model_types.h"
#include "versus_canvas.h"
#include "versus_viewport_types.h"
#include "versus_scene_node_types.h"

// FCameraSceneNode::FCameraSceneNode
FCameraSceneNode::FCameraSceneNode(UViewport *InViewport, FRenderTarget *InTarget,
                                   AActor *CameraActor, const FVector &Location,
                                   const FRotator &Rotation, FLOAT FOV)
    : FLevelSceneNode(InViewport, InTarget)
{
    Model->PointRegion(CameraActor->Level, Location);
    ViewOrigin = Location;
    ViewActor = CameraActor;
    ViewZone =
        Viewport->Precaching ? 0 : Model->PointRegion(CameraActor->Level, ViewOrigin).ZoneNumber;
    ViewRotation = Rotation;
    FovAngle = FOV;
    UpdateMatrices();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_CameraSceneNode(UViewport *Viewport, FRenderTarget *Target, AActor *Actor,
                            FVector *Location, FRotator *Rotation, FCameraSceneNode *Mem)
{
    Escape(new(Mem) FCameraSceneNode(Viewport, Target, Actor, *Location, *Rotation, 90.f));
    Escape(new(Mem + 1) FCameraSceneNode(Viewport, Target, Actor, Location[1], Rotation[1], 75.f));
}
