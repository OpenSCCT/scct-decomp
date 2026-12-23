// versus_static_mesh_calculate_lighting.cpp -- vertex lighting of a static mesh instance
#include "versus_static_mesh_calculate_lighting.h"
#include "versus_app_memzero.h"

// CalculateStaticMeshLighting (0x14ca50; the trace string of the editor's copy names it) --
// recomputes the vertex colors of an instance from its static lights, then tints them with the
// colors of the mesh.
void CalculateStaticMeshLighting(UStaticMesh *StaticMesh, UStaticMeshInstance *Instance,
                                 FDynamicActor *DynamicActor)
{
    appMemzero(&Instance->ColorStream.Colors(0),
               Instance->ColorStream.Colors.Num() * sizeof(FColor));
    Instance->ColorStream.Revision++;

    for (INT LightIndex = 0; LightIndex < Instance->Lights.Num(); LightIndex++) {
        FStaticMeshLightInfo *LightInfo = &Instance->Lights(LightIndex);
        LightInfo->Applied = 0;
        if (LightInfo->LightActor) {
            FDynamicLight *Light = LightInfo->LightActor->GetLightRenderData();
            if (DynamicActor->IsLightExcluded(LightInfo->LightActor))
                continue;
            if (Light && !Light->IsDynamic()) {
                FStaticMeshVertex *SrcVertex = &StaticMesh->VertexStream.Vertices(0);
                FColor *DestColor = &Instance->ColorStream.Colors(0);
                BYTE *VisibilityByte =
                    LightInfo->VisibilityBits.Num() ? &LightInfo->VisibilityBits(0) : 0;
                BYTE BitMask = 1;

                for (INT i = 0; i < StaticMesh->VertexStream.Vertices.Num(); i++) {
                    FVector SamplePoint =
                        DynamicActor->LocalToWorld.TransformFVector(SrcVertex->Position);
                    FVector SampleNormal =
                        DynamicActor->LocalToWorld.TransformNormal(SrcVertex->Normal).SafeNormal();

                    if (*VisibilityByte & BitMask) {
                        FVector Color = Light->Color * DynamicActor->Actor->LightScale
                            * Light->SampleIntensity(SamplePoint, SampleNormal);
                        *DestColor += FColor(FPlane(Color, 0.f));
                    }

                    DestColor++;
                    SrcVertex++;
                    BitMask *= 2;
                    if (!BitMask) {
                        VisibilityByte++;
                        BitMask = 1;
                    }
                }
                LightInfo->Applied = 1;
            }
        }
    }

    FColor *SrcColor = &StaticMesh->ColorStream.Colors(0);
    FColor *DestColor = &Instance->ColorStream.Colors(0);
    for (INT i = 0; i < StaticMesh->VertexStream.Vertices.Num(); i++) {
        if (StaticMesh->UseVertexColor) {
            DestColor->R = (SrcColor->R * DestColor->R) / 255;
            DestColor->G = (SrcColor->G * DestColor->G) / 255;
            DestColor->B = (SrcColor->B * DestColor->B) / 255;
        }
        DestColor->A = SrcColor->A;
        SrcColor++;
        DestColor++;
    }
}

// Scaffolding for the link, not part of the unit.
// The function is only called, as retail's draw function 0x14cea0 does. Handing its address out
// changes its register assignment: BitMask moves into bl.
void Driver_14ca50(UStaticMesh *StaticMesh, UStaticMeshInstance *Instance,
                   FDynamicActor *DynamicActor)
{
    CalculateStaticMeshLighting(StaticMesh, Instance, DynamicActor);
}
