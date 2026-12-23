// versus_splayercontroller_control_link.cpp -- link context for NativeComputeControlVariables
//
// Never a unit of its own. The bodies tell the link which registers these engine functions take
// their arguments in.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_ADD_TO_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_splayercontroller_control_layout.h"

class UModel : public UObject {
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
    if (!Model->NodeCount)
        Model->Rebuild();
    if (!((USceneLevel *)Level)->Ready)
        PrepareLevel(Level);
}

// FActorSceneNode::FActorSceneNode (retail 0x1165a0)
FActorSceneNode::FActorSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget,
                                 AActor *InViewActor, AActor *InCameraActor, FLOAT InFovAngle)
    : FSceneNode(InViewport, InRenderTarget)
{
    ((AViewpointActor *)InViewActor)->GetViewpoint(&ViewOrigin, &ViewRotation);
    Model->PointRegion((AZoneInfo *)InCameraActor->Level, ViewOrigin);
    ViewActor = InCameraActor;
    ViewZone = Viewport->Precaching
        ? 0 : Model->PointRegion((AZoneInfo *)InCameraActor->Level, ViewOrigin).ZoneNumber;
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

// FVector::operator+= (retail 0x40680)
FVector FVector::operator+=(const FVector &V)
{
    X += V.X;
    Y += V.Y;
    Z += V.Z;
    return *this;
}

// FMatrix::TransformFPlane (retail 0x4fe60), inline assembly in the original too
FPlane FMatrix::TransformFPlane(const FPlane &P) const
{
    FPlane Result;
    __asm {
        mov esi, P
        mov edx, this
        lea edi, Result
        fld dword ptr [esi]
        fmul dword ptr [edx]
        fld dword ptr [esi]
        fmul dword ptr [edx + 4]
        fld dword ptr [esi]
        fmul dword ptr [edx + 8]
        fld dword ptr [esi]
        fmul dword ptr [edx + 12]
        fld dword ptr [esi + 4]
        fmul dword ptr [edx + 16]
        fld dword ptr [esi + 4]
        fmul dword ptr [edx + 20]
        fld dword ptr [esi + 4]
        fmul dword ptr [edx + 24]
        fld dword ptr [esi + 4]
        fmul dword ptr [edx + 28]
        fxch st(3)
        faddp st(7), st(0)
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fld dword ptr [esi + 8]
        fmul dword ptr [edx + 32]
        fld dword ptr [esi + 8]
        fmul dword ptr [edx + 36]
        fld dword ptr [esi + 8]
        fmul dword ptr [edx + 40]
        fld dword ptr [esi + 8]
        fmul dword ptr [edx + 44]
        fxch st(3)
        faddp st(7), st(0)
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fld dword ptr [esi + 12]
        fmul dword ptr [edx + 48]
        fld dword ptr [esi + 12]
        fmul dword ptr [edx + 52]
        fld dword ptr [esi + 12]
        fmul dword ptr [edx + 56]
        fld dword ptr [esi + 12]
        fmul dword ptr [edx + 60]
        fxch st(3)
        faddp st(7), st(0)
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch st(3)
        fstp dword ptr [edi]
        fxch st(1)
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
        fstp dword ptr [edi + 12]
    }
    return Result;
}
