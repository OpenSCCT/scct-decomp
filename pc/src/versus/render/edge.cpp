// edge.cpp -- cuts one edge of a static mesh at a side of a projector's frustum

#include "../static_mesh/edge_types.h"
#include "../math/core_math.h"

// FStaticMeshProjectorClipper::ClipEdge: adds the vertex where the edge crosses the side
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

// The link reads the functions below as context. Other sources record them.

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// FVector::SafeNormal
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FStaticMeshProjectorClipper::CalcOutcode
__declspec(noinline) void FStaticMeshProjectorClipper::CalcOutcode(FClipVertex &Vertex)
{
    Vertex.Outcode = 0;
    if (Vertex.Screen.X < -0.001f)
        Vertex.Outcode = 1;
    FLOAT Limit = Vertex.Screen.Z + 0.001f;
    if (Limit < Vertex.Screen.X)
        Vertex.Outcode |= 2;
    if (Vertex.Screen.Y < -0.001f)
        Vertex.Outcode |= 4;
    if (Limit < Vertex.Screen.Y)
        Vertex.Outcode |= 8;
    if (Vertex.Screen.Z < NearZ - 0.001f)
        Vertex.Outcode |= 0x10;
    if (FarZ + 0.001f < Vertex.Screen.Z)
        Vertex.Outcode |= 0x20;
}

// FAKEMATCH: the original is ClipTriangle (0xc82f0), matched in
// render/static_mesh_projector_clipper_clip_triangle.cpp. These are its statements, but FArray::Add
// stays outside this link, so the code built here differs from it.
void FStaticMeshProjectorClipper::ClipTriangle(
    TArray<_WORD> &OutIndices,
    INT IndexA,
    INT IndexB,
    INT IndexC)
{
    INT Current = 0;
    FClipVertex &VertexA = GetVertex(IndexA);
    FClipVertex &VertexB = GetVertex(IndexB);
    FClipVertex &VertexC = GetVertex(IndexC);
    if (VertexA.Outcode & VertexB.Outcode & VertexC.Outcode)
        return;

    INT Num[2];
    DWORD Planes[6];
    INT Polygon[2][16];
    Polygon[0][0] = IndexA;
    Polygon[0][1] = IndexB;
    Polygon[0][2] = IndexC;
    Num[0] = 3;
    Planes[0] = 1;
    Planes[1] = 2;
    Planes[2] = 4;
    Planes[3] = 8;
    Planes[4] = 16;
    Planes[5] = 32;

    for (INT P = 0; P < 6; P++) {
        INT Previous = Polygon[Current][Num[Current] - 1];
        Current = 1 - Current;
        Num[Current] = 0;
        for (INT i = 0; i < Num[1 - Current]; i++) {
            INT Index = Polygon[1 - Current][i];
            FClipVertex &Vertex = GetVertex(Index);
            FClipVertex &PreviousVertex = GetVertex(Previous);
            if (Vertex.Outcode & Planes[P]) {
                if (!(PreviousVertex.Outcode & Planes[P]))
                    Polygon[Current][Num[Current]++] =
                        ClipEdge(Previous, Index, (BYTE)Planes[P]);
            } else if (PreviousVertex.Outcode & Planes[P]) {
                Polygon[Current][Num[Current]++] = ClipEdge(Previous, Index, (BYTE)Planes[P]);
                Polygon[Current][Num[Current]++] = Polygon[1 - Current][i];
            } else
                Polygon[Current][Num[Current]++] = Index;
            Previous = Polygon[1 - Current][i];
        }
        if (Num[Current] == 0)
            break;
    }

    if (Num[Current]) {
        _WORD First = Indices.AddUniqueItem(Polygon[Current][0]);
        _WORD Last = Indices.AddUniqueItem(Polygon[Current][1]);
        for (INT i = 2; i < Num[Current]; i++) {
            OutIndices.AddItem(First);
            OutIndices.AddItem(Last);
            Last = Indices.AddUniqueItem(Polygon[Current][i]);
            OutIndices.AddItem(Last);
        }
    }
}
