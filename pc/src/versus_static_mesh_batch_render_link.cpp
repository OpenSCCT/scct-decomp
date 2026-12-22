// versus_static_mesh_batch_render_link.cpp -- what drawing the static mesh batches calls, as link
// context. Never a unit of its own.
#include "versus_static_mesh_batch_render.h"

// 0x14b370 (versus_vd8_item_0089.cpp), which retail leaves out of line
__declspec(noinline)
FStaticMeshBatchSortedIndexBuffer::FStaticMeshBatchSortedIndexBuffer(FStaticMeshBatch *InBatch,
                                                                     INT *InElementIndices,
                                                                     INT InNumElements,
                                                                     FVector InViewOrigin)
{
    Batch = InBatch;
    ElementIndices = InElementIndices;
    NumElements = InNumElements;
    ViewOrigin = InViewOrigin;
    Size = 0;
    for (INT i = 0; i < NumElements; i++)
        Size += Batch->Elements(ElementIndices[i]).NumPrimitives * 3 * sizeof(_WORD);
}

// Scaffolding for the link.
void Escape(void *);
void Driver_14b370(FStaticMeshBatch *Batch, INT *ElementIndices, INT NumElements, FVector View)
{
    FStaticMeshBatchSortedIndexBuffer Buffer(Batch, ElementIndices, NumElements, View);
    Escape(&Buffer);
}
