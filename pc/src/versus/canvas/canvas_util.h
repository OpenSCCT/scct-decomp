// canvas_util.h -- tiles, text and lines in the coordinates of a canvas
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetStride, HintDynamic, GetComponents, GetRawStreamData,
// SetTransforms, BeginBatch, FlushBatch, DrawBlendedQuad, DrawBlendedTile, AddQuad.
#ifndef VERSUS_CANVAS_CANVAS_UTIL_H
#define VERSUS_CANVAS_CANVAS_UTIL_H

#include "../core/containers.h"
#include "../math/core_math.h"
#include "../render/render_streams.h"

class FRenderInterface;
class FRenderTarget;
class UFont;
class UMaterial;

// 0x18 bytes
struct FCanvasVertex {
    FLOAT X, Y, Z;
    FColor Color;                           // +0x0c
    FLOAT U;                                // +0x10
    FLOAT V;                                // +0x14

    FCanvasVertex(FLOAT InX, FLOAT InY, FLOAT InZ, FColor InColor, FLOAT InU, FLOAT InV)
        : X(InX), Y(InY), Z(InZ), Color(InColor), U(InU), V(InV)
    {
    }
    FCanvasVertex(const FVector &InPoint, FColor InColor, FLOAT InU, FLOAT InV)
        : X(InPoint.X), Y(InPoint.Y), Z(InPoint.Z), Color(InColor), U(InU), V(InV)
    {
    }
};

// The most vertices that one batch holds, from the units that draw. The name is invented.
enum { CANVAS_MaxVertices = 1362 };

#pragma pack(push, 4)

// Collects what is drawn with one material and draws it at once: 0xa8 bytes
class FCanvasUtil : public FVertexStream {
public:
    INT PrimitiveType;                      // +0x04
    UMaterial *Material;                    // +0x08
    INT NumPrimitives;                      // +0x0c
    FRenderInterface *RI;                   // +0x10
    FMatrix CanvasToScreen;                 // +0x14
    FMatrix ScreenToClip;                   // +0x54
    TArray<FCanvasVertex> Vertices;         // +0x94
    QWORD CacheId;                          // +0xa0

    FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRI);
    ~FCanvasUtil();
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    void SetTransforms(FRenderInterface *InRI, FLOAT SizeX, FLOAT SizeY);
    void BeginPrimitive(INT InType, UMaterial *InMaterial, INT NumVertices)
    {
        if (PrimitiveType != InType || Material != InMaterial
            || Vertices.Num() + NumVertices > CANVAS_MaxVertices) {
            Flush();
            PrimitiveType = InType;
            Material = InMaterial;
        }
    }
    void Flush();
    void BeginBatch();
    void FlushBatch();
    void DrawLine(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FColor Color);
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
        FLOAT Z, UMaterial *InMaterial, FColor Color);
    void DrawBlendedQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
        UMaterial *InMaterial, FColor Color1, FColor Color2, FColor Color3, FColor Color4,
        BYTE Blending, UBOOL ZWrite, UBOOL AlphaTest);
    void DrawBlendedTile(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
        UMaterial *InMaterial, FColor Color, BYTE Blending, UBOOL ZWrite, UBOOL AlphaTest)
    {
        DrawBlendedQuad(Points, U1, V1, U2, V2, InMaterial, Color, Color, Color, Color, Blending,
            ZWrite, AlphaTest);
    }
    void AddQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2, FColor Color1,
        FColor Color2, FColor Color3, FColor Color4);
    INT DrawString(INT StartX, INT StartY, const TCHAR *Text, UFont *Font, FColor Color);
};

#pragma pack(pop)

#endif
