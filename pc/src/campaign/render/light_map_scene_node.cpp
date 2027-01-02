// light_map_scene_node.cpp -- the view from a light to a surface of the level, which is drawn to find its shadows
#include "light_map_scene_node.h"
#include "../actor/actor.h"
#include "light_map_render_interface.h"

// VIEW: the plane through three points, to be joined with FPlane in math/core_math.h: takes the points by value.
struct FPlaneOfPoints : FPlane {
    FPlaneOfPoints(FVector A, FVector B, FVector C);                            // 0x43330
};

// VIEW: the second function of FSceneNode, to be joined with cubemap_scene_nodes.h
class FProjectingSceneNode {
public:
    virtual ~FProjectingSceneNode();
    virtual FPlane Project(FVector Point);                                      // 1: 0x1bd4d0
};

// The constructor and the destructor of the passing interface, written out where it is used.
inline FLightMapRenderInterface::FLightMapRenderInterface(FRenderInterface *InRI)
    : FDeviceRenderInterface(*(FDeviceRenderInterface *)InRI), RI(InRI)
{
    RI->PushState();
}
inline FLightMapRenderInterface::~FLightMapRenderInterface() { RI->PopState(); }

// FLightSceneNode::FilterActor: whether an actor throws a shadow
UBOOL FLightSceneNode::FilterActor(AActor *Actor) { return Actor->bShadowCaster; }

// FLightSceneNode::Render: draws everything that throws a shadow on a white ground
void FLightSceneNode::Render(FRenderInterface *RI, INT Option2, INT Option3)
{
    RI->Clear(1, FColor(255, 255, 255), 1, 65535.f / 65536.f, 1, 0);
    FLightMapRenderInterface LightRI(RI);
    RenderLevel(&LightRI, Option2, Option3);
}

// PressOntoPlane: moves the middle and the two sides of a light map along its normal until they lie on a plane. The name
// is invented.
void PressOntoPlane(FVector &Base, FVector &AxisX, FVector &AxisY, FPlane Plane)
{
    FVector Normal = (AxisX ^ AxisY).SafeNormal();
    FLOAT Scale = 1.f / (Normal | Plane);
    Base = Base - Normal * Plane.PlaneDot(Base) * Scale;
    AxisX = AxisX - Normal * (Plane | AxisX) * Scale;
    AxisY = AxisY - Normal * (Plane | AxisY) * Scale;
}

// InverseAxis: an axis for the way back, as long as its own length divides into one. The name is invented.
FVector InverseAxis(FVector Axis) { return Axis / Axis.SizeSquared(); }

// FLightMapSceneNode::GetViewFrustum: the space between the light and the light map
FConvexVolume FLightMapSceneNode::GetViewFrustum()
{
    FConvexVolume Result;
    FLOAT Sides[2] = { -1.f, 1.f };
    FPlane Screen = ((FProjectingSceneNode *)this)->Project(Base);
    FVector Corners[2][2];
    for (INT X = 0; X < 2; X++)
        for (INT Y = 0; Y < 2; Y++)
            Corners[X][Y] = Deproject(FPlane(Sides[X], Sides[Y], Screen.Z, Screen.W));
    if (WorldToScreen.Determinant() < 0.f) {
        Result.BoundingPlanes[0] = FPlaneOfPoints(ViewOrigin, Corners[0][1], Corners[0][0]);
        Result.BoundingPlanes[1] = FPlaneOfPoints(ViewOrigin, Corners[0][0], Corners[1][0]);
        Result.BoundingPlanes[2] = FPlaneOfPoints(ViewOrigin, Corners[1][0], Corners[1][1]);
        Result.BoundingPlanes[3] = FPlaneOfPoints(ViewOrigin, Corners[1][1], Corners[0][1]);
        Result.BoundingPlanes[4] = FPlaneOfPoints(Corners[0][0], Corners[0][1], Corners[1][0]);
    } else {
        Result.BoundingPlanes[0] = FPlaneOfPoints(ViewOrigin, Corners[0][0], Corners[0][1]);
        Result.BoundingPlanes[1] = FPlaneOfPoints(ViewOrigin, Corners[1][0], Corners[0][0]);
        Result.BoundingPlanes[2] = FPlaneOfPoints(ViewOrigin, Corners[1][1], Corners[1][0]);
        Result.BoundingPlanes[3] = FPlaneOfPoints(ViewOrigin, Corners[0][1], Corners[1][1]);
        Result.BoundingPlanes[4] = FPlaneOfPoints(Corners[0][0], Corners[1][0], Corners[0][1]);
    }
    Result.NumPlanes = 5;
    return Result;
}
