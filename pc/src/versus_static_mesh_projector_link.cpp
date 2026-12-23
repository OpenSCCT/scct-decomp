// versus_static_mesh_projector_link.cpp -- bodies that the static mesh clipper calls, for the link
// only. Each one is matched in its own unit; linking them gives the clipper retail's register use.

#include "versus_static_mesh_projector.h"

extern const FVector &GMath_Zero;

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

// FStaticMeshProjectorClipper::ClipTriangle (0xc82f0)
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
                        ClipEdge(this, Previous, Index, (BYTE)Planes[P]);
            } else if (PreviousVertex.Outcode & Planes[P]) {
                Polygon[Current][Num[Current]++] = ClipEdge(this, Previous, Index, (BYTE)Planes[P]);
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

// 0x114ad0 and 0x90e60: left out of this link, so the callers assume that they change any memory.
FDynamicActor *CreateDynamicActor(AActor *Actor);
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall RebuildDynamicActor(AActor *Actor);

// FAKEMATCH: the original is AActor::GetActorRenderData (0x90c90), which allocates the render data
// itself; this body has its test, its calls and its result.
__declspec(noinline) FDynamicActor *AActor::GetActorRenderData()
{
    if (!ActorRenderData)
        ActorRenderData = CreateDynamicActor(this);
    if (ActorRenderData->Revision != RenderRevision)
        RebuildDynamicActor(this);
    return ActorRenderData;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_StaticMeshProjector(AActor *Actor)
{
    Escape(Actor->GetActorRenderData());
}
