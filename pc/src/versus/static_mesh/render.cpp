// render.cpp -- draws the static mesh of an actor
//
// A mesh whose sections were all put into the level's batches is drawn from the batches. Any other
// mesh is drawn from its own streams. The projectors on the actor follow in passes of their own.
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // defined below
#include "render_types.h"
#include "../render/render_globals.h"

extern TList<FProjectorRenderBatch *> *GProjectorList;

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

// The material of a section: the actor's skin, then the mesh's own, then the default.
inline UMaterial *UStaticMesh::GetSkin(AActor *Owner, INT SectionIndex)
{
    UMaterial *Material = Owner->GetSkin(SectionIndex);
    if (!Material)
        Material = Materials(SectionIndex).Material;
    if (!Material)
        Material = GEngine->DefaultMaterial;
    return Material;
}

// FAKEMATCH: the original is the FMatrix::TransformFVector of every other file, which returns the
// transformed plane directly. Retail's expansion here keeps the result in a vector of its own.
inline FVector FMatrix::TransformFVector(const FVector &V) const
{
    FVector Result;
    Result = TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
    return Result;
}

// RenderStaticMesh (0x14cea0; the name is made after what it does)
void RenderStaticMesh(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                      TList<FDynamicLight *> *Lights, TList<FProjectorRenderInfo *> *Projectors,
                      FRenderInterface *RI)
{
    AActor *Owner = DynamicActor->Actor;
    UStaticMesh *StaticMesh = Owner->StaticMesh;
    UStaticMeshInstance *Instance = 0;
    INT CurrentPass = RI->CurrentPass;

    if (!StaticMesh->VertexStream.Vertices.Num())
        return;

    INT NumLights = 0;
    if (!Owner->GetLightingActor()->bUnlit && SceneNode->Viewport->IsLit()) {
        if (Owner->StaticMeshInstance
            && Owner->StaticMeshInstance->ColorStream.Colors.Num()
                == StaticMesh->VertexStream.Vertices.Num()) {
            UBOOL bValid = 1;
            for (INT i = 0; i < Owner->StaticMeshInstance->Lights.Num(); i++) {
                if (Owner->StaticMeshInstance->Lights(i).VisibilityBits.Num()
                    != (StaticMesh->VertexStream.Vertices.Num() + 7) / 8) {
                    bValid = 0;
                    break;
                }
            }
            if (bValid) {
                Instance = Owner->StaticMeshInstance;
                UBOOL bUpdate = 0;
                for (INT LightIndex = 0; LightIndex < Instance->Lights.Num(); LightIndex++) {
                    FStaticMeshLightInfo &LightInfo = Instance->Lights(LightIndex);
                    if (!LightInfo.LightActor) {
                        Instance->Lights.Remove(LightIndex);
                        LightIndex = Min(0, LightIndex - 1);
                    } else {
                        FDynamicLight *Light = LightInfo.LightActor->GetLightRenderData();
                        UBOOL bRemoved = !Light || Light->IsDynamic();
                        if (bRemoved == LightInfo.Applied) {
                            bUpdate = 1;
                            break;
                        }
                    }
                }
                if (bUpdate)
                    UpdateStaticMeshLighting(StaticMesh, Instance, DynamicActor);
            }
        }

        FSphere LightSphere = DynamicActor->BoundingSphere;
        if (DynamicActor->Actor->bSpecialLit && !DynamicActor->Actor->bStaticLighting)
            LightSphere.W = -1.f;

        if (DynamicActor->Actor->StaticSectionBatches.Num() != StaticMesh->Sections.Num()) {
            RI->EnableLighting(1, 1, 0, 0, LightSphere);
            RI->SetAmbientLight(DynamicActor->AmbientColor);
        } else {
            UBOOL bDynamic = RI->bDynamicLighting != 0;
            if (!bDynamic) {
                for (TList<FDynamicLight *> *Light = Lights; Light; Light = Light->Next) {
                    if (!Instance || Light->Element->Dynamic || Light->Element->Changed) {
                        bDynamic = 1;
                        break;
                    }
                }
            }
            RI->EnableLighting(bDynamic, 1, 0, 0, LightSphere);
            RI->SetAmbientLight(FColor(0, 0, 0, 255));
        }

        for (TList<FDynamicLight *> *Light = Lights; Light; Light = Light->Next) {
            if (!Instance || Light->Element->Dynamic || Light->Element->Changed)
                RI->SetLight(NumLights++, Light->Element);
        }
    } else {
        RI->EnableLighting(1, 1, 0, 0, DynamicActor->BoundingSphere);
        RI->SetAmbientLight(FColor(255, 255, 255, 255));
    }

    if (CurrentPass == 1)
        RI->SetHeatMaterial(0, DynamicActor->Actor->bSideFadeEffect,
                            DynamicActor->Actor->HeatIntensity);
    else if (CurrentPass == 3)
        RI->SetHeatOpacity(DynamicActor->Actor->HeatOpacity);
    else if (CurrentPass == 13)
        RI->SetEMFMaterial(DynamicActor->Actor->bEMFIsOn, DynamicActor->Actor->EMFIntensity, 0);
    else if (CurrentPass == 14)
        RI->SetEMFOpacity(DynamicActor->Actor->bEMFIsOn, DynamicActor->Actor->EMFOpacity, 0);

    if (DynamicActor->Actor->StaticSectionBatches.Num() == StaticMesh->Sections.Num()) {
        RI->SetCullMode(SceneNode->Determinant < 0.f ? 1 : 0);
        for (INT SortPass = 0; SortPass < 2; SortPass++) {
            for (INT SectionIndex = 0; SectionIndex < StaticMesh->Sections.Num(); SectionIndex++) {
                FStaticMeshBatchIndex &Entry =
                    DynamicActor->Actor->StaticSectionBatches(SectionIndex);
                if (Entry.ElementIndex != INDEX_NONE) {
                    FStaticMeshBatch &Batch = SceneNode->Level->StaticMeshBatches(Entry.BatchIndex);
                    UMaterial *Material = StaticMesh->GetSkin(DynamicActor->Actor, SectionIndex);
                    UBOOL bSorted = Material->RequiresSorting()
                        && (DynamicActor->BoundingSphere - SceneNode->ViewOrigin).SizeSquared()
                            < 8192.f * 8192.f;
                    RI->SetMaterial(Material);
                    FVertexStream *Stream = &Batch.VertexStream;
                    RI->SetVertexStreams(0, &Stream, 1);

                    FStaticMeshBatchElement &Element = Batch.Elements(Entry.ElementIndex);
                    if (Element.NumPrimitives > 0) {
                        if ((SortPass == 0 && !bSorted) || (SortPass == 1 && bSorted)) {
                            INT FirstIndex;
                            if (!bSorted) {
                                RI->SetIndexBuffer(&Batch.IndexBuffer, 0);
                                FirstIndex = Element.FirstIndex;
                            } else {
                                FSortedIndexBuffer IndexBuffer(
                                    StaticMesh, SectionIndex,
                                    DynamicActor->WorldToLocal.TransformFVector(
                                        SceneNode->ViewOrigin),
                                    Element.MinVertexIndex,
                                    DynamicActor->Determinant < 0.f ? 1 : 0);
                                FirstIndex = RI->SetDynamicIndexBuffer(&IndexBuffer, 0);
                            }
                            RI->DrawPrimitive(0, FirstIndex, Element.NumPrimitives,
                                              Element.MinVertexIndex, Element.MaxVertexIndex);

                            if (CurrentPass == 0 || CurrentPass == 6) {
                                AActor *Actor = DynamicActor->Actor->VirtualSlot75();
                                if (Actor->Projectors.Num()) {
                                    RI->PushState();
                                    for (INT i = 0; i < Actor->Projectors.Num(); i++) {
                                        FProjectorRenderInfo *Info = Actor->Projectors(i);
                                        if (!Info->Render(
                                                DynamicActor->Actor->Level->TimeSeconds)) {
                                            Actor->Projectors.Remove(i--);
                                        } else {
                                            RI->EnableLighting(0, 0, 0, 0,
                                                               FSphere(GMath_Zero, 0.f));
                                            RI->SetProjectorMaterial(
                                                SceneNode->GetProjectorMaterial(
                                                    Info, StaticMesh->GetSkin(DynamicActor->Actor,
                                                                              SectionIndex)),
                                                0);
                                            RI->DrawPrimitive(0, FirstIndex, Element.NumPrimitives,
                                                              Element.MinVertexIndex,
                                                              Element.MaxVertexIndex);
                                        }
                                    }
                                    RI->PopState();
                                }
                                if (Projectors) {
                                    RI->PushState();
                                    for (TList<FProjectorRenderInfo *> *Link = Projectors; Link;
                                         Link = Link->Next) {
                                        FProjectorRenderInfo *Info = Link->Element;
                                        if (Info->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                                            RI->EnableLighting(0, 0, 0, 0,
                                                               FSphere(GMath_Zero, 0.f));
                                            RI->SetProjectorMaterial(
                                                SceneNode->GetProjectorMaterial(
                                                    Info, StaticMesh->GetSkin(DynamicActor->Actor,
                                                                              SectionIndex)),
                                                0);
                                            RI->DrawPrimitive(0, FirstIndex, Element.NumPrimitives,
                                                              Element.MinVertexIndex,
                                                              Element.MaxVertexIndex);
                                        }
                                    }
                                    RI->PopState();
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        RI->SetTransform(0, DynamicActor->LocalToWorld);

        BYTE UVStreams = 0;
        INT i;
        for (i = 0; i < StaticMesh->Materials.Num(); i++)
            UVStreams |= StaticMesh->GetSkin(DynamicActor->Actor, i)->RequiredUVStreams();

        FVertexStream *Streams[16];
        INT NumStreams = 0;
        Streams[NumStreams++] = &StaticMesh->VertexStream;
        if (StaticMesh->UseVertexColor)
            Streams[NumStreams++] = &StaticMesh->ColorStream;
        else
            Streams[NumStreams++] = &StaticMesh->AlphaStream;
        if (Instance)
            Streams[NumStreams++] = &Instance->ColorStream;
        BYTE UVStreamMask = 0xff;
        for (i = 0; i < StaticMesh->UVStreams.Num(); i++, UVStreamMask <<= 1) {
            if (UVStreams & UVStreamMask)
                Streams[NumStreams++] = &StaticMesh->UVStreams(i);
        }
        RI->SetVertexStreams(0, Streams, NumStreams);
        RI->SetIndexBuffer(&StaticMesh->IndexBuffer, 0);

        for (INT SortPass = GFirstStaticMeshPass; SortPass < GNumStaticMeshPasses; SortPass++) {
            for (INT SectionIndex = 0; SectionIndex < StaticMesh->Sections.Num(); SectionIndex++) {
                UMaterial *Material = StaticMesh->GetSkin(DynamicActor->Actor, SectionIndex);
                UBOOL bSorted = Material->RequiresSorting();
                if (SortPass == 0) {
                    if (!bSorted) {
                        FStaticMeshSection &Section = StaticMesh->Sections(SectionIndex);
                        if (Section.NumPrimitives > 0) {
                            RI->SetMaterial(Material);
                            RI->DrawPrimitive(Section.IsStrip ? 1 : 0, Section.FirstIndex,
                                              Section.NumPrimitives, Section.MinVertexIndex,
                                              Section.MaxVertexIndex);
                        }
                    }
                } else if (SortPass == 1 && bSorted) {
                    RenderSortedStaticMeshSection(SceneNode, DynamicActor, StaticMesh,
                                                  SectionIndex, Material, RI);
                }
            }
        }

        if (GNumStaticMeshPasses == 2 && (CurrentPass == 0 || CurrentPass == 6)) {
            AActor *Actor = DynamicActor->Actor->VirtualSlot75();
            if (Actor->Projectors.Num()) {
                RI->SetIndexBuffer(&StaticMesh->IndexBuffer, 0);
                for (INT i = 0; i < Actor->Projectors.Num(); i++) {
                    FProjectorRenderInfo *Info = Actor->Projectors(i);
                    if (!Info->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                        Actor->Projectors.Remove(i--);
                        continue;
                    }
                    for (INT SectionIndex = 0; SectionIndex < StaticMesh->Sections.Num();
                         SectionIndex++) {
                        if (StaticMesh->Sections(SectionIndex).NumPrimitives > 0) {
                            RI->EnableLighting(0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
                            UMaterial *Material = SceneNode->GetProjectorMaterial(
                                Info, StaticMesh->GetSkin(DynamicActor->Actor, SectionIndex));
                            FStaticMeshSection &Section = StaticMesh->Sections(SectionIndex);
                            RI->SetProjectorMaterial(Material, 0);
                            RI->DrawPrimitive(Section.IsStrip ? 1 : 0, Section.FirstIndex,
                                              Section.NumPrimitives, Section.MinVertexIndex,
                                              Section.MaxVertexIndex);
                        }
                    }
                }
            }
            if (Projectors) {
                RI->SetIndexBuffer(&StaticMesh->IndexBuffer, 0);
                for (TList<FProjectorRenderInfo *> *Link = Projectors; Link; Link = Link->Next) {
                    FProjectorRenderInfo *Info = Link->Element;
                    if (!Info->Render(DynamicActor->Actor->Level->TimeSeconds))
                        continue;
                    for (INT SectionIndex = 0; SectionIndex < StaticMesh->Sections.Num();
                         SectionIndex++) {
                        if (StaticMesh->Sections(SectionIndex).NumPrimitives > 0) {
                            RI->EnableLighting(0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
                            UMaterial *Material = SceneNode->GetProjectorMaterial(
                                Info, StaticMesh->GetSkin(DynamicActor->Actor, SectionIndex));
                            FStaticMeshSection &Section = StaticMesh->Sections(SectionIndex);
                            RI->SetProjectorMaterial(Material, 0);
                            RI->DrawPrimitive(Section.IsStrip ? 1 : 0, Section.FirstIndex,
                                              Section.NumPrimitives, Section.MinVertexIndex,
                                              Section.MaxVertexIndex);
                        }
                    }
                }
            }
        }
    }

    if (CurrentPass == 0 || CurrentPass == 6) {
        for (INT i = 0; i < Owner->StaticMeshProjectors.Num(); i++) {
            FStaticProjectorInfo *Ref = Owner->StaticMeshProjectors(i);
            if (!Ref->RenderInfo->Render(DynamicActor->Actor->Level->TimeSeconds)) {
                delete Owner->StaticMeshProjectors(i);
                Owner->StaticMeshProjectors.Remove(i--);
            } else {
                FProjectorRenderBatch *Batch = 0;
                for (TList<FProjectorRenderBatch *> *Link = GProjectorList; Link;
                     Link = Link->Next) {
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
}

// Scaffolding for the link, not part of the unit. The caller keeps its stack aligned to eight
// bytes for its own double. The link then knows that the function above need not align its own.
void Driver_14cea0(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                   TList<FDynamicLight *> *Lights, TList<FProjectorRenderInfo *> *Projectors,
                   FRenderInterface *RI)
{
    FVertexStream *Stream = 0;
    DOUBLE CurrentTime = DynamicActor->Actor->Level->TimeSeconds;
    RI->SetVertexStreams(0, &Stream, 1);
    Projectors->Element->Render(CurrentTime);
    RenderStaticMesh(DynamicActor, SceneNode, Lights, Projectors, RI);
    RenderStaticMesh(DynamicActor + 1, SceneNode, Lights, Projectors, RI);
    Projectors->Element->Render(CurrentTime);
}
