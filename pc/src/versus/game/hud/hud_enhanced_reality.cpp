// hud_enhanced_reality.cpp -- the marks that the HUD puts over the scene

#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_drawing_layout.h"
#include "../../math/core_math.h"

#include "hud_drawing_scene.h"

// ASHud::DrawEnhancedReality (name invented)
void ASHud::DrawEnhancedReality(UCanvas *Canvas)
{
    if (EnhancedRealityLevel == 1)
        UnkFunc_10af8c00(Canvas, 0);
    UnkFunc_10afb090(Canvas);
    DrawReticuleSpot(Canvas);
    Canvas->RenderMotionTracking(
        this, ((ASPlayerController *)PlayerOwner)->Goggle->MotionTrackingVision,
        Level->TimeSeconds);
}

// Scaffolding for the link, not part of the unit.
void Driver_HudEnhancedReality(ASHud *Hud, UCanvas *Canvas)
{
    Hud->DrawEnhancedReality(Canvas);
    Hud[1].DrawEnhancedReality(Canvas + 1);
}

// The link reads the functions below as context. Other sources record them.

void DrawAt(UCanvas *Canvas, FLOAT X, FLOAT Y, FLOAT Size, INT Index);     // name invented
void ProjectPoints(FVector *Points, INT Index);     // name invented

// FAKEMATCH: the original is 0x1f8c00, a drawing function of 9345 bytes; this only takes its
// arguments in the same places
__declspec(noinline) void ASHud::UnkFunc_10af8c00(UCanvas *Canvas, UBOOL unk_2)
{
    FVector Points[8];
    ProjectPoints(Points, 1);
    for (INT i = 0; i < 8; i++)
        for (INT j = i; j < 64; j++)
            for (INT k = j; k < 32; k++)
                for (INT m = k; m < 16; m++)
                    DrawAt((UCanvas *)m, Points[i].X, j, k, i * j + k * m);
    if (unk_2)
        DrawAt(Canvas, 0, 0, 0, AlarmsList.Num());
}

// Scaffolding for the link, not part of the unit.
void Driver_HudObjectivesLink(ASHud *Hud, UCanvas *Canvas)
{
    Hud->UnkFunc_10af8c00(Canvas, 1);
    Hud[1].UnkFunc_10af8c00(Canvas + 1, 0);
}

// Never a unit of its own. The bodies tell the link which registers these engine functions take
// their arguments in and that the projection throws nothing.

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
