// versus_static_mesh_extent_check.cpp -- line check with an extent against a static mesh's collision
// tree (Versus 0x1494b0).

#include "versus_static_mesh_collision_checks.h"

// FPlane::FPlane(const FVector &, const FVector &) (0xc9d30).
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal), W(InBase | InNormal)
{
    PlaneCheck(1);
}

// FStaticMeshExtentLineCheck::CheckNode -- walks the tree from NodeIndex, near side first, sweeping
// the cylinder against every triangle whose node box it can reach. Returns whether anything was hit.
UBOOL FStaticMeshExtentLineCheck::CheckNode(INT NodeIndex, const FBox *Box)
{
    FBox NodeBox(0);
    UBOOL Hit = 0;

    while (NodeIndex != INDEX_NONE)
    {
        const FStaticMeshCollisionNode &Node = Nodes[NodeIndex];
        const FPlane &Plane = Planes[Node.TriangleIndex];

        DecompressBoundingBox(*Box, Node.PackedBox, NodeBox);
        if (!FLineBoxIntersection(FBox(NodeBox.Min - LocalExtent, NodeBox.Max + LocalExtent),
                LocalStart, LocalEnd, LocalDir, LocalOneOverDir))
            break;

        FLOAT StartDistance = Plane.PlaneDot(LocalStart);
        // FAKEMATCH: the original has no such references; two more declarations here give the second
        // PlaneDot retail's operand order.
        const FVector &TraceStart = LocalStart;
        const FVector &TraceEnd = LocalEnd;
        FLOAT EndDistance = Plane.PlaneDot(LocalEnd);
        FLOAT PushOut = BoxPushOut(Plane, LocalExtent);

        if (StartDistance <= -PushOut && EndDistance <= -PushOut)
        {
            NodeIndex = Node.Children[0];
        }
        else if (StartDistance >= PushOut && EndDistance >= PushOut)
        {
            NodeIndex = Node.Children[1];
        }
        else
        {
            INT Front = StartDistance >= EndDistance;

            if (CheckNode(Node.Children[Front], &NodeBox))
            {
                Hit = 1;
                FLOAT HitDistance = Plane.PlaneDot(LocalStart + LocalDir * Result->Time);
                if ((Front && HitDistance > PushOut) || (!Front && HitDistance < -PushOut))
                    break;
            }
            if (CheckNode(Node.CoplanarNode, &NodeBox))
                Hit = 1;

            const FStaticMeshCollisionTriangle &Triangle = Triangles[Node.TriangleIndex];
            FVector V0 = LocalToWorld.TransformFVector(Vertices[Triangle.VertexIndices[0]].Position);
            FVector V1 = LocalToWorld.TransformFVector(Vertices[Triangle.VertexIndices[1]].Position);
            FVector V2 = LocalToWorld.TransformFVector(Vertices[Triangle.VertexIndices[2]].Position);
            FVector HitNormal = ((V2 - V1) ^ (V0 - V1)).SafeNormal();
            FLOAT T0 = 0.f;
            FLOAT T1 = Result->Time;

            if (ExtentLineTriangleCheck(Start, Extent, Delta, T0, T1, HitNormal, V0, V1, V2))
            {
                Result->Time = T0;
                Result->Normal = HitNormal;
                Result->Normal.Normalize();
                Result->Item = Node.TriangleIndex;
                if (Triangle.MaterialIndex == INDEX_NONE)
                    Result->Material = NULL;
                else
                    Result->Material = StaticMesh->GetSkin(Owner, Triangle.MaterialIndex);
                Result->Actor = Owner;
                Result->Primitive = StaticMesh;
                Hit = 1;
            }
            NodeIndex = Node.Children[1 - Front];
        }
        Box = &NodeBox;
    }
    return Hit;
}

// Scaffolding for the link, not part of the units.
void Escape(const void *);

UBOOL Driver_1494b0(FStaticMeshExtentLineCheck *Check, const FBox *Box)
{
    Escape(&GEngine);
    return Check->CheckNode(0, Box);
}
