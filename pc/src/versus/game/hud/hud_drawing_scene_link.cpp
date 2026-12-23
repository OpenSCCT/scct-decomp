// hud_drawing_scene_link.cpp -- link context for the functions of ASHud that project
// points of the level on the screen
//
// Never a unit of its own. The bodies tell the link which registers these engine functions take
// their arguments in and that the projection throws nothing.
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "hud_drawing_scene.h"

class USceneModel : public UObject {
public:
    BYTE unk_28[0xd8 - 0x28];
    INT  NodeCount;

    void Rebuild();
    FPointRegion PointRegion(AZoneInfo *DefaultZone, const FVector &Location) const;
};

class USceneLevel : public UObject {
public:
    BYTE    unk_28[0x13c - 0x28];
    UModel *Model;
    BYTE    unk_140[0x4ae0 - 0x140];
    INT     Ready;
};

void SetUpActorScene(FSceneNode *Node);

class AViewpointActor : public AActor {
public:
    virtual void GetViewpoint(FVector *Location, FRotator *Rotation);
};

void PrepareLevel(ULevel *Level);

// FSceneNode::FSceneNode (retail 0x115450)
__declspec(noinline) FSceneNode::FSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget)
{
    Parent = 0;
    Viewport = InViewport;
    RenderTarget = InRenderTarget;
    Recursion = 0;
    Level = Viewport->Actor->XLevel;
    Model = ((USceneLevel *)Level)->Model;
    ViewZone = -1;
    InvisibleZone = -1;
    ViewActor = 0;
    Flags = 0;
    if (!((USceneModel *)Model)->NodeCount)
        ((USceneModel *)Model)->Rebuild();
    if (!((USceneLevel *)Level)->Ready)
        PrepareLevel(Level);
}

// FActorSceneNode::FActorSceneNode (retail 0x1165a0)
FActorSceneNode::FActorSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget,
                                 AActor *InViewActor, AActor *InCameraActor, FLOAT InFovAngle)
    : FSceneNode(InViewport, InRenderTarget)
{
    ((AViewpointActor *)InViewActor)->GetViewpoint(&ViewOrigin, &ViewRotation);
    ((USceneModel *)Model)->PointRegion((AZoneInfo *)InCameraActor->Level, ViewOrigin);
    ViewActor = InCameraActor;
    ViewZone = Viewport->Precaching
        ? 0 : ((USceneModel *)Model)->PointRegion((AZoneInfo *)InCameraActor->Level, ViewOrigin).ZoneNumber;
    FovAngle = InFovAngle;
    SetUpActorScene(this);
}

// FSceneNode::Project (retail 0x112d60)
__declspec(noinline) FPlane FSceneNode::Project(const FVector &Point)
{
    FPlane Result = WorldToScreen.TransformFPlane(FPlane(Point, 1.0f));
    FLOAT RHW = 1.0f / Result.W;
    return FPlane(Result.X * RHW, Result.Y * RHW, Result.Z * RHW, Result.W);
}

// FMatrix::TransformFVector (retail 0x4ff40)
__declspec(noinline) FVector FMatrix::TransformFVector(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
}
