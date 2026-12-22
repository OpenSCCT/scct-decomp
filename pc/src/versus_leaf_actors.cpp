// versus_leaf_actors.cpp -- collects the visible actors of one BSP leaf (Versus)
#include "versus_leaf_actors.h"

// AddLeafActors: sorts the visible actors of one BSP leaf into the draw lists of the scene. The
// first loop takes the actors the level keeps per leaf, the second those added for this frame.
// LightActor is the light being drawn, or null for the pass that draws everything.
void AddLeafActors(FLevelRenderState *State, INT iLeaf, AActor *LightActor)
{
    bool bHeatVision = State->SceneNode->Viewport->Actor->RendMap == REN_Heat;
    INT iZone = State->SceneNode->ViewZone ? State->Model->Leaves(iLeaf).iZone : 0;
    State->LeafFlags[iLeaf] = 1;
    if (iZone == State->SceneNode->InvisibleZone)
        return;

    // FAKEMATCH: the original is a test the optimiser removes, not identified yet. It leaves no
    // code, yet it halves the block weights that decide which GSceneMem allocations are inlined.
    if (0)
        return;

    TArray<AActor *> &StaticActors = State->Level->LeafActors(iLeaf);
    for (INT i = 0; i < StaticActors.Num(); i++) {
        AActor *Actor = StaticActors(i);
        if (Actor->StaticFilterState == FS_Maybe)
            Actor->StaticFilterState = State->SceneNode->ShouldDrawActor(Actor) ? FS_Yes : FS_No;
        if (Actor->StaticFilterState != FS_Yes)
            continue;
        FDynamicActor *DynamicActor = Actor->GetActorRenderData();
        if (DynamicActor->VisibilityTag != GVisibilityTag &&
            (!Actor->bHideInNormalVision ||
             State->SceneNode->Viewport->Actor->RendMap == REN_Heat ||
             State->SceneNode->Viewport->Actor->RendMap == REN_EMF) &&
            ((State->Zones[iZone].FilterBox(DynamicActor->BoundingBox) &&
              FDynamicActor::CheckCullDistance(DynamicActor, State->SceneNode->Viewport,
                                               State->SceneNode->ViewOrigin)) ||
             State->SceneNode->Viewport->Precaching)) {
            if (DynamicActor->Actor->UsesLightBeam)
                State->LightBeamActors = new(GSceneMem)
                    TList<FDynamicActor *>(DynamicActor, State->LightBeamActors);

            if (State->SceneNode->Viewport->Actor->RendMap == REN_Heat &&
                DynamicActor->Actor->HeatOpacity < GOpaqueLimit) {
                State->FadedActors = new(GSceneMem)
                    TList<FDynamicActor *>(DynamicActor, State->FadedActors);
            } else if (LightActor) {
                if (CanActorReceiveLight(DynamicActor->Actor, LightActor)) {
                    if (Actor->IsBatchedStaticMesh() && Actor->StaticMesh &&
                        !Actor->StaticMesh->UseVertexColor &&
                        State->Level->Engine->UseStaticMeshBatching) {
                        AddStaticMeshBatches(&State->Batches, DynamicActor, State->SceneNode,
                                             State->RI);
                        State->StaticActors = new(GSceneMem)
                            TList<FDynamicActor *>(DynamicActor, State->StaticActors);
                    } else {
                        State->Actors = new(GSceneMem)
                            TList<FDynamicActor *>(DynamicActor, State->Actors);
                    }
                }
            } else if (State->SceneNode->Viewport->Actor->RendMap == REN_EMF) {
                if (DynamicActor->Actor->EMFOpacity < GOpaqueLimit)
                    State->FadedActors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->FadedActors);
                else
                    State->Actors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->Actors);
            } else if (DynamicActor->bTranslucent &&
                       State->SceneNode->Viewport->Actor->RendMap != REN_Heat) {
                if (Actor->GlassEffect &&
                    State->SceneNode->Viewport->Actor->RendMap == REN_DynLight) {
                    State->GlassActors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->GlassActors);
                } else if (!Actor->UsesLightBeam) {
                    TList<FTranslucentElement> **Link = &State->Translucent;
                    FLOAT Distance = (DynamicActor->BoundingSphere -
                                      FPlane(State->SceneNode->ViewOrigin, 0.f)).SizeSquared();
                    while (*Link) {
                        if (!(*Link)->Element.bIsBsp &&
                            ((*Link)->Element.DynamicActor->BoundingSphere -
                             FPlane(State->SceneNode->ViewOrigin, 0.f)).SizeSquared() > Distance) {
                            Link = &(*Link)->Next;
                        } else if ((*Link)->Element.bIsBsp) {
                            UModel *Model = State->Model;
                            INT iNode = (*Link)->Element.iNode;
                            const FPlane &Plane = Model->Nodes(iNode).Plane;
                            if (Plane.PlaneDot(State->SceneNode->ViewOrigin) *
                                    Plane.PlaneDot(DynamicActor->BoundingSphere) > 0.f)
                                Link = &(*Link)->Next;
                            else
                                break;
                        } else {
                            break;
                        }
                    }
                    FTranslucentElement Element(DynamicActor);
                    *Link = new(GSceneMem) TList<FTranslucentElement>(Element, *Link);
                }
            } else if (Actor->IsBatchedStaticMesh() && Actor->StaticMesh &&
                       !Actor->StaticMesh->UseVertexColor &&
                       !(State->LeafLights[iLeaf] && Actor->bUseDynamicLights) &&
                       !State->LeafProjectors[iLeaf] &&
                       State->Level->Engine->UseStaticMeshBatching &&
                       (!bHeatVision || Actor->HeatOpacity == 0.f)) {
                AddStaticMeshAndProjectorBatches(&State->Batches, DynamicActor, State->SceneNode,
                                                 State->RI);
            } else {
                State->Actors = new(GSceneMem)
                    TList<FDynamicActor *>(DynamicActor, State->Actors);
            }

            if (State->Client->unk_50 && DynamicActor->Actor->bCorona &&
                (FDistSquared(State->SceneNode->ViewOrigin, DynamicActor->Actor->Location) <
                     Square(DynamicActor->Actor->WorldLightRadius()) ||
                 DynamicActor->Actor->LightRadius == 0.f) &&
                State->Zones[iZone].FilterBox(FBox(DynamicActor->Actor->Location,
                                                   DynamicActor->Actor->Location)) &&
                FDynamicActor::CheckCullDistance(DynamicActor, State->SceneNode->Viewport,
                                                 State->SceneNode->ViewOrigin))
                GCoronaActors.AddItem(DynamicActor->Actor);
            DynamicActor->VisibilityTag = GVisibilityTag;
        }
    }

    for (TList<FDynamicActor *> *List = State->LeafActors[iLeaf]; List; List = List->Next) {
        FDynamicActor *DynamicActor = List->Element;
        if (DynamicActor->VisibilityTag != GVisibilityTag &&
            ((State->Zones[iZone].FilterBox(DynamicActor->BoundingBox) &&
              FDynamicActor::CheckCullDistance(DynamicActor, State->SceneNode->Viewport,
                                               State->SceneNode->ViewOrigin)) ||
             State->SceneNode->Viewport->Precaching) &&
            DynamicActor->Actor->DrawType != DT_AntiPortal) {
            if (DynamicActor->Actor->UsesLightBeam)
                State->LightBeamActors = new(GSceneMem)
                    TList<FDynamicActor *>(DynamicActor, State->LightBeamActors);

            if (State->SceneNode->Viewport->Actor->RendMap == REN_EMF) {
                if (DynamicActor->Actor->EMFOpacity < GOpaqueLimit) {
                    if (DynamicActor->Actor->EMFOpacity != 0.f)
                        State->FadedActors = new(GSceneMem)
                            TList<FDynamicActor *>(DynamicActor, State->FadedActors);
                } else {
                    State->Actors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->Actors);
                }
            } else if (State->SceneNode->Viewport->Actor->RendMap == REN_Heat &&
                       DynamicActor->Actor->HeatOpacity < GOpaqueLimit) {
                if (DynamicActor->Actor->HeatOpacity != 0.f)
                    State->FadedActors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->FadedActors);
            } else if (LightActor) {
                if (CanActorReceiveLight(DynamicActor->Actor, LightActor))
                    State->Actors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->Actors);
            } else if (DynamicActor->bTranslucent &&
                       State->SceneNode->Viewport->Actor->RendMap != REN_Heat) {
                if (DynamicActor->Actor->GlassEffect &&
                    State->SceneNode->Viewport->Actor->RendMap == REN_DynLight) {
                    State->GlassActors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->GlassActors);
                } else {
                    TList<FTranslucentElement> **Link = &State->Translucent;
                    FLOAT Distance =
                        (DynamicActor->BoundingSphere - State->SceneNode->ViewOrigin).SizeSquared();
                    while (*Link) {
                        if (!(*Link)->Element.bIsBsp &&
                            ((*Link)->Element.DynamicActor->BoundingSphere -
                             State->SceneNode->ViewOrigin).SizeSquared() > Distance) {
                            Link = &(*Link)->Next;
                        } else if ((*Link)->Element.bIsBsp) {
                            UModel *Model = State->Model;
                            const FPlane &Plane = Model->Nodes((*Link)->Element.iNode).Plane;
                            if (Plane.PlaneDot(State->SceneNode->ViewOrigin) *
                                    Plane.PlaneDot(DynamicActor->BoundingSphere) > 0.f)
                                Link = &(*Link)->Next;
                            else
                                break;
                        } else {
                            break;
                        }
                    }
                    FTranslucentElement Element(DynamicActor);
                    *Link = new(GSceneMem) TList<FTranslucentElement>(Element, *Link);
                    if (DynamicActor->unk_c0) {
                        State->AdditionalActors = new(GSceneMem)
                            TList<FDynamicActor *>(DynamicActor, State->AdditionalActors);
                        DynamicActor->unk_c4 = 1;
                    } else {
                        DynamicActor->unk_c4 = 0;
                    }
                }
            } else {
                State->Actors = new(GSceneMem)
                    TList<FDynamicActor *>(DynamicActor, State->Actors);
            }

            if (State->Client->unk_50 && DynamicActor->Actor->bCorona &&
                (FDistSquared(State->SceneNode->ViewOrigin, DynamicActor->Actor->Location) <
                     Square(DynamicActor->Actor->WorldLightRadius()) ||
                 DynamicActor->Actor->LightRadius == 0.f) &&
                State->Zones[iZone].FilterBox(FBox(DynamicActor->Actor->Location,
                                                   DynamicActor->Actor->Location)) &&
                FDynamicActor::CheckCullDistance(DynamicActor, State->SceneNode->Viewport,
                                                 State->SceneNode->ViewOrigin))
                GCoronaActors.AddItem(DynamicActor->Actor);
            DynamicActor->VisibilityTag = GVisibilityTag;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LeafActors(FLevelRenderState *State, INT iLeaf, AActor *LightActor)
{
    AddLeafActors(State, iLeaf, LightActor);
    AddLeafActors(State, iLeaf + 1, LightActor);
}
