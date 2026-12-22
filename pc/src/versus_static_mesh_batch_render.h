// versus_static_mesh_batch_render.h -- the batches a scene draws and the sorted view of one
#ifndef VERSUS_STATIC_MESH_BATCH_RENDER_H
#define VERSUS_STATIC_MESH_BATCH_RENDER_H

#include "versus_static_mesh_render_types.h"

#pragma pack(push, 4)

extern FMatrix GIdentityMatrix;

// The batch elements of the level that a scene has collected (0x14e3f0 fills the list).
struct FStaticMeshBatchList {
    ULevel *Level;                                              // 0x00
    INT *Batches;                                               // 0x04
    INT **Elements;                                             // 0x08, by batch
    INT *NumElements;                                           // 0x0c, by batch
    INT NumBatches;                                             // 0x10

    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);  // 0x14b900
};

// versus_static_mesh_render_types.h leaves these members of a batch and of its elements unnamed.
inline UMaterial *GetBatchMaterial(const FStaticMeshBatch &Batch)
{
    return (UMaterial *)Batch.unk_0;
}
inline UBOOL IsBatchSorted(const FStaticMeshBatch &Batch) { return Batch.unk_4; }
inline AActor *GetElementActor(const FStaticMeshBatchElement &Element)
{
    return (AActor *)Element.unk_0;
}

// Elements of a batch whose nearby triangles are sorted back to front from a view point.
class FStaticMeshBatchSortedIndexBuffer : public FIndexBuffer {
public:
    FStaticMeshBatch *Batch;                                    // 0x04
    INT *ElementIndices;                                        // 0x08
    INT NumElements;                                            // 0x0c
    FVector ViewOrigin;                                         // 0x10
    QWORD CacheId;                                              // 0x1c
    INT Size;                                                   // 0x24

    FStaticMeshBatchSortedIndexBuffer(FStaticMeshBatch *InBatch, INT *InElementIndices,
                                      INT InNumElements, FVector InViewOrigin); // 0x14b370

    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

#pragma pack(pop)

#endif // VERSUS_STATIC_MESH_BATCH_RENDER_H
