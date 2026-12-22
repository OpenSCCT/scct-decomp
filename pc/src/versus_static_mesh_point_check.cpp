// versus_static_mesh_point_check.cpp -- point (cylinder) check against a static mesh's collision tree
// (Versus 0x147880).

#include "versus_static_mesh_collision_checks.h"

// FAKEMATCH: the original is FPlane::FPlane (0xc9d30), whose W is InBase | InNormal. Written out in
// this order the inlined sum comes out as in retail.
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal),
      W(InNormal.Y * InBase.Y + (InNormal.Z * InBase.Z + InNormal.X * InBase.X))
{
    PlaneCheck(1);
}

// FStaticMeshPointCheck::CheckNode -- walks the tree from NodeIndex, recursing into the near side.
UBOOL FStaticMeshPointCheck::CheckNode(INT NodeIndex, const FBox *Box)
{
    // FAKEMATCH: the original has no such reference; one more declaration here gives the first
    // PlaneDot retail's operand order.
    const FVector &Location = LocalLocation;
    UBOOL Hit = 0;
    FBox NodeBox(0);

    while (NodeIndex != INDEX_NONE)
    {
        const FStaticMeshCollisionNode &Node = Nodes[NodeIndex];
        const FPlane &Plane = Planes[Node.TriangleIndex];

        DecompressBoundingBox(*Box, Node.PackedBox, NodeBox);

        FBox Expanded(NodeBox.Min - LocalExtent, NodeBox.Max + LocalExtent);
        if (!Expanded.IsInside(LocalLocation))
            break;

        FLOAT Distance = Plane.PlaneDot(LocalLocation);
        FLOAT PushOut = BoxPushOut(Plane, LocalExtent);

        if (Distance <= -PushOut)
        {
            NodeIndex = Node.Children[0];
        }
        else if (Distance >= PushOut)
        {
            NodeIndex = Node.Children[1];
        }
        else
        {
            if (CheckNode(Node.Children[Distance > 0.f], &NodeBox)
                || CheckNode(Node.CoplanarNode, &NodeBox))
                Hit = 1;

            if (GTriangleCheckTags[Node.TriangleIndex] != GCollisionCheckTag)
            {
                const FStaticMeshCollisionTriangle &Triangle = Triangles[Node.TriangleIndex];
                const FVector &V0 = Vertices[Triangle.VertexIndices[0]].Position;
                const FVector &V1 = Vertices[Triangle.VertexIndices[1]].Position;
                const FVector &V2 = Vertices[Triangle.VertexIndices[2]].Position;
                FPlane TrianglePlane(V0, ((V2 - V1) ^ (V0 - V1)).SafeNormal());
                FLOAT TriangleDistance = TrianglePlane.PlaneDot(LocalLocation);
                FLOAT Depth = Abs(TriangleDistance);
                FLOAT Reach = FCylinderPushOut(TrianglePlane, LocalExtent.X, LocalExtent.Z);

                if (Depth < Reach && Reach < BestDepth
                    && PointTriangleCheck(V0, V1, V2, LocalLocation, LocalExtent))
                {
                    Result->Location = LocalToWorld.TransformFVector(
                        LocalLocation + Plane * (Reach - Plane.PlaneDot(LocalLocation)));
                    Result->Normal = LocalToWorld.TransformNormal(Plane);
                    Result->Normal.Normalize();
                    Result->Item = Node.TriangleIndex;
                    if (Triangle.MaterialIndex == INDEX_NONE)
                        Result->Material = NULL;
                    else
                        Result->Material = StaticMesh->GetSkin(Owner, Triangle.MaterialIndex);
                    Result->Actor = Owner;
                    Result->Primitive = StaticMesh;
                    Result->MaterialIndex = Triangle.MaterialIndex;
                    Hit = 1;
                    BestDepth = Reach;
                }
                GTriangleCheckTags[Node.TriangleIndex] = GCollisionCheckTag;
            }
            NodeIndex = Node.Children[1 - (Distance > 0.f)];
        }
        Box = &NodeBox;
    }
    return Hit;
}

// Scaffolding for the link, not part of the units.
void Escape(const void *);

UBOOL Driver_147880(FStaticMeshPointCheck *Check, const FBox *Box)
{
    Escape(&GMath_UnitX);
    Escape(&GMath_UnitY);
    Escape(&GMath_UnitZ);
    Escape(&GMath_Zero);
    Escape(&GCollisionCheckTag);
    Escape(&GEngine);
    return Check->CheckNode(0, Box);
}

FPlane Driver_146a50(const FPlane *Plane, const FVector *Extent)
{
    return ExpandPlaneByCylinder(*Plane, *Extent);
}
