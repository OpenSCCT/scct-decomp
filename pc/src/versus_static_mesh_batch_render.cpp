// versus_static_mesh_batch_render.cpp -- drawing the collected static mesh batches
// (Versus 0x14b900).
#include "versus_static_mesh_batch_render.h"
#include "versus_app_memzero.h"

// IsLit (invented name): whether the viewport shows lighting; 5 is the lit view.
inline UBOOL IsLit(UViewport *Viewport)
{
    return Viewport->Actor && Viewport->Actor->RendMap == 5;
}

// FStaticMeshBatchList::Render (invented name): draws the collected elements of every batch,
// first those of the opaque batches, then those of the translucent ones back to front. Then empties
// the list.
void FStaticMeshBatchList::Render(FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    RI->SetTransform(0, GIdentityMatrix);
    RI->SetCullMode(SceneNode->Determinant < 0.f ? 1 : 0);
    UBOOL bDynamic = RI->bDynamicLighting != 0;

    for (INT i = 0; i < NumBatches; i++) {
        FStaticMeshBatch &Batch = Level->StaticMeshBatches(Batches[i]);
        if (!IsBatchSorted(Batch)) {
            FVertexStream *Stream = &Batch.VertexStream;
            RI->SetVertexStreams(0, &Stream, 1);
            RI->SetIndexBuffer(&Batch.IndexBuffer, 0);
            UBOOL bUnlit = 0;
            RI->EnableLighting(bDynamic, IsLit(SceneNode->Viewport),
                               0, 0, FSphere(*GMath_Zero, 0.f));
            if (bDynamic)
                RI->SetAmbientLight(FColor(0, 0, 0, 255));
            RI->SetMaterial(GetBatchMaterial(Batch));
            for (INT j = 0; j < NumElements[Batches[i]]; j++) {
                FStaticMeshBatchElement &Element =
                    Batch.Elements(Elements[Batches[i]][j]);
                if (GetElementActor(Element)->GetLightingActor()->bUnlit != bUnlit) {
                    bUnlit = GetElementActor(Element)->GetLightingActor()->bUnlit;
                    if (bUnlit) {
                        RI->EnableLighting(1, IsLit(SceneNode->Viewport),
                                           0, 0, FSphere(*GMath_Zero, 0.f));
                        RI->SetAmbientLight(FColor(255, 255, 255, 255));
                    } else {
                        RI->EnableLighting(bDynamic, IsLit(SceneNode->Viewport),
                                           0, 0, FSphere(*GMath_Zero, 0.f));
                        if (bDynamic)
                            RI->SetAmbientLight(FColor(0, 0, 0, 255));
                    }
                    RI->SetMaterial(GetBatchMaterial(Batch));
                }
                RI->DrawPrimitive(0, Element.FirstIndex, Element.NumPrimitives,
                                  Element.MinVertexIndex, Element.MaxVertexIndex);
            }
        }
    }

    for (INT i = 0; i < NumBatches; i++) {
        FStaticMeshBatch &Batch = Level->StaticMeshBatches(Batches[i]);
        if (IsBatchSorted(Batch)) {
            FVertexStream *Stream = &Batch.VertexStream;
            FStaticMeshBatchSortedIndexBuffer IndexBuffer(
                &Batch, Elements[Batches[i]], NumElements[Batches[i]],
                SceneNode->ViewOrigin);
            RI->SetVertexStreams(0, &Stream, 1);
            INT FirstIndex = RI->SetDynamicIndexBuffer(&IndexBuffer, 0);
            UBOOL bUnlit = 0;
            RI->EnableLighting(bDynamic, IsLit(SceneNode->Viewport),
                               0, 0, FSphere(*GMath_Zero, 0.f));
            if (bDynamic)
                RI->SetAmbientLight(FColor(0, 0, 0, 255));
            RI->SetMaterial(GetBatchMaterial(Batch));
            for (INT j = 0; j < NumElements[Batches[i]]; j++) {
                FStaticMeshBatchElement &Element =
                    Batch.Elements(Elements[Batches[i]][j]);
                if (GetElementActor(Element)->GetLightingActor()->bUnlit != bUnlit) {
                    bUnlit = GetElementActor(Element)->GetLightingActor()->bUnlit;
                    if (bUnlit) {
                        RI->EnableLighting(1, IsLit(SceneNode->Viewport),
                                           0, 0, FSphere(*GMath_Zero, 0.f));
                        RI->SetAmbientLight(FColor(255, 255, 255, 255));
                    } else {
                        RI->EnableLighting(bDynamic, IsLit(SceneNode->Viewport),
                                           0, 0, FSphere(*GMath_Zero, 0.f));
                        if (bDynamic)
                            RI->SetAmbientLight(FColor(0, 0, 0, 255));
                    }
                    RI->SetMaterial(GetBatchMaterial(Batch));
                }
                RI->DrawPrimitive(0, FirstIndex, Element.NumPrimitives, Element.MinVertexIndex,
                                  Element.MaxVertexIndex);
                FirstIndex += Element.NumPrimitives * 3;
            }
        }
    }

    NumBatches = 0;
    appMemzero(Elements, Level->StaticMeshBatches.Num() * sizeof(INT *));
}

// Scaffolding for the link, not part of the unit.
void Driver_14b900(FStaticMeshBatchList *List, FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    List[0].Render(SceneNode, RI);
    List[1].Render(SceneNode, RI);
}
