// versus_level_batches.cpp -- prepares the leaf lists and static mesh batches of a level (Versus)
#include "versus_level_batches_types.h"

// ULevel::InitRenderData: fills in the ambient colour of every zone, lists the static actors of
// every BSP leaf, adds an empty list per zone and sorts the sections of the static mesh actors
// into batches by material.
void ULevel::InitRenderData()
{
    for (INT ZoneIndex = 0; ZoneIndex < Model->Zones.Num(); ZoneIndex++) {
        AZoneInfo *Zone = GetZoneActor(ZoneIndex);
        Zone->m_RefAmbientColor = FColor(
            FGetHSV(Zone->AmbientHue, Zone->AmbientSaturation, Zone->AmbientBrightness));
    }

    for (INT LeafIndex = 0; LeafIndex < Model->Leaves.Num(); LeafIndex++)
        new(LeafActors) TArray<AActor *>;

    for (INT ActorIndex = 0; ActorIndex < Actors.Num(); ActorIndex++) {
        AActor *Actor = Actors(ActorIndex);
        if (Actor && Actor->bStatic) {
            Actor->GetActorRenderData();
            for (INT i = 0; i < Actor->Leaves.Num(); i++)
                LeafActors(Actor->Leaves(i)).AddItem(Actor);
        }
    }

    for (INT PortalZone = 0; PortalZone < Model->Zones.Num(); PortalZone++)
        new(ZoneAntiPortals) TArray<AActor *>;

    for (INT BatchActor = 0; BatchActor < Actors.Num(); BatchActor++) {
        AActor *Actor = Actors(BatchActor);
        if (Actor && !Actor->bHidden && Actor->DrawType == DT_StaticMesh && Actor->bStatic &&
            Actor->Projectors.Num() == 0 && Actor->StaticMesh &&
            !Actor->StaticMesh->UseVertexColor && !Actor->GlassEffect) {
            for (INT Section = 0; Section < Actor->StaticMesh->Sections.Num(); Section++) {
                UMaterial *Material = Actor->StaticMesh->GetSkin(Actor, Section);
                INT BatchIndex = INDEX_NONE;
                for (INT i = 0; i < StaticMeshBatches.Num(); i++) {
                    FStaticMeshBatch &Batch = StaticMeshBatches(i);
                    if (Batch.Material == Material &&
                        (!Actor->bDisableSorting || !Batch.Sorted) &&
                        Batch.Vertices.Size < 0x80000) {
                        BatchIndex = i;
                        break;
                    }
                }
                if (BatchIndex == INDEX_NONE) {
                    BatchIndex = StaticMeshBatches.Num();
                    new(StaticMeshBatches)
                        FStaticMeshBatch(Material, Actor->bDisableSorting);
                }
                INT Element = StaticMeshBatches(BatchIndex).AddElement(Actor, Section);
                Actor->StaticSectionBatches.AddItem(FBatchReference(BatchIndex, Element));
            }
        }
    }

    for (INT i = 0; i < StaticMeshBatches.Num(); i++) {
        FStaticMeshBatch *Batch = &StaticMeshBatches(i);
        Batch->Vertices.Batch = Batch;
        Batch->Indices.Batch = Batch;
    }
    bRenderDataReady = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LevelBatches(ULevel *Level, ULevel *Other)
{
    Escape(&GMalloc);
    Escape(&GEngine);
    if (!Level->bRenderDataReady)
        Level->InitRenderData();
    if (!Other->bRenderDataReady)
        Other->InitRenderData();
}
