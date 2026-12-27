// line_batcher.h -- lines in the world that are drawn at once
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetStride, HintDynamic, GetComponents, GetRawStreamData.
#ifndef VERSUS_RENDER_LINE_BATCHER_H
#define VERSUS_RENDER_LINE_BATCHER_H

#include "../core/containers.h"
#include "../math/core_math.h"
#include "render_streams.h"

class FRenderInterface;

// 0x10 bytes
struct FLineVertex {
    FVector Position;                       // +0x00
    FColor Color;                           // +0x0c

    FLineVertex(FVector InPosition, FColor InColor)
    {
        Position = InPosition;
        Color = InColor;
    }
};

#pragma pack(push, 4)

// 0x20 bytes
class FLineBatcher : public FVertexStream {
public:
    TArray<FLineVertex> Vertices;           // +0x04
    QWORD CacheId;                          // +0x10
    UBOOL ZTest;                            // +0x18
    FRenderInterface *RI;                   // +0x1c

    FLineBatcher(FRenderInterface *InRI, UBOOL InZTest);
    ~FLineBatcher();
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    void DrawLine(FVector Start, FVector End, FColor Color);
    void Flush(DWORD PolyFlags = 0);
};

#pragma pack(pop)

#endif
