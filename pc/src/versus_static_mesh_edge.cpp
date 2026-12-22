// versus_static_mesh_edge.cpp -- cuts one edge of a static mesh at a side of a projector's frustum

#include "versus_static_mesh_edge_types.h"

// FStaticMeshProjectorClipper::ClipEdge (0xc7e80): adds the vertex where the edge crosses the side
// of the frustum that Plane names, and returns its index.
INT FStaticMeshProjectorClipper::ClipEdge(INT IndexA, INT IndexB, BYTE Plane)
{
    INT Result = ClippedVertices.Num();
    FClippedVertex *Vertex = new(ClippedVertices) FClippedVertex;
    if (!Vertex)
        return Result;
    Vertex->VertexA = IndexA;
    Vertex->VertexB = IndexB;
    Vertex->Plane = Plane;

    FClipVertex &VertexA = GetVertex(IndexA);
    FClipVertex &VertexB = GetVertex(IndexB);
    FVector PositionDelta = VertexB.Position - VertexA.Position;
    FVector ScreenDelta = VertexB.Screen - VertexA.Screen;
    FLOAT AlphaDelta = VertexB.Alpha - VertexA.Alpha;

    FPlane Side;
    switch (Plane) {
    case 1:
        Side = FPlane(FVector(-1.f, 0.f, 0.f).SafeNormal(), 0.f);
        break;
    case 2:
        Side = FPlane(FVector(1.f, 0.f, -1.f).SafeNormal(), 0.f);
        break;
    case 4:
        Side = FPlane(FVector(0.f, -1.f, 0.f).SafeNormal(), 0.f);
        break;
    case 8:
        Side = FPlane(FVector(0.f, 1.f, -1.f).SafeNormal(), 0.f);
        break;
    case 16:
        Side = FPlane(GDownVector, -NearZ);
        break;
    case 32:
        Side = FPlane(GMath_UnitZ, FarZ);
        break;
    default:
        Side = FPlane(GMath_Zero, 0.f);
        break;
    }

    FLOAT DistanceA = Side.PlaneDot(VertexA.Screen);
    FLOAT DistanceB = Side.PlaneDot(VertexB.Screen);
    FLOAT Time = DistanceA * (-1.f / (DistanceB - DistanceA));

    Vertex->Position = VertexA.Position + PositionDelta * Time;
    Vertex->Screen = VertexA.Screen + ScreenDelta * Time;
    FLOAT Alpha = VertexA.Alpha + AlphaDelta * Time;
    Vertex->Alpha = Alpha;
    CalcOutcode(*Vertex);

    if (bHasUVs) {
        FLOAT UA, VA, UB, VB;
        if (IndexA < 0) {
            FProjectorUV &UV = Primitive->StaticMesh->UVStreams(0).UVs(-1 - IndexA);
            UA = UV.U;
            VA = UV.V;
        } else {
            FClippedVertex &Source = ClippedVertices(IndexA);
            UA = Source.UV.U;
            VA = Source.UV.V;
        }
        if (IndexB < 0) {
            FProjectorUV &UV = Primitive->StaticMesh->UVStreams(0).UVs(-1 - IndexB);
            UB = UV.U;
            VB = UV.V;
        } else {
            FClippedVertex &Source = ClippedVertices(IndexB);
            UB = Source.UV.U;
            VB = Source.UV.V;
        }
        Vertex->UV.U = UA + (UB - UA) * Time;
        Vertex->UV.V = VA + (VB - VA) * Time;
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ClipEdge(
    FStaticMeshProjectorClipper *Clipper,
    TArray<_WORD> *Out,
    INT A,
    INT B,
    INT C)
{
    Clipper->ClipTriangle(*Out, A, B, C);
    Escape(Clipper);
    Clipper->ClipTriangle(*Out, C, B, A);
}
