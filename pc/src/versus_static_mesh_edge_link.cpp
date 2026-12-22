// versus_static_mesh_edge_link.cpp -- the callees and the caller of ClipEdge (0xc7e80), for the link
// only. They give ClipEdge retail's calling convention.

#include "versus_static_mesh_edge_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

// FVector::SafeNormal (0x50d30)
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FStaticMeshProjectorClipper::CalcOutcode (0xc7e00)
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

// FAKEMATCH: the original is ClipTriangle (0xc82f0), matched in versus_vd5_item_0158.cpp. These are
// its statements, but FArray::Add stays outside this link, so the code built here differs from it.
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
