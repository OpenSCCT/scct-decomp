// model_line_check.cpp -- UModel::PointCheck: does a box around a point touch the level's solid

#include "model_hull_check.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

// State shared by the box checks: the hull of the leaf being tested, in world space.
class FModelHullCheck {
public:
    FCheckResult &Hit;                    // 0x00
    UModel *Model;                        // 0x04
    AActor *Owner;                        // 0x08
    FMatrix LocalToWorld;                 // 0x0c
    FVector Extent;                       // 0x4c
    DWORD ExtraNodeFlags;                 // 0x58
    INT NumHullPlanes;                    // 0x5c
    FVector HitNormal;                    // 0x60
    FBox HullBox;                         // 0x6c
    FLOAT T0;                             // 0x84
    FLOAT T1;                             // 0x88
    FMatrix LocalToWorldTA;               // 0x8c
    FPlane HullPlanes[MAX_HULL_PLANES];   // 0xcc
    DWORD HullPlaneSides[MAX_HULL_PLANES]; // 0x4cc
    INT *HullItems;                       // 0x5cc

    FModelHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner,
                    FVector InExtent, DWORD InExtraNodeFlags)
        : Hit(InHit), Model(InModel), Owner(InOwner), Extent(InExtent),
          ExtraNodeFlags(InExtraNodeFlags), HullBox(0)
    {
        if (InOwner) {
            InOwner->LocalToWorld(LocalToWorld);
            LocalToWorldTA = LocalToWorld.TransposeAdjoint();
        } else {
            LocalToWorld = LocalToWorldTA = GIdentityMatrix;
        }
    }

    // SetupHull: the planes and the box of the leaf hull that a node names
    void SetupHull(const FBspNode &Node)
    {
        HullItems = &Model->LeafHulls(Node.iCollisionBound);
        for (NumHullPlanes = 0; HullItems[NumHullPlanes] != INDEX_NONE &&
                                NumHullPlanes < ARRAY_COUNT(HullPlanes);
             NumHullPlanes++) {
            FPlane &Plane = HullPlanes[NumHullPlanes];
            Plane = Model->Nodes(HullItems[NumHullPlanes] & ~HULL_FLIPPED).Plane;
            if (Owner) {
                Plane = Plane.TransformByUsingAdjointT(LocalToWorld, LocalToWorldTA);
            }
            if (HullItems[NumHullPlanes] & HULL_FLIPPED) {
                Plane = Plane.Flip();
            }
            HullPlaneSides[NumHullPlanes] =
                (Plane.X < 0.f ? 0x01 : Plane.X > 0.f ? 0x02 : 0) |
                (Plane.Y < 0.f ? 0x04 : Plane.Y > 0.f ? 0x08 : 0) |
                (Plane.Z < 0.f ? 0x10 : Plane.Z > 0.f ? 0x20 : 0);
        }

        const FLOAT *Bounds =
            (const FLOAT *)&Model->LeafHulls(Node.iCollisionBound + NumHullPlanes + 1);
        HullBox = FBox(FVector(Bounds[0], Bounds[1], Bounds[2]),
                       FVector(Bounds[3], Bounds[4], Bounds[5]));
    }
};

class FModelPointHullCheck : public FModelHullCheck {
public:
    FVector Location;                     // 0x5d0
    FLOAT BestDist;                       // 0x5dc

    FModelPointHullCheck(FCheckResult &InHit, UModel *InModel, AActor *InOwner,
                         const FVector &InLocation, const FVector &InExtent,
                         FLOAT InExtraNodeFlags)
        : FModelHullCheck(InHit, InModel, InOwner, InExtent, (INT)InExtraNodeFlags),
          Location(InLocation), BestDist(100000.f)
    {
    }

    // ClipPlane: tests the box against one hull plane
    UBOOL ClipPlane(const FPlane &Plane, INT Item)
    {
        FLOAT PushOut = FBoxPushOut(Plane, Extent);
        FLOAT Distance = Plane.PlaneDot(Location);

        if (Distance > 0.f && Distance < BestDist) {
            if (Distance < PushOut) {
                BestDist = Distance;
                Hit.Location = Location + (PushOut - Distance) * (Plane * 1.02f);
                Hit.Normal = Plane;
                Hit.Actor = Owner;
                Hit.Primitive = Model;
                Hit.Item = Item;
                Hit.Time = 0.f;
            } else {
                return 0;
            }
        }
        return Distance < PushOut;
    }

    // Filter: walks the tree below iNode; false when the box touches a solid leaf
    UBOOL Filter(INT iParent, INT iNode, UBOOL Outside)
    {
        UBOOL Result = 1;
        while (iNode != INDEX_NONE) {
            const FBspNode &Node = Model->Nodes(iNode);
            FPlane Plane;
            if (Owner) {
                Plane = Node.Plane.TransformByUsingAdjointT(LocalToWorld, LocalToWorldTA);
            } else {
                Plane = Node.Plane;
            }
            FLOAT PushOut = FBoxPushOut(Plane, Extent * 1.1f);
            FLOAT Dist = Plane.PlaneDot(Location);
            if (Dist > -PushOut) {
                if (!Filter(iNode, Node.iChild[1], Node.ChildOutside(1, Outside, ExtraNodeFlags))) {
                    Result = 0;
                }
            }
            iParent = iNode;
            iNode = Node.iChild[0];
            Outside = Node.ChildOutside(0, Outside, ExtraNodeFlags);
            if (Dist > PushOut) {
                goto Done;
            }
        }
        if (!Outside && Model->Nodes(iParent).iCollisionBound != INDEX_NONE) {
            const FBspNode &HullNode = Model->Nodes(iParent);
            SetupHull(HullNode);
            for (INT i = 0; i < NumHullPlanes; i++) {
                const FPlane &HullPlane = HullPlanes[i];
                if (!ClipPlane(HullPlane, HullItems[i] & ~HULL_FLIPPED)) {
                    goto Done;
                }
            }
            if (!Owner) {
                if (!ClipPlane(FPlane(0.f, 0.f, -1.f, 0.1 - HullBox.Min.Z), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, 0.f, 1.f, HullBox.Max.Z + 0.1), INDEX_NONE) ||
                    !ClipPlane(FPlane(-1.f, 0.f, 0.f, 0.1 - HullBox.Min.X), INDEX_NONE) ||
                    !ClipPlane(FPlane(1.f, 0.f, 0.f, HullBox.Max.X - 0.1), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, -1.f, 0.f, 0.1 - HullBox.Min.Y), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, 1.f, 0.f, HullBox.Max.Y - 0.1), INDEX_NONE)) {
                    goto Done;
                }
            } else {
                FMatrix TA = LocalToWorld.TransposeAdjoint();
                if (!ClipPlane(FPlane(0.f, 0.f, -1.f, 0.1 - HullBox.Min.Z)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, 0.f, 1.f, HullBox.Max.Z + 0.1)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(-1.f, 0.f, 0.f, 0.1 - HullBox.Min.X)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(1.f, 0.f, 0.f, HullBox.Max.X - 0.1)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, -1.f, 0.f, 0.1 - HullBox.Min.Y)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, 1.f, 0.f, HullBox.Max.Y - 0.1)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE)) {
                    goto Done;
                }
            }
            Result = 0;
        }
    Done:
        return Result;
    }
};

class FModelLineHullCheck : public FModelHullCheck {
public:
    FVector End;                          // 0x5d0
    FVector Start;                        // 0x5dc
    FLOAT Dist;                           // 0x5e8
    UBOOL bHit;                           // 0x5ec
    INT iHitNode;                         // 0x5f0

    // ClipPlane: tests the box against one hull plane
    UBOOL ClipPlane(const FPlane &Plane, INT Item)
    {
        FLOAT PushOut = FBoxPushOut(Plane, Extent);
        FLOAT StartDist = Plane.PlaneDot(Start);
        FLOAT EndDist = Plane.PlaneDot(End);
        FLOAT Diff = StartDist - EndDist;

        INT Side = 0;
        if (Diff < -0.001f) {
            Side = -1;
        } else if (Diff > 0.001f) {
            Side = 1;
        } else {
            if (StartDist > PushOut && EndDist > PushOut) {
                return 0;
            }
        }
        if (Side != 0) {
            FLOAT Num = StartDist - PushOut;
            if (StartDist > EndDist && Num >= -PushOut && Num < 0.f) {
                Num = 0.f;
            }
            FLOAT Time = Num / Diff;
            if (Side == -1) {
                if (Time < T1) {
                    T1 = Time;
                }
            } else {
                if (Time > T0) {
                    T0 = Time;
                    HitNormal = Plane;
                    iHitNode = Item;
                }
            }
        }
        if (T0 < T1) {
            return 1;
        }
        return 0;
    }

    // Filter: walks the tree below iNode, nearest side first, and clips against solid leaves
    void Filter(INT iParent, INT iNode, INT IsFront, UBOOL Outside)
    {
        while (iNode != INDEX_NONE) {
            const FBspNode &Node = Model->Nodes(iNode);
            FPlane Plane;
            if (Owner) {
                Plane = Node.Plane.TransformByUsingAdjointT(LocalToWorld, LocalToWorldTA);
            } else {
                Plane = Node.Plane;
            }
            FLOAT PushOut = FBoxPushOut(Plane, Extent * 1.1f);
            FLOAT StartDist = Plane.PlaneDot(Start);
            FLOAT EndDist = Plane.PlaneDot(End);
            INT Use[2];
            Use[0] = StartDist <= PushOut || EndDist <= PushOut;
            Use[1] = StartDist >= -PushOut || EndDist >= -PushOut;
            INT First = StartDist >= EndDist;
            if (Use[First]) {
                Filter(iNode, Node.iChild[First], First, Node.ChildOutside(First, Outside));
            }
            if (!Use[1 - First]) {
                return;
            }
            iParent = iNode;
            iNode = Node.iChild[1 - First];
            Outside = Node.ChildOutside(1 - First, Outside);
        }
        const FBspNode &Node = Model->Nodes(iParent);
        if (!Outside && Node.iCollisionBound != INDEX_NONE) {
            SetupHull(Node);
            T0 = -1.f;
            T1 = Hit.Time;
            HitNormal = GMath_Zero;
            iHitNode = INDEX_NONE;
            for (INT i = 0; i < NumHullPlanes; i++) {
                if (!ClipPlane(HullPlanes[i], HullItems[i] & ~HULL_FLIPPED)) {
                    return;
                }
            }
            if (!Owner) {
                if (!ClipPlane(FPlane(0.f, 0.f, -1.f, 0.1 - HullBox.Min.Z), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, 0.f, 1.f, HullBox.Max.Z + 0.1), INDEX_NONE) ||
                    !ClipPlane(FPlane(-1.f, 0.f, 0.f, 0.1 - HullBox.Min.X), INDEX_NONE) ||
                    !ClipPlane(FPlane(1.f, 0.f, 0.f, HullBox.Max.X - 0.1), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, -1.f, 0.f, 0.1 - HullBox.Min.Y), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, 1.f, 0.f, HullBox.Max.Y - 0.1), INDEX_NONE)) {
                    return;
                }
            } else {
                FMatrix TA = LocalToWorld.TransposeAdjoint();
                if (!ClipPlane(FPlane(0.f, 0.f, -1.f, 0.1 - HullBox.Min.Z)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, 0.f, 1.f, HullBox.Max.Z + 0.1)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(-1.f, 0.f, 0.f, 0.1 - HullBox.Min.X)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(1.f, 0.f, 0.f, HullBox.Max.X - 0.1)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, -1.f, 0.f, 0.1 - HullBox.Min.Y)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE) ||
                    !ClipPlane(FPlane(0.f, 1.f, 0.f, HullBox.Max.Y - 0.1)
                                   .TransformByUsingAdjointT(LocalToWorld, TA), INDEX_NONE)) {
                    return;
                }
            }
            if (T0 > -1.f && T0 < T1 && T1 > 0.f) {
                Hit.Time = T0;
                Hit.Normal = HitNormal;
                Hit.Actor = Owner;
                Hit.Primitive = Model;
                if (iHitNode != INDEX_NONE && iHitNode != iParent) {
                    Hit.Item = iHitNode;
                    Hit.Material = Model->Surfs(Model->Nodes(Hit.Item).iSurf).Material;
                } else {
                    Hit.Item = iParent;
                    Hit.Material = Model->Surfs(Node.iSurf).Material;
                }
                bHit = 1;
            }
        }
    }
};

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Escape(void *);

// for the collision clip state (no symbol in the original).
// UModel::PointCheck
UBOOL UModel::PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                         const FVector &Extent, DWORD ExtraNodeFlags)
{
    Result.Normal = GMath_Zero;
    Result.Location = Location;
    Result.Primitive = this;
    Result.Actor = Owner;
    Result.Time = 0.f;
    UBOOL Outside = RootOutside;
    if (Nodes.Num()) {
        if (!(Extent == GMath_Zero)) {
            FModelPointHullCheck Check(Result, this, Owner, Location, Extent, ExtraNodeFlags);
            return Check.Filter(0, 0, Outside);
        }

        INT iNode = 0;
        INT iPrevNode;
        INT IsFront;
        FMatrix LocalToWorld;
        FMatrix TA;
        if (Owner) {
            Owner->LocalToWorld(LocalToWorld);
            TA = LocalToWorld.TransposeAdjoint();
        } else {
            TA = LocalToWorld = GIdentityMatrix;
        }
        do {
            iPrevNode = iNode;
            const FBspNode &Node = Nodes(iNode);
            IsFront = Node.Plane.TransformByUsingAdjointT(LocalToWorld, TA)
                          .PlaneDot(Location) > 0.f;
            Outside = Node.ChildOutside(IsFront, Outside);
            iNode = Node.iChild[IsFront];
        } while (iNode != INDEX_NONE);
        Result.Item = iPrevNode * 2 + IsFront;
    }
    return Outside;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_FModelLineHullCheck_ClipPlane(FModelLineHullCheck *Check, const FPlane *Planes, INT Count, INT Item)
{
    for (INT i = 0; i < Count; i++) {
        if (!Check->ClipPlane(Planes[i], Item))
            return 0;
    }
    if (!Check->ClipPlane(Planes[0], -1))
        return 0;
    return 1;
}

// FindHitNode: the coplanar node whose polygon holds the point, or INDEX_NONE.
INT FindHitNode(UModel *Model, const FVector &Point, INT iNode)
{
    while (iNode != INDEX_NONE) {
        const FBspNode &Node = Model->Nodes(iNode);
        const FVector *Prev = &Model->Points(Model->Verts(Node.iVertPool + Node.NumVertices - 1));
        const FBspSurf &Surf = Model->Surfs(Node.iSurf);
        FLOAT PrevDot = 0.f;
        for (INT i = 0; i < Node.NumVertices; i++) {
            const FVector *Vertex = &Model->Points(Model->Verts(Node.iVertPool + i));
            FLOAT Dot = FPlane(*Vertex, Surf.Plane ^ (*Vertex - *Prev)).PlaneDot(Point);
            if ((Dot < 0.f && PrevDot > 0.f) || (Dot > 0.f && PrevDot < 0.f)) {
                goto NextNode;
            }
            PrevDot = Dot;
            Prev = Vertex;
        }
        return iNode;
    NextNode:
        iNode = Node.iPlane;
    }
    return INDEX_NONE;
}

void Driver_HullCheck(FCheckResult &Hit, UModel *Model, AActor *Owner, const FVector &Location,
                      const FVector &Extent, DWORD Flags, FModelLineHullCheck *Check)
{
    Escape(&GIdentityMatrix);
    Escape(new (Check) UModel);
    if (Model->UModel::PointCheck(Hit, Owner, Location, Extent, Flags)) {
        Check->Filter(0, 0, 0, Model->RootOutside);
        Escape(Check);
        Hit.Item = FindHitNode(Model, Hit.Location, Hit.Item);
    }
}

// The link reads the functions below as context. Other sources record them.

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

#pragma auto_inline(off)
// carries a plane through a transform whose transposed adjoint is known. The normal is
// turned by the adjoint and made unit length. It changes side where the determinant is negative.
FPlane FPlane::TransformByUsingAdjointT(const FMatrix &Transform, const FMatrix &Adjoint) const
{
    FVector Normal = Adjoint.TransformNormal(*this).SafeNormal();
    if (Transform.Determinant() < 0.f)
        Normal *= -1.f;
    return FPlane(Transform.TransformFVector(*this * W), Normal);
}

// FVector::SafeNormal
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f) {
        return GMath_Zero;
    }
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// the determinant, expanded along the first two columns. The function computes the six
// two-by-two determinants of the last two columns once, in this order; each is named by its rows.
FLOAT FMatrix::Determinant() const
{
    FLOAT Rows23 = M[2][2] * M[3][3] - M[2][3] * M[3][2];
    FLOAT Rows13 = M[1][2] * M[3][3] - M[1][3] * M[3][2];
    FLOAT Rows12 = M[1][2] * M[2][3] - M[1][3] * M[2][2];
    FLOAT Rows03 = M[0][2] * M[3][3] - M[0][3] * M[3][2];
    FLOAT Rows02 = M[0][2] * M[2][3] - M[0][3] * M[2][2];
    FLOAT Rows01 = M[0][2] * M[1][3] - M[0][3] * M[1][2];

    return M[0][0] * (M[1][1] * Rows23 - M[2][1] * Rows13 + M[3][1] * Rows12)
         - M[1][0] * (M[0][1] * Rows23 - M[2][1] * Rows03 + M[3][1] * Rows02)
         + M[2][0] * (M[0][1] * Rows13 - M[1][1] * Rows03 + M[3][1] * Rows01)
         - M[3][0] * (M[0][1] * Rows12 - M[1][1] * Rows02 + M[2][1] * Rows01);
}

// the transposed adjoint of the rotation part, with the rest as in the identity
FMatrix FMatrix::TransposeAdjoint() const
{
    FMatrix Result;
    Result.M[0][0] = M[1][1] * M[2][2] - M[2][1] * M[1][2];
    Result.M[0][1] = M[2][0] * M[1][2] - M[1][0] * M[2][2];
    Result.M[0][2] = M[2][1] * M[1][0] - M[2][0] * M[1][1];
    Result.M[0][3] = 0.f;
    Result.M[1][0] = M[2][1] * M[0][2] - M[0][1] * M[2][2];
    Result.M[1][1] = M[0][0] * M[2][2] - M[2][0] * M[0][2];
    Result.M[1][2] = M[2][0] * M[0][1] - M[2][1] * M[0][0];
    Result.M[1][3] = 0.f;
    Result.M[2][0] = M[0][1] * M[1][2] - M[0][2] * M[1][1];
    Result.M[2][1] = M[1][0] * M[0][2] - M[0][0] * M[1][2];
    Result.M[2][2] = M[1][1] * M[0][0] - M[1][0] * M[0][1];
    Result.M[2][3] = 0.f;
    Result.M[3][0] = 0.f;
    Result.M[3][1] = 0.f;
    Result.M[3][2] = 0.f;
    Result.M[3][3] = 1.f;
    return Result;
}

// FBox::operator+=
FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f)
    {
        Min.X = ::Min(Min.X, Other.X); Min.Y = ::Min(Min.Y, Other.Y); Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X); Max.Y = ::Max(Max.Y, Other.Y); Max.Z = ::Max(Max.Z, Other.Z);
    }
    else
    {
        Max = Other;
        Min = Max;
    }
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Driver_BoxAdd(FBox *Box, const FVector *Point) { *Box += *Point; }
#pragma auto_inline(on)
