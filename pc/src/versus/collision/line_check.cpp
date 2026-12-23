// line_check.cpp -- zero-extent line check against a static mesh's collision tree
// (Versus 0x148090).

#define VERSUS_MATRIX_TRANSFORM_NORMAL_CALLED   // retail calls the copy out of line
#define VERSUS_PLANE_POINT_NORMAL_CALLED   // defined below, with PlaneCheck
#include "../math/core_math.h"

#include "../static_mesh/collision_checks.h"

// FAKEMATCH: something the original FPlane(Base, Normal) constructor expands inline reaches a function
// this link cannot see, in a call that folds away. Callers therefore assume that the constructor may
// write any memory. Which expression it was is not known.
void FailCheck();
inline void PlaneCheck(UBOOL bValid)
{
    if (!bValid)
        FailCheck();
}

// FPlane::FPlane(const FVector &, const FVector &) (0xc9d30).
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal), W((InBase | InNormal))
{
    PlaneCheck(1);
}

// FStaticMeshLineCheck::CheckNode -- walks the tree from NodeIndex, front side first, and stores the
// first triangle the line crosses.
UBOOL FStaticMeshLineCheck::CheckNode(INT NodeIndex, const FBox *Box)
{
    FBox NodeBox;
    MakeEmpty(NodeBox);

    while (NodeIndex != INDEX_NONE)
    {
        const FStaticMeshCollisionNode &Node = Nodes[NodeIndex];
        const FPlane &Plane = Planes[Node.TriangleIndex];

        DecompressBoundingBox(*Box, Node.PackedBox, NodeBox);
        if (!FLineBoxIntersection(NodeBox, LocalStart, LocalEnd, LocalDir, LocalOneOverDir))
            return 0;

        FLOAT StartDistance = Plane.PlaneDot(LocalStart);
        FLOAT EndDistance = Plane.PlaneDot(LocalEnd);

        if (StartDistance > -0.001f && EndDistance > -0.001f)
        {
            NodeIndex = Node.Children[1];
        }
        else if (StartDistance < 0.001f && EndDistance < 0.001f)
        {
            NodeIndex = Node.Children[0];
        }
        else
        {
            INT Front = StartDistance > -0.001f;

            if (CheckNode(Node.Children[Front], &NodeBox))
                return 1;
            if (CheckNode(Node.CoplanarNode, &NodeBox))
                return 1;

            if (GTriangleCheckTags[Node.TriangleIndex] != GCollisionCheckTag)
            {
                const FStaticMeshCollisionTriangle &Triangle = Triangles[Node.TriangleIndex];
                const FVector &V0 = Vertices[Triangle.VertexIndices[0]].Position;
                const FVector &V1 = Vertices[Triangle.VertexIndices[1]].Position;
                const FVector &V2 = Vertices[Triangle.VertexIndices[2]].Position;
                FBox TriangleBox;

                FindMinMax(V0.X, V1.X, V2.X, TriangleBox.Min.X, TriangleBox.Max.X);
                FindMinMax(V0.Y, V1.Y, V2.Y, TriangleBox.Min.Y, TriangleBox.Max.Y);
                FindMinMax(V0.Z, V1.Z, V2.Z, TriangleBox.Min.Z, TriangleBox.Max.Z);

                if (FLineBoxIntersection(TriangleBox, LocalStart, LocalEnd, LocalDir, LocalOneOverDir))
                {
                    FPlane TrianglePlane(V0, (V2 - V0) ^ (V1 - V0).SafeNormal());
                    FVector Hit = FLinePlaneIntersection(LocalStart, LocalEnd, TrianglePlane);
                    FVector HitDelta = Hit - LocalStart;
                    FLOAT Time = (HitDelta | LocalDir) / (LocalDir | LocalDir);

                    if (Time >= 0.f && Time <= 1.f && Time < Result->Time
                        && FPlane(V0, (TrianglePlane ^ (V1 - V0)).SafeNormal()).PlaneDot(Hit) < 0.f
                        && FPlane(V1, (TrianglePlane ^ (V2 - V1)).SafeNormal()).PlaneDot(Hit) < 0.f
                        && FPlane(V2, (TrianglePlane ^ (V0 - V2)).SafeNormal()).PlaneDot(Hit) < 0.f)
                    {
                        Result->Normal = LocalToWorld.TransformNormal(Plane);
                        Result->Normal.Normalize();
                        Result->Time = Time;
                        Result->Item = Node.TriangleIndex;
                        if (Triangle.MaterialIndex == INDEX_NONE)
                            Result->Material = NULL;
                        else
                            Result->Material = StaticMesh->GetSkin(Owner, Triangle.MaterialIndex);
                        Result->MaterialIndex = Triangle.MaterialIndex;
                        Result->Actor = Owner;
                        Result->Primitive = StaticMesh;
                        return 1;
                    }
                }
                GTriangleCheckTags[Node.TriangleIndex] = GCollisionCheckTag;
            }
            INT Back = 1 - Front;
            INT NextNode = Node.Children[Back];
            NodeIndex = NextNode;
        }
        Box = &NodeBox;
    }
    return 0;
}

// Scaffolding for the link, not part of the units.
void Escape(const void *);

UBOOL Driver_148090(FStaticMeshLineCheck *Check, const FBox *Box)
{
    Escape(&GCollisionCheckTag);
    Escape(&GEngine);
    return Check->CheckNode(0, Box);
}
