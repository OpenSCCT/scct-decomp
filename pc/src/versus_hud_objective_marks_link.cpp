// versus_hud_objective_marks_link.cpp -- link context of versus_hud_objective_marks.cpp: the scene
// and matrix functions that it calls
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_hud_objective_marks_layout.h"

class AViewpointActor : public AActor {
public:
    virtual void GetViewpoint(FVector *Location, FRotator *Rotation);
};
void PrepareLevel(ULevel *Level);
void SetUpActorScene(FSceneNode *Node);
struct USceneModel {
    BYTE unk_0[0xd8];
    INT  NodeCount;
    void Rebuild();
    FPointRegion PointRegion(AZoneInfo *DefaultZone, const FVector &Location) const;
};

// FAKEMATCH: the original is FSceneNode::FSceneNode, 0x115450
__declspec(noinline) FSceneNode::FSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget)
{
    Parent = 0;
    Viewport = InViewport;
    RenderTarget = InRenderTarget;
    Recursion = 0;
    Level = Viewport->Actor->XLevel;
    Model = Level->Model;
    ViewZone = -1;
    InvisibleZone = -1;
    ViewActor = 0;
    Flags = 0;
    if (!((USceneModel *)Model)->NodeCount)
        ((USceneModel *)Model)->Rebuild();
    if (!((INT *)Level)[0x4ae0 / 4])
        PrepareLevel(Level);
}

// FAKEMATCH: the original is FActorSceneNode::FActorSceneNode, 0x1165a0
FActorSceneNode::FActorSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget,
                                 AActor *InViewActor, AActor *InCameraActor, FLOAT InFovAngle)
    : FSceneNode(InViewport, InRenderTarget)
{
    ((AViewpointActor *)InViewActor)->GetViewpoint(&ViewOrigin, &ViewRotation);
    ((USceneModel *)Model)->PointRegion((AZoneInfo *)InCameraActor->Level, ViewOrigin);
    ViewActor = InCameraActor;
    ViewZone = ((INT *)Viewport)[0x14c / 4]
        ? 0 : ((USceneModel *)Model)
                  ->PointRegion((AZoneInfo *)InCameraActor->Level, ViewOrigin).ZoneNumber;
    FovAngle = InFovAngle;
    SetUpActorScene(this);
}

// FSceneNode::Project (0x112d60): from the level to the screen, with the depth
FPlane FSceneNode::Project(const FVector &Point)
{
    FPlane Result = WorldToScreen.TransformFPlane(FPlane(Point, 1.0f));
    FLOAT RHW = 1.0f / Result.W;
    return FPlane(Result.X * RHW, Result.Y * RHW, Result.Z * RHW, Result.W);
}

// FMatrix::TransformFVector (0x4ff40)
FVector FMatrix::TransformFVector(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
}

struct ASFlag_eventCheckDropZone_Parms {
    ASFlagDropZone *Zone;
    UBOOL           ReturnValue;
};

// ASFlag::eventCheckDropZone (0x1b97b0): runs the script event
UBOOL ASFlag::eventCheckDropZone(ASFlagDropZone *Zone)
{
    ASFlag_eventCheckDropZone_Parms Parms;
    Parms.Zone = Zone;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CheckDropZone, 0), &Parms, 0);
    return Parms.ReturnValue;
}
