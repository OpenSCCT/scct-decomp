// canvas_batches.h -- the batches of canvas tiles and of world lines
//
// The names of the classes are those of the allocation tag (FCanvasUtil) and of Versus. The member names
// follow their roles.
#ifndef CAMPAIGN_RENDER_CANVAS_BATCHES_H
#define CAMPAIGN_RENDER_CANVAS_BATCHES_H

#include "../math/core_math.h"
#include "render_interface.h"
#include "vertex_streams.h"

// The counter of cache identifiers that the files of UModel and of these batches share (0x111f6818).
extern DWORD GNextCacheId;

static inline QWORD MakeSharedCacheID(ECacheIDBase Base)
{
    return (QWORD)GNextCacheId++ * 256 + Base;
}

class UMaterial;
class UViewport;

enum EPrimitiveType {
    PT_TriangleList,
    PT_LineList = 4             // unproved
};

struct FCanvasVertex {
    FVector Point;
    FColor Color;
    FLOAT U, V;

    FCanvasVertex(FVector InPoint, FColor InColor, FLOAT InU, FLOAT InV)
        : Point(InPoint), Color(InColor), U(InU), V(InV)
    {
    }
};

struct FLineVertex {
    FVector Point;
    FColor Color;

    FLineVertex(const FVector &InPoint, FColor InColor) : Point(InPoint), Color(InColor) {}
};

#pragma pack(push, 4)

// Collects tiles and text in canvas coordinates: 0xbc bytes (table 0x110d9a98).
class FCanvasUtil : public FVertexStream {
public:
    INT PrimitiveType;                      // 0x14
    UMaterial *Material;                    // 0x18
    INT PrimitiveCount;                     // 0x1c
    INT unk_20;                             // 1 at first
    INT SizeX, SizeY;                       // 0x24
    FRenderInterface *RI;                   // 0x2c
    FMatrix ClipToCanvas;                   // 0x30
    FMatrix CanvasToClip;                   // 0x70
    TArray<FCanvasVertex> Vertices;         // 0xb0

    FCanvasUtil(UViewport *Viewport, FRenderInterface *InRI);           // 0x1a7670
    FCanvasUtil(INT InSizeX, INT InSizeY, INT Option, FRenderInterface *InRI);    // 0x1a7810
    virtual INT GetRevision();                                          // 0x1a5020
    virtual INT GetStride();                                            // 0x1a5030
    virtual INT GetSize();                                              // 0x1a5a80
    virtual void GetStreamData(void *Dest, INT First, INT Count);       // 0x1a5a90
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);        // 0x1a5ad0
    virtual void SetViewport(UViewport *Viewport, FRenderInterface *InRI);    // 7: 0x1a5930
    ~FCanvasUtil();                                                     // 0x1a7980

    void Flush(UBOOL Option);                                           // 0x1a5e30
    void SetPrimitive(INT InType, UMaterial *InMaterial);               // 0x1a5ef0
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2, FLOAT Z,
                  UMaterial *InMaterial, FColor Color, UBOOL Option);   // 0x1a62e0
    void DrawQuad(FLOAT X1, FLOAT Y1, FLOAT U1, FLOAT V1, FColor Color1,
                  FLOAT X2, FLOAT Y2, FLOAT U2, FLOAT V2, FColor Color2,
                  FLOAT X3, FLOAT Y3, FLOAT U3, FLOAT V3, FColor Color3,
                  FLOAT X4, FLOAT Y4, FLOAT U4, FLOAT V4, FColor Color4,
                  FLOAT Z, UMaterial *InMaterial, FLOAT Angle);         // 0x1a6770
};

// Lines in the world, collected for one draw call: 0x28 bytes (table 0x110d9a58).
class FLineBatcher : public FVertexStream {
public:
    TArray<FLineVertex> Vertices;           // 0x14
    UBOOL ZTest;                            // 0x20
    FRenderInterface *RI;                   // 0x24

    FLineBatcher(FRenderInterface *InRI, UBOOL InZTest);                // 0x1a7510
    virtual INT GetRevision();                                          // 0x1a4fc0
    virtual INT GetStride();                                            // 0x1a4fd0
    virtual INT GetSize();                                              // 0x1a58d0
    virtual void GetStreamData(void *Dest, INT First, INT Count);       // 0x1a58e0
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);        // 0x1a5910
    virtual void VirtualSlot7(INT, INT, INT);                           // 0x1a4ef0
    ~FLineBatcher();                                                    // 0x1a7570

    void DrawLine(const FVector &Start, const FVector &End, FColor Color);    // 0x1a6200
};

// Lines of one category: 0x2c bytes (table 0x110d9a78).
class FCategoryLineBatcher : public FLineBatcher {
public:
    INT Category;                           // 0x28

    FCategoryLineBatcher(FRenderInterface *InRI, INT InCategory, UBOOL InZTest);    // 0x1a75c0
    virtual void VirtualSlot7(INT, INT, INT);                           // 0x1a4fb0
    ~FCategoryLineBatcher();                                            // 0x1a7620
};

#pragma pack(pop)

// Draws the vertices of a canvas batch.
struct FCanvasPass : public FMaterialPass {
    INT PrimitiveType;          // 0x1c
    INT FirstVertex;            // 0x20
    INT PrimitiveCount;         // 0x24

    FCanvasPass(INT InType, INT InFirst, INT InCount);
    virtual void Draw(FRenderInterface *RI);                            // 0x1a5350
};

#endif // CAMPAIGN_RENDER_CANVAS_BATCHES_H
