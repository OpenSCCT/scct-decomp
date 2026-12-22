// versus_level_scene_view.cpp -- the level scene node: a child view, its frustum and its filters
// (Versus)
#include "versus_level_scene_view.h"

// 0x115530: FLevelSceneNode constructor. A view seen through a mirror or a portal: the parent's
// view with the world moved by LocalToParent.
FLevelSceneNode::FLevelSceneNode(FLevelSceneNode *InParent, INT InViewZone, FMatrix LocalToParent)
    : FSceneNode(InParent)
{
    Level = InParent->Level;
    Model = InParent->Model;
    ViewZone = InViewZone;
    InvisibleZone = INDEX_NONE;
    ViewActor = 0;
    StencilRef = Viewport->NextStencilBit;
    Viewport->NextStencilBit <<= 1;

    FMatrix ParentToLocal = LocalToParent.Inverse();
    WorldToCamera = LocalToParent * Parent->WorldToCamera;
    CameraToWorld = Parent->CameraToWorld * ParentToLocal;
    WorldToScreen = WorldToCamera * CameraToScreen;
    ScreenToWorld = ScreenToCamera * CameraToWorld;
    Determinant = WorldToScreen.Determinant();

    ViewOrigin = ParentToLocal.TransformFVector(Parent->ViewOrigin);
    CameraX = ScreenToWorld.TransformNormal(FVector(2.f / Viewport->SizeX, 0.f, 0.f));
    CameraY = ScreenToWorld.TransformNormal(FVector(0.f, 2.f / Viewport->SizeY, 0.f));
}

// 0x115780: FLevelSceneNode::GetViewFrustum. Four side planes through the eye and the plane where
// the zone's fog ends the view.
FConvexVolume FLevelSceneNode::GetViewFrustum()
{
    FConvexVolume Result;
    FVector Points[2][2];
    FLOAT ScreenDeterminant = WorldToScreen.Determinant();
    FLOAT Signs[2] = { -1.f, 1.f };
    for (INT X = 0; X < 2; X++)
        for (INT Y = 0; Y < 2; Y++)
            Points[X][Y] = Deproject(FPlane(Signs[X], Signs[Y], 0.f, NEAR_CLIPPING_PLANE));

    if (ScreenDeterminant < 0.f) {
        Result.BoundingPlanes[0] = FPlane(ViewOrigin, Points[0][1], Points[0][0]);
        Result.BoundingPlanes[1] = FPlane(ViewOrigin, Points[0][0], Points[1][0]);
        Result.BoundingPlanes[2] = FPlane(ViewOrigin, Points[1][0], Points[1][1]);
        Result.BoundingPlanes[3] = FPlane(ViewOrigin, Points[1][1], Points[0][1]);
    } else {
        Result.BoundingPlanes[0] = FPlane(ViewOrigin, Points[0][0], Points[0][1]);
        Result.BoundingPlanes[1] = FPlane(ViewOrigin, Points[1][0], Points[0][0]);
        Result.BoundingPlanes[2] = FPlane(ViewOrigin, Points[1][1], Points[1][0]);
        Result.BoundingPlanes[3] = FPlane(ViewOrigin, Points[0][1], Points[1][1]);
    }

    AZoneInfo *Zone = Level->GetZoneActor(ViewZone);
    FLOAT FarDistance;
    if (Zone->bDistanceFog && Viewport->Actor->RendMap != 0x24 && Viewport->Actor->RendMap != 0x26)
        FarDistance = Max(Zone->DistanceFogEnd, Viewport->Actor->CurrentDistanceFogEnd);
    else
        FarDistance = WorldFogDistance;
    FVector Direction =
        (Deproject(FPlane(0.f, 0.f, 0.f, NEAR_CLIPPING_PLANE)) - ViewOrigin).SafeNormal();
    Result.BoundingPlanes[4] = FPlane(ViewOrigin + Direction * FarDistance, Direction);
    Result.NumPlanes = 5;
    return Result;
}

// 0x115be0: FLevelSceneNode::FilterActor. Whether this view draws the actor.
UBOOL FLevelSceneNode::FilterActor(AActor *Actor)
{
    if (Actor->MightBeA(&ABlockingVolume::PrivateStaticClass))
        return 0;
    if (Actor->bCorona) {
        Actor->DrawType = 0;
        return 1;
    }
    if (Actor->bHidden && !Actor->UsesLightBeam)
        return 0;
    if (Actor->bOnlyDrawIfAttached && !Actor->Base)
        return 0;
    if (Actor->IsOwnedBy(ViewActor) ? Actor->bOwnerNoSee && !Viewport->Actor->bBehindView
                                    : Actor->bOnlyOwnerSee)
        return 0;
    if (Actor->bHighDetail && Actor->Level->DetailMode == DM_Low)
        return 0;
    if (Actor->bSuperHighDetail && Actor->Level->DetailMode != DM_SuperHigh)
        return 0;
    if (Actor->Base && Actor->AttachmentBone && CastToSkeletalMesh(Actor->Base->Mesh))
        return 0;
    return 1;
}

// 0x115d00: FLevelSceneNode::FilterAttachment. The same owner and detail tests for an actor that
// another one brings into view.
UBOOL FLevelSceneNode::FilterAttachment(AActor *Actor)
{
    if (!Actor)
        return 1;
    if (Actor->IsOwnedBy(ViewActor) ? Actor->bOwnerNoSee && !Viewport->Actor->bBehindView
                                    : Actor->bOnlyOwnerSee)
        return 0;
    if (Actor->bHighDetail && Actor->Level->DetailMode == DM_Low)
        return 0;
    if (Actor->bSuperHighDetail && Actor->Level->DetailMode != DM_SuperHigh)
        return 0;
    return 1;
}

// Scaffolding for the link, not part of the unit.
class FMirrorSceneNode : public FLevelSceneNode {
public:
    FMirrorSceneNode(FLevelSceneNode *InParent, const FMatrix &Mirror, INT Zone, INT Invisible);
    INT unk_1d4;
    INT unk_1d8;
};
__declspec(noinline) FMirrorSceneNode::FMirrorSceneNode(FLevelSceneNode *InParent,
                                                        const FMatrix &Mirror, INT Zone,
                                                        INT Invisible)
    : FLevelSceneNode(InParent, Zone, Mirror)
{
    unk_1d8 = Invisible;
}
void *__cdecl operator new(unsigned int Size);
FSceneNode *Driver_level_scene_view(FLevelSceneNode *Parent, const FMatrix *Mirrors, INT Zone)
{
    return new FMirrorSceneNode(Parent, Mirrors[Zone], Zone, 1);
}
