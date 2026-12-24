// canvas_batches.cpp -- FCanvasUtil and FLineBatcher, the batches of canvas tiles and of world lines
#include "../engine/viewport.h"
#include "../materials/material.h"
#include "canvas_batches.h"

// Constants that the canvas passes have in common. The type is not known.
extern BYTE GCanvasPassConstants[];

// FLineBatcher::GetRevision: the batch never changes under one identifier. Named after the base class.
INT FLineBatcher::GetRevision()
{
    return 1;
}

// FLineBatcher::GetStride: the size of a vertex. Named after the base class.
INT FLineBatcher::GetStride()
{
    return sizeof(FLineVertex);
}

// FLineBatcher::VirtualSlot7: does nothing. The name is invented.
void FLineBatcher::VirtualSlot7(INT, INT, INT)
{
}

// FCanvasUtil::GetRevision: the batch never changes under one identifier. Named after the base class.
INT FCanvasUtil::GetRevision()
{
    return 1;
}

// FCanvasUtil::GetStride: the size of a vertex. Named after the base class.
INT FCanvasUtil::GetStride()
{
    return sizeof(FCanvasVertex);
}

// FCanvasPass::Draw: draws the collected primitives. The name is invented.
void FCanvasPass::Draw(FRenderInterface *RI)
{
    RI->DrawPrimitive(PrimitiveType, FirstVertex, PrimitiveCount);
}

// FLineBatcher::GetSize: the size of all vertices. Named after the base class.
INT FLineBatcher::GetSize()
{
    return Vertices.Num() * sizeof(FLineVertex);
}

// FLineBatcher::GetStreamData: copies a range of vertices. Named after the base class.
void FLineBatcher::GetStreamData(void *Dest, INT First, INT Count)
{
    appMemcpy(Dest, &Vertices(First), Count * sizeof(FLineVertex));
}

// FLineBatcher::GetRawStreamData: returns a pointer to a vertex. Named after the base class.
void FLineBatcher::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// FCanvasUtil::GetSize: the size of all vertices. Named after the base class.
INT FCanvasUtil::GetSize()
{
    return Vertices.Num() * sizeof(FCanvasVertex);
}

// FCanvasUtil::GetStreamData: copies a range of vertices. Named after the base class.
void FCanvasUtil::GetStreamData(void *Dest, INT First, INT Count)
{
    appMemcpy(Dest, &Vertices(First), Count * sizeof(FCanvasVertex));
}

// FCanvasUtil::GetRawStreamData: returns a pointer to a vertex. Named after the base class.
void FCanvasUtil::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

inline FCanvasPass::FCanvasPass(INT InType, INT InFirst, INT InCount)
    : FMaterialPass(9, GCanvasPassConstants, 0, 0), PrimitiveType(InType), FirstVertex(InFirst),
      PrimitiveCount(InCount)
{
}

// FCanvasUtil::Flush: draws the collected primitives and starts a new batch. The name is from Versus.
void FCanvasUtil::Flush(UBOOL Option)
{
    if (PrimitiveCount > 0) {
        RI->PushState();
        RI->SetTransform(3, CanvasToClip, 1.f, 1.f);
        INT FirstVertex = RI->SetDynamicStream(this, 0, 0);
        FCanvasPass Pass(PrimitiveType, FirstVertex, PrimitiveCount);
        if (Material && Material->IsShaderMaterial())
            Material->SetupPass(RI, &Pass);
        RI->PopState();
        Vertices.ArrayNum = 0;
        PrimitiveCount = 0;
    }
}

// FCanvasUtil::SetPrimitive: starts a new batch when the kind or the material changes. The name is invented.
void FCanvasUtil::SetPrimitive(INT InType, UMaterial *InMaterial)
{
    if (PrimitiveType != InType || Material != InMaterial) {
        Flush(0);
        PrimitiveType = InType;
        Material = InMaterial;
    }
}

// FCanvasUtil::~FCanvasUtil: draws what is left. The name is from Versus.
FCanvasUtil::~FCanvasUtil()
{
    Flush(0);
}

// FLineBatcher::~FLineBatcher: frees the vertices. The name is from Versus.
FLineBatcher::~FLineBatcher()
{
}

// FLineBatcher::DrawLine: adds a line. The name is from Versus.
void FLineBatcher::DrawLine(const FVector &Start, const FVector &End, FColor Color)
{
    new (Vertices) FLineVertex(Start, Color);
    new (Vertices) FLineVertex(End, Color);
}

// FCanvasUtil::DrawTile: adds two triangles with texture coordinates in texels. The name is from Versus.
void FCanvasUtil::DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2, FLOAT Z,
                           UMaterial *InMaterial, FColor Color, UBOOL Option)
{
    SetPrimitive(PT_TriangleList, InMaterial);
    INT USize = InMaterial ? InMaterial->MaterialUSize() : 1;
    INT VSize = InMaterial ? InMaterial->MaterialVSize() : 1;
    FLOAT UScale = 1.f / USize, VScale = 1.f / VSize;
    new (Vertices) FCanvasVertex(FVector(X1, Y1, Z), Color, U1 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(FVector(X2, Y1, Z), Color, U2 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(FVector(X2, Y2, Z), Color, U2 * UScale, V2 * VScale);
    new (Vertices) FCanvasVertex(FVector(X1, Y1, Z), Color, U1 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(FVector(X2, Y2, Z), Color, U2 * UScale, V2 * VScale);
    new (Vertices) FCanvasVertex(FVector(X1, Y2, Z), Color, U1 * UScale, V2 * VScale);
    PrimitiveCount += 2;
}

// FLineBatcher::FLineBatcher: an empty batch. The name is from Versus.
FLineBatcher::FLineBatcher(FRenderInterface *InRI, UBOOL InZTest)
{
    RI = InRI;
    ZTest = InZTest;
    CacheId = MakeSharedCacheID(CID_BspVertexStream);
}

// FCanvasUtil::DrawQuad: adds the two triangles of four corners, turned around their centre when Angle is
// given. The name is from Versus.
void FCanvasUtil::DrawQuad(FLOAT X1, FLOAT Y1, FLOAT U1, FLOAT V1, FColor Color1,
                           FLOAT X2, FLOAT Y2, FLOAT U2, FLOAT V2, FColor Color2,
                           FLOAT X3, FLOAT Y3, FLOAT U3, FLOAT V3, FColor Color3,
                           FLOAT X4, FLOAT Y4, FLOAT U4, FLOAT V4, FColor Color4,
                           FLOAT Z, UMaterial *InMaterial, FLOAT Angle)
{
    SetPrimitive(PT_TriangleList, InMaterial);
    FVector P1, P2, P3, P4;
    if (Angle != 0.f) {
        FLOAT CenterX = (X1 + X2 + X3 + X4) * 0.25f;
        FLOAT CenterY = (Y1 + Y2 + Y3 + Y4) * 0.25f;
        FLOAT Cos = appCos(Angle);
        FLOAT Sin = appSin(Angle);
        P1.X = (X1 - CenterX) * Cos - (Y1 - CenterY) * Sin + CenterX;
        P1.Y = (X1 - CenterX) * Sin + (Y1 - CenterY) * Cos + CenterY;
        P1.Z = Z;
        P2.X = (X2 - CenterX) * Cos - (Y2 - CenterY) * Sin + CenterX;
        P2.Y = (X2 - CenterX) * Sin + (Y2 - CenterY) * Cos + CenterY;
        P2.Z = Z;
        P3.X = (X3 - CenterX) * Cos - (Y3 - CenterY) * Sin + CenterX;
        P3.Y = (X3 - CenterX) * Sin + (Y3 - CenterY) * Cos + CenterY;
        P3.Z = Z;
        P4.X = (X4 - CenterX) * Cos - (Y4 - CenterY) * Sin + CenterX;
        P4.Y = (X4 - CenterX) * Sin + (Y4 - CenterY) * Cos + CenterY;
        P4.Z = Z;
    } else {
        P1 = FVector(X1, Y1, Z);
        P2 = FVector(X2, Y2, Z);
        P3 = FVector(X3, Y3, Z);
        P4 = FVector(X4, Y4, Z);
    }
    new (Vertices) FCanvasVertex(P1, Color1, U1, V1);
    new (Vertices) FCanvasVertex(P2, Color2, U2, V2);
    new (Vertices) FCanvasVertex(P3, Color3, U3, V3);
    new (Vertices) FCanvasVertex(P1, Color1, U1, V1);
    new (Vertices) FCanvasVertex(P3, Color3, U3, V3);
    new (Vertices) FCanvasVertex(P4, Color4, U4, V4);
    PrimitiveCount += 2;
}

// FCategoryLineBatcher::FCategoryLineBatcher: an empty batch with a category. The names are invented.
FCategoryLineBatcher::FCategoryLineBatcher(FRenderInterface *InRI, INT InCategory, UBOOL InZTest)
    : FLineBatcher(InRI, InZTest), Category(InCategory)
{
}

// FCategoryLineBatcher::~FCategoryLineBatcher: frees the vertices of the base class. The name is invented.
FCategoryLineBatcher::~FCategoryLineBatcher()
{
}
