// model_hull_check.cpp -- FModelHullCheck: the convex hull of a leaf of a UModel, seen from the world
#include "model_hull_check.h"

// FModelHullCheck::FModelHullCheck: remembers the question
FModelHullCheck::FModelHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner, FVector InExtent,
                                 DWORD InExtraNodeFlags)
    : Hit(&InHit), Model(InModel), Owner(InOwner), Coords(InOwner ? InOwner->ToLocal() : GMath.UnitCoords),
      Extent(InExtent), ExtraNodeFlags(InExtraNodeFlags), HitNormal(0, 0, 0), HullBox(0)
{
}

// FModelHullCheck::SetupHull: collects the planes around a leaf, turned to face outward, and the box around it
void FModelHullCheck::SetupHull(const FBspNode &Node)
{
    HullItems = &Model->LeafHulls(Node.iCollisionBound);
    for (NumHullPlanes = 0; HullItems[NumHullPlanes] != INDEX_NONE && NumHullPlanes < sizeof(HullPlanes) / sizeof(HullPlanes[0]);
         NumHullPlanes++) {
        FPlane &Plane = HullPlanes[NumHullPlanes];
        Plane = Model->Nodes(HullItems[NumHullPlanes] & ~HULL_FLIPPED).Plane;
        if (Owner)
            Plane = Plane.TransformPlaneBy(Coords);
        if (HullItems[NumHullPlanes] & HULL_FLIPPED)
            Plane = Plane.Flip();
        HullPlaneSides[NumHullPlanes] = (Plane.X < 0.0f ? HULLSIDE_Left : Plane.X > 0.0f ? HULLSIDE_Right : 0)
            | (Plane.Y < 0.0f ? HULLSIDE_Back : Plane.Y > 0.0f ? HULLSIDE_Front : 0)
            | (Plane.Z < 0.0f ? HULLSIDE_Down : Plane.Z > 0.0f ? HULLSIDE_Up : 0);
    }
    const FLOAT *Box = (const FLOAT *)&Model->LeafHulls(Node.iCollisionBound + NumHullPlanes + 1);
    HullBox.Min.X = Box[0];
    HullBox.Min.Y = Box[1];
    HullBox.Min.Z = Box[2];
    HullBox.Max.X = Box[3];
    HullBox.Max.Y = Box[4];
    HullBox.Max.Z = Box[5];
}
