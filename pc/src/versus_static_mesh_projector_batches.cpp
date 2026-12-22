// versus_static_mesh_projector_batches.cpp -- batches a static mesh actor and its projectors
#include "versus_static_mesh_render_types.h"

extern TList<FProjectorRenderBatch *> *GProjectorList;

// The batched static mesh sections that one scene draws.
struct FStaticMeshBatchList {
    ULevel *Level;
    INT *Batches;
    INT **Elements;
    INT *NumElements;
    INT NumBatches;
};

template <class T> inline T *New(FMemStack &Mem, INT Count = 1, INT Align = 8)
{
    return (T *)Mem.PushBytes(Count * sizeof(T), Align);
}

inline FProjectorRenderBatch::FProjectorRenderBatch(UMaterial *Base, FProjectorRenderInfo *Info,
                                                    UBOOL TwoSided)
    : BaseMaterial(Base), ProjectedMaterial(Info->Material),
      MaterialBlendingOp(Info->MaterialBlendingOp),
      FrameBufferBlendingOp(Info->FrameBufferBlendingOp), bTwoSided(TwoSided),
      bBorderClampMode((Info->ProjectorFlags & PRF_BorderClampMode) != 0), VertexDataSize(0),
      IndexDataSize(0)
{
    VertexStride = 28;
    if (Base)
        VertexStride = 36;
}

// AddStaticMeshAndProjectorBatches (0x14e040; the name is invented)
// Puts each section of the actor's mesh into the scene's batch list, then adds the static
// projectors on the actor to the projector batches.
void AddStaticMeshAndProjectorBatches(FStaticMeshBatchList *BatchList, FDynamicActor *DynamicActor,
                                      FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    AActor *Owner = DynamicActor->Actor;
    UStaticMesh *StaticMesh = Owner->StaticMesh;
    if (!StaticMesh)
        return;

    if (Owner->StaticSectionBatches.Num() == StaticMesh->Sections.Num()) {
        for (INT SectionIndex = 0; SectionIndex < StaticMesh->Sections.Num(); SectionIndex++) {
            FStaticMeshBatchIndex &Entry = Owner->StaticSectionBatches(SectionIndex);
            if (Entry.ElementIndex != INDEX_NONE) {
                if (!BatchList->Elements[Entry.BatchIndex]) {
                    BatchList->Elements[Entry.BatchIndex] = New<INT>(
                        GSceneMem,
                        SceneNode->Level->StaticMeshBatches(Entry.BatchIndex).Elements.Num());
                    BatchList->NumElements[Entry.BatchIndex] = 0;
                    BatchList->Batches[BatchList->NumBatches++] = Entry.BatchIndex;
                }
                BatchList->Elements[Entry.BatchIndex][BatchList->NumElements[Entry.BatchIndex]++] =
                    Entry.ElementIndex;
            }
        }
    }

    AActor *ProjectorOwner = Owner->VirtualSlot75();
    for (INT i = 0; i < ProjectorOwner->StaticMeshProjectors.Num(); i++) {
        FStaticProjectorInfo *Ref = ProjectorOwner->StaticMeshProjectors(i);
        if (!Ref->RenderInfo->Render(DynamicActor->Actor->Level->TimeSeconds)) {
            delete ProjectorOwner->StaticMeshProjectors(i);
            ProjectorOwner->StaticMeshProjectors.Remove(i--);
        } else {
            FProjectorRenderBatch *Batch = 0;
            for (TList<FProjectorRenderBatch *> *Link = GProjectorList; Link; Link = Link->Next) {
                FProjectorRenderBatch *B = Link->Element;
                if (B->ProjectedMaterial == Ref->RenderInfo->Material
                    && B->FrameBufferBlendingOp == Ref->RenderInfo->FrameBufferBlendingOp
                    && B->MaterialBlendingOp == Ref->RenderInfo->MaterialBlendingOp
                    && B->BaseMaterial == Ref->BaseMaterial && B->bTwoSided == Ref->bTwoSided
                    && B->VertexDataSize < 100000)
                    Batch = B;
            }
            if (!Batch) {
                Batch = new (GSceneMem)
                    FProjectorRenderBatch(Ref->BaseMaterial, Ref->RenderInfo, Ref->bTwoSided);
                GProjectorList =
                    new (GSceneMem) TList<FProjectorRenderBatch *>(Batch, GProjectorList);
            }
            Batch->AddPrimitive(new (GSceneMem) FStaticProjectorPrimitive(Ref));
        }
    }
}

// Scaffolding for the link, not part of the unit. The caller keeps its stack aligned to eight
// bytes for its own double. The link then knows that the function above need not align its own.
void Driver_14e040(FStaticMeshBatchList *BatchList, FDynamicActor *DynamicActor,
                   FLevelSceneNode *SceneNode, FRenderInterface *RI, FProjectorRenderInfo *Info)
{
    DOUBLE CurrentTime = DynamicActor->Actor->Level->TimeSeconds;
    Info->Render(CurrentTime);
    AddStaticMeshAndProjectorBatches(BatchList, DynamicActor, SceneNode, RI);
    AddStaticMeshAndProjectorBatches(BatchList + 1, DynamicActor, SceneNode, RI);
    Info->Render(CurrentTime);
}
