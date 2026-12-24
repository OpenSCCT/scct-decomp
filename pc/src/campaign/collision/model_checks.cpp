// model_checks.cpp -- how points, lines and upright cylinders are tested against the solid of a UModel
#include "../actor/actor.h"
#include "../level/check_result.h"
#include "../level/model.h"
#include "collision_math.h"

#define INDEX_NONE (-1)

// The bits of a hull item and of the sides a hull plane faces. The names are invented.
enum {
    MAX_HULL_PLANES = 64,
    HULL_FLIPPED    = 0x40000000,
    HULLSIDE_X      = 0x03,
    HULLSIDE_Y      = 0x0c,
    HULLSIDE_Z      = 0x30
};

// Bits of the flags of a line check. The names are invented.
enum {
    TRACEFLAG_IgnoreStart = 0x10,
    TRACEFLAG_Material    = 0x80
};

extern UBOOL GModelLineCheckHit;        // 0x111fa6c0: whether the line has been in open space; the name is invented
extern FBspNode *GFastLineCheckNodes;   // 0x111fa6c4: the name is invented

// UModel::GetRenderBoundingBox: the box of the model, whoever owns it. Slot 24 of the class.
FBox UModel::GetRenderBoundingBox(const AActor *Owner)
{
    return BoundingBox;
}

// FPlane::TransformScaledPlaneBy: the plane seen from a coordinate system. The name is invented.
FPlane FPlane::TransformScaledPlaneBy(const FCoords &Coords) const
{
    return FPlane((*this * W).TransformPointBy(Coords), TransformVectorBy(Coords).SafeNormal());
}

// UModel::GetEncroachExtent: half the size of the box the model takes up. Slot 30 of the class.
FVector UModel::GetEncroachExtent(AActor *Owner)
{
    return GetCollisionBoundingBox(Owner).GetExtent();
}

// UModel::GetEncroachCenter: the middle of the box the model takes up. Slot 31 of the class.
FVector UModel::GetEncroachCenter(AActor *Owner)
{
    return GetCollisionBoundingBox(Owner).GetCenter();
}

// FastLineCheckNode: whether a line stays in open space below a node. The name is that of Versus and invented.
BYTE FastLineCheckNode(INT iNode, FVector End, FVector Start, BYTE Outside)
{
    while (iNode != INDEX_NONE) {
        const FBspNode &Node = GFastLineCheckNodes[iNode];
        BYTE NotDividing = Node.NodeFlags & NODEFLAG_Unk01;
        FLOAT Dist1 = Node.Plane.PlaneDot(Start);
        INT Front1 = *(INT *)&Dist1 >= 0;
        FLOAT Dist2 = Node.Plane.PlaneDot(End);
        INT Front2 = *(INT *)&Dist2 >= 0;

        if (Front1 != Front2) {
            FLOAT Alpha = Dist1 / (Dist1 - Dist2);
            FVector Middle;
            Middle.X = Start.X + (End.X - Start.X) * Alpha;
            Middle.Y = Start.Y + (End.Y - Start.Y) * Alpha;
            Middle.Z = Start.Z + (End.Z - Start.Z) * Alpha;
            if (!FastLineCheckNode(Node.iChild[Front2], Middle, End, ((Outside ^ Front2) & NotDividing) ^ Front2))
                return 0;
            End = Middle;
        }
        iNode = Node.iChild[Front1];
        Outside = ((Outside ^ Front1) & NotDividing) ^ Front1;
    }
    return Outside;
}

// UModel::FastLineCheck: whether nothing of the tree of planes lies between two places
BYTE UModel::FastLineCheck(FVector End, FVector Start)
{
    GFastLineCheckNodes = &Nodes(0);
    return Nodes.Num() ? FastLineCheckNode(0, End, Start, RootOutside) : RootOutside;
}

// LineCheckNode: whether a line stays in open space below a node; Hit takes the place where it does not. The name
// is invented.
UBOOL LineCheckNode(FCheckResult &Hit, UModel *Model, const FCoords *Coords, INT iParent, INT iNode, FVector End,
                    FVector Start, UBOOL Outside, DWORD ExtraNodeFlags)
{
    while (iNode != INDEX_NONE) {
        const FBspNode &Node = Model->Nodes(iNode);
        FLOAT Dist1 = Coords ? Node.Plane.TransformPlaneBy(*Coords).PlaneDot(Start) : Node.Plane.PlaneDot(Start);
        FLOAT Dist2 = Coords ? Node.Plane.TransformPlaneBy(*Coords).PlaneDot(End) : Node.Plane.PlaneDot(End);

        if (Dist1 > -0.001f && Dist2 > -0.001f) {
            Outside |= Node.IsDividing(ExtraNodeFlags & ~TRACEFLAG_IgnoreStart);
            iNode = Node.iChild[1];
        } else if (Dist1 < 0.001f && Dist2 < 0.001f) {
            Outside &= !Node.IsDividing(ExtraNodeFlags & ~TRACEFLAG_IgnoreStart);
            iNode = Node.iChild[0];
        } else {
            FVector Middle = Start + (Start - End) * (Dist1 / (Dist2 - Dist1));
            INT Front = Dist1 > 0.0f;
            if (!LineCheckNode(Hit, Model, Coords, iParent, Node.iChild[Front], Middle, Start,
                               Node.ChildOutside(Front, Outside, ExtraNodeFlags), ExtraNodeFlags))
                return 0;
            Outside = Node.ChildOutside(1 - Front, Outside, ExtraNodeFlags);
            iParent = iNode;
            iNode = Node.iChild[1 - Front];
            Start = Middle;
        }
    }

    if (!Outside) {
        if (!GModelLineCheckHit && (ExtraNodeFlags & TRACEFLAG_IgnoreStart)) {
            Outside = 1;
        } else {
            Hit.Location = Start;
            Hit.Normal = Model->Nodes(iParent).Plane;
            Hit.Primitive = Model;
            Hit.Item = iParent;
        }
    } else {
        GModelLineCheckHit = 1;
    }
    return Outside;
}

INT FindHitNode(UModel *Model, INT iNode, FVector Point);    // 0x1998c0, the node whose polygon holds the point

// UModel::PointRegion: the zone and the leaf a place lies in
FPointRegion UModel::PointRegion(AZoneInfo *Zone, FVector Location) const
{
    FPointRegion Result(Zone, INDEX_NONE, 0);
    if (Nodes.Num()) {
        INT iNode = 0;
        INT iParent = 0;
        INT Front = 0;
        UBOOL Outside = RootOutside;
        while (iNode != INDEX_NONE) {
            const FBspNode &Node = Nodes(iNode);
            Front = Node.Plane.PlaneDot(Location) >= 0.0f;
            Outside = Node.ChildOutside(Front, Outside);
            iParent = iNode;
            iNode = Node.iChild[Front];
        }
        Result.iLeaf = Nodes(iParent).iLeaf[Front];
        Result.ZoneNumber = NumZones ? Nodes(iParent).iZone[Front] : 0;
        Result.Zone = Zones && Zones[Result.ZoneNumber].ZoneActor ? (AZoneInfo *)Zones[Result.ZoneNumber].ZoneActor
                                                                  : Zone;
    }
    return Result;
}

// MarkSphereSidesNode: marks the nodes below one whose plane has the whole sphere on one side. The name is invented.
void MarkSphereSidesNode(UModel *Model, INT iNode, const FSphere &Sphere)
{
    do {
        FBspNode &Node = Model->Nodes(iNode);
        Node.NodeFlags &= ~(NODEFLAG_SphereFront | NODEFLAG_SphereBack);
        FLOAT Dist = Node.Plane.PlaneDot(Sphere);
        if (Dist < -Sphere.W) {
            Node.NodeFlags |= NODEFLAG_SphereBack;
            iNode = Node.iChild[0];
        } else {
            if (Dist > Sphere.W)
                Node.NodeFlags |= NODEFLAG_SphereFront;
            else if (Node.iChild[0] != INDEX_NONE)
                MarkSphereSidesNode(Model, Node.iChild[0], Sphere);
            iNode = Node.iChild[1];
        }
    } while (iNode != INDEX_NONE);
}

// UModel::MarkSphereSides: marks the nodes whose plane has the whole sphere on one side. The name is invented.
void UModel::MarkSphereSides(const FSphere &Sphere)
{
    if (Nodes.Num())
        MarkSphereSidesNode(this, 0, Sphere);
}

// IntersectPlanes: the line in which two planes meet, by a point and a direction. The name is invented.
UBOOL IntersectPlanes(FVector &Point, FVector &Direction, const FPlane &P1, const FPlane &P2)
{
    Direction = P1 ^ P2;
    FLOAT Size = Direction.SizeSquared();
    if (Size < 0.001f * 0.001f) {
        Direction = Point = GDefaultVector;
        return 0;
    }
    Point = (P1.W * (P2 ^ Direction) + P2.W * (Direction ^ P1)) / Size;
    Direction.Normalize();
    return 1;
}

// UModel::GetCollisionBoundingBox: the box of the model, turned the way its owner is. Slot 28 of the class.
FBox UModel::GetCollisionBoundingBox(const AActor *Owner)
{
    return Owner ? BoundingBox.TransformBy(Owner->ToLocal()) : BoundingBox;
}

// FModelHullCheck: what the cylinder checks share: the convex hull of a leaf, seen from the world. The names here
// are those of Versus and invented.
class FModelHullCheck {
public:
    FCheckResult *Hit;                      // 0x000
    UModel       *Model;                    // 0x004
    AActor       *Owner;                    // 0x008
    FCoords       Coords;                   // 0x00c
    FVector       Extent;                   // 0x03c
    DWORD         ExtraNodeFlags;           // 0x048
    INT           NumHullPlanes;            // 0x04c
    FVector       HitNormal;                // 0x050
    INT           iHitNode;                 // 0x05c
    FBox          HullBox;                  // 0x060
    FLOAT         T0;                       // 0x07c
    FLOAT         T1;                       // 0x080
    FPlane        HullPlanes[MAX_HULL_PLANES];      // 0x084
    DWORD         HullPlaneSides[MAX_HULL_PLANES];  // 0x484
    INT          *HullItems;                // 0x584

    FModelHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner, FVector InExtent,
                    DWORD InExtraNodeFlags);        // 0x185d50
    void SetupHull(const FBspNode &Node);           // 0x185e00
};

// FModelPointHullCheck: an upright cylinder at one place
class FModelPointHullCheck : public FModelHullCheck {
public:
    FVector Location;                       // 0x588
    FLOAT   BestDist;                       // 0x594

    FModelPointHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner, FVector InLocation,
                         FVector InExtent, FLOAT InExtraNodeFlags);
    UBOOL ClipPlane(const FPlane &Plane, INT Item);
    UBOOL Filter(INT iParent, INT iNode, UBOOL Outside);
};

// FModelPointHullCheck::FModelPointHullCheck: remembers the question
FModelPointHullCheck::FModelPointHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner, FVector InLocation,
                                           FVector InExtent, FLOAT InExtraNodeFlags)
    : FModelHullCheck(InHit, InModel, InOwner, InExtent, (INT)InExtraNodeFlags), Location(InLocation),
      BestDist(100000.0f)
{
}

// FModelPointHullCheck::ClipPlane: tests the cylinder against one plane of the hull; the nearest plane gives the hit
UBOOL FModelPointHullCheck::ClipPlane(const FPlane &Plane, INT Item)
{
    FLOAT PushOut = CylinderPushOut(Plane, Extent.X, Extent.Z);
    FLOAT Dist = Plane.PlaneDot(Location);

    if (Dist > 0.0f && Dist < BestDist) {
        if (Dist < PushOut) {
            BestDist = Dist;
            Hit->Location = Location + (PushOut - Dist) * (1.02f * Plane);
            Hit->Normal = Plane;
            Hit->Actor = Owner;
            Hit->Primitive = Model;
            Hit->Item = Item;
            Hit->Time = 0.0f;
        } else {
            return 0;
        }
    }
    return Dist < PushOut;
}

// FModelLineHullCheck: an upright cylinder that moves along a line
class FModelLineHullCheck : public FModelHullCheck {
public:
    FVector End;                            // 0x588
    FVector Start;                          // 0x594
    FVector Delta;                          // 0x5a0
    FLOAT   Dist;                           // 0x5ac
    UBOOL   bHit;                           // 0x5b0

    FModelLineHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner, FVector InEnd, FVector InStart,
                        FVector InExtent, DWORD InExtraNodeFlags);
    UBOOL ClipPlane(const FPlane &Plane, INT Item);
    void  Filter(INT iParent, INT iNode, INT Front, UBOOL Outside);
};

// FModelLineHullCheck::FModelLineHullCheck: remembers the question
FModelLineHullCheck::FModelLineHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner, FVector InEnd,
                                         FVector InStart, FVector InExtent, DWORD InExtraNodeFlags)
    : FModelHullCheck(InHit, InModel, InOwner, InExtent, InExtraNodeFlags), End(InEnd), Start(InStart),
      Delta(InEnd - InStart), Dist(Delta.Size()), bHit(0)
{
}

// FModelLineHullCheck::ClipPlane: cuts the part of the line inside the hull by one of its planes; 0 when none is left
UBOOL FModelLineHullCheck::ClipPlane(const FPlane &Plane, INT Item)
{
    FLOAT PushOut = CylinderPushOut(Plane, Extent.X, Extent.Z);
    FLOAT StartDist = Plane.PlaneDot(Start);
    FLOAT EndDist = (End | Plane) - Plane.W;
    FLOAT Num = StartDist - PushOut;
    if (StartDist > EndDist && Num >= -PushOut && Num < 0.0f)
        Num = 0.0f;
    FLOAT Diff = StartDist - EndDist;
    FLOAT Time = Num / Diff;

    if (Diff < -0.00001f) {
        if (Time < T1)
            T1 = Time;
    } else if (Diff > 0.00001f) {
        if (Time > T0) {
            T0 = Time;
            HitNormal = Plane;
            iHitNode = Item;
        }
    } else if (StartDist > PushOut && EndDist > PushOut) {
        return 0;
    }
    return T0 < T1;
}

// UModel::LineCheck: whether an upright cylinder moves along a line without touching anything solid. Slot 25 of the
// class.
UBOOL UModel::LineCheck(FCheckResult &Hit, AActor *Owner, FVector End, FVector Start, FVector Extent,
                        DWORD TraceFlags)
{
    if (Nodes.Num()) {
        if (Extent == GDefaultVector) {
            UBOOL Result;
            GModelLineCheckHit = 0;
            if (Owner) {
                FCoords Coords = Owner->ToLocal();
                Result = LineCheckNode(Hit, this, &Coords, 0, 0, End, Start, RootOutside, TraceFlags);
            } else {
                Result = LineCheckNode(Hit, this, 0, 0, 0, End, Start, RootOutside, TraceFlags);
            }
            if (!Result) {
                FVector Delta = End - Start;
                Hit.Time = ((Hit.Location - Start) | Delta) / Delta.SizeSquared();
                Hit.Actor = Owner;
                if (TraceFlags & TRACEFLAG_Material) {
                    Hit.Item = FindHitNode(this, Hit.Item, Hit.Location);
                    if (Hit.Item == INDEX_NONE)
                        Hit.Material = 0;
                    else
                        Hit.Material = Surfs(Nodes(Hit.Item).iSurf).Material;
                }
                if (Owner)
                    Hit.Normal = Hit.Normal.TransformVectorBy(Owner->ToLocal());
                if ((-Delta | Hit.Normal) < 0.0f)
                    Hit.Normal = -Hit.Normal;
            }
            return Result;
        }

        Hit.Time = 2.0f;
        FModelLineHullCheck Check(Hit, this, Owner, End, Start, Extent, TraceFlags);
        Check.Filter(0, 0, 0, RootOutside);
        if (Check.bHit) {
            Hit.Location = Start + (End - Start) * Hit.Time;
            return 0;
        }
        return 1;
    }
    return RootOutside;
}
