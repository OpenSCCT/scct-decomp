// spot_shadow_scene.cpp -- draws the shadow map scene of one spot light
#include "spot_shadow_scene.h"

// DrawShadowBuffer. The name is invented. A static light keeps the leaves, zones and BSP
// nodes that its first pass reached. Later frames draw only what those hold.
FLevelSceneNode *DrawShadowBuffer(FLevelRenderState *State, AActor *LightActor, INT ShadowSlot)
{
    FRenderInterface *RI = State->RI;
    FLevelSceneNode *ViewScene = State->SceneNode;
    FSpotShadowSceneNode *ShadowScene = new(GSceneMem)
        FSpotShadowSceneNode(ViewScene->Viewport, ViewScene->RenderTarget, LightActor, ViewScene,
                             RI->bInverseDepthTest);
    RI->Slot70();

    FSpotShadowLight *Light = (FSpotShadowLight *)LightActor->LightRenderData;
    if (LightActor->bDynamicLight) {
        // The torch of a pawn casts no shadow of the pawn itself.
        UBOOL bIgnored = 0;
        if (LightActor->bTorchLightHack && LightActor->Instigator &&
            LightActor->Instigator->bIgnoreOwnEchelonLights) {
            bIgnored = LightActor->Instigator->bIgnoreDynamicEchelonLighting;
            LightActor->Instigator->bIgnoreDynamicEchelonLighting = 1;
        }
        ShadowScene->Render(RI, 0);
        Light->bStaticShadowCached = 0;
        if (LightActor->bTorchLightHack && LightActor->Instigator &&
            LightActor->Instigator->bIgnoreOwnEchelonLights)
            LightActor->Instigator->bIgnoreDynamicEchelonLighting = bIgnored;
    } else if (!Light->bStaticShadowCached) {
        // The first pass walks the level and keeps what the light reached.
        ShadowScene->Render(RI, 0);

        INT Count = 0;
        INT i;
        for (i = 0; i < State->Model->Leaves.Num(); i++)
            if (ShadowScene->RenderState->LeafFlags[i])
                Count++;
        Light->StaticLeaves.FArray::Empty(sizeof(INT), Count);
        i = 0;
        while (i < State->Model->Leaves.Num()) {
            if (ShadowScene->RenderState->LeafFlags[i])
                Light->StaticLeaves.AddItem(i);
            i++;
        }

        if (Light->Actor->bAffectOwnZoneOnly) {
            Light->StaticZones.FArray::Empty(sizeof(INT), 1);
            Light->StaticZones.AddItem(Light->Actor->Region.ZoneNumber);
        } else {
            Count = 0;
            TList<INT> *Zone;
            Zone = ShadowScene->RenderState->VisibleZones;
            while (Zone) {
                Count++;
                Zone = Zone->Next;
            }
            Light->StaticZones.FArray::Empty(sizeof(INT), Count);
            Zone = ShadowScene->RenderState->VisibleZones;
            while (Zone) {
                Light->StaticZones.AddItem(Zone->Element);
                Zone = Zone->Next;
            }
        }

        Count = 0;
        TList<INT> *Section;
        Section = ShadowScene->RenderState->SectionList;
        while (Section) {
            FBspDrawList *DrawList = ShadowScene->RenderState->SectionDrawLists[Section->Element];
            i = 0;
            while (i < DrawList->NumNodes) {
                Count++;
                i++;
            }
            Section = Section->Next;
        }
        Light->StaticNodes.FArray::Empty(sizeof(INT), Count);
        for (Section = ShadowScene->RenderState->SectionList; Section; Section = Section->Next) {
            FBspDrawList *DrawList = ShadowScene->RenderState->SectionDrawLists[Section->Element];
            for (i = 0; i < DrawList->NumNodes; i++)
                Light->StaticNodes.AddItem(DrawList->Nodes[i]);
        }
        Light->bStaticShadowCached = 1;
    } else {
        if (++GVisibilityTag == 0) {
            ULevel *Level = State->Level;
            INT Num = Level->Actors.Num();
            GVisibilityTag = 1;
            for (INT i = 0; i < Num; i++, Num = Level->Actors.Num())
                if (Level->Actors(i) && Level->Actors(i)->ActorRenderData)
                    Level->Actors(i)->ActorRenderData->VisibilityTag = 0;
        }

        FLevelRenderState *ShadowState = new(GSceneMem) FLevelRenderState;
        ShadowScene->RenderState = ShadowState;
        ShadowState->SceneNode = ShadowScene;
        ShadowState->RI = State->RI;
        ShadowState->Level = State->Level;
        ShadowState->Model = State->Model;
        ShadowState->Actors = 0;
        ShadowState->RegularActors = (TList<FDynamicActor *> *)-1;
        ShadowState->LightFriendlyActors = (TList<FDynamicActor *> *)-1;
        ShadowState->StaticActors = 0;
        ShadowState->SectionList = 0;
        ShadowState->Translucent = 0;
        ShadowState->GlassActors = 0;

        RI->PushState();
        INT SavedRendMap = ShadowScene->Viewport->Actor->RendMap;
        ShadowScene->Viewport->Actor->RendMap = REN_23;
        RI->SetTransform(1, ShadowScene->WorldToCamera);
        RI->SetTransform(2, ShadowScene->CameraToScreen);
        RI->SetCullMode(ShadowScene->Determinant < 0.0f);
        State->SceneNode = ShadowScene;
        RI->SetTransform(0, GIdentityMatrix);

        INT i;
        ShadowState->SectionDrawLists =
            NewZeroed<FPassBspDrawList *>(GSceneMem, ShadowState->Model->Sections.Num());
        i = 0;
        while (i < Light->StaticNodes.Num()) {
            const FBspNode &Node = ShadowState->Model->Nodes(Light->StaticNodes(i));
            if (!ShadowState->SectionDrawLists[Node.iSection]) {
                ShadowState->SectionDrawLists[Node.iSection] =
                    new(GSceneMem) FPassBspDrawList(ShadowState->Model, Node.iSection);
                ShadowState->SectionList =
                    new(GSceneMem) TList<INT>(Node.iSection, ShadowState->SectionList);
            }
            ShadowState->SectionDrawLists[Node.iSection]->AddNode(Light->StaticNodes(i));
            i++;
        }
        TList<INT> *Section = ShadowState->SectionList;
        while (Section) {
            ShadowState->SectionDrawLists[Section->Element]->Render(ShadowScene, RI, 1);
            Section = Section->Next;
        }

        ShadowState->Batches.Init(State->Level);
        for (INT Leaf = 0; Leaf < Light->StaticLeaves.Num(); Leaf++) {
            TArray<AActor *> &Actors = State->Level->LeafStaticActors(Light->StaticLeaves(Leaf));
            for (INT j = 0; j < Actors.Num(); j++) {
                AActor *Actor = Actors(j);
                if (Actor->StaticFilterState == FS_Maybe)
                    Actor->StaticFilterState =
                        State->SceneNode->ShouldDrawActor(Actor) ? FS_Yes : FS_No;
                if (Actor->StaticFilterState == FS_Yes) {
                    FDynamicActor *DynamicActor = Actor->GetActorRenderData();
                    if (DynamicActor->VisibilityTag != GVisibilityTag) {
                        if (!Actor->bHideInNormalVision &&
                            CanActorReceiveLight(Actor, LightActor) &&
                            Light->Frustum.SphereCheck(DynamicActor->BoundingSphere)) {
                            if (Actor->DrawType == DT_StaticMesh && Actor->bStatic &&
                                !Actor->Projectors.Num() && Actor->StaticMesh &&
                                !Actor->StaticMesh->unk_148 && State->Level->Engine->unk_a4_b1) {
                                AddStaticMeshBatch(DynamicActor, &ShadowState->Batches,
                                                   ShadowScene, State->RI);
                                ShadowState->StaticActors = new(GSceneMem) TList<FDynamicActor *>(
                                    DynamicActor, ShadowState->StaticActors);
                            } else {
                                ShadowState->Actors = new(GSceneMem)
                                    TList<FDynamicActor *>(DynamicActor, ShadowState->Actors);
                                State->DrawActor(DynamicActor, 0, 0);
                            }
                        }
                        DynamicActor->VisibilityTag = GVisibilityTag;
                    }
                }
            }
            for (TList<FDynamicActor *> *Node = State->LeafActors[Light->StaticLeaves(Leaf)]; Node;
                 Node = Node->Next) {
                FDynamicActor *DynamicActor = Node->Element;
                if (DynamicActor->VisibilityTag != GVisibilityTag &&
                    CanActorReceiveLight(DynamicActor->Actor, LightActor) &&
                    Light->Frustum.SphereCheck(DynamicActor->BoundingSphere)) {
                    ShadowState->Actors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, ShadowState->Actors);
                    State->DrawActor(DynamicActor, 0, 0);
                    DynamicActor->VisibilityTag = GVisibilityTag;
                }
            }
        }

        if (!ViewScene->Viewport->Actor->bBehindView && ViewScene->Viewport->Actor->Pawn) {
            FDynamicActor *DynamicActor = ViewScene->Viewport->Actor->Pawn->GetActorRenderData();
            if (Light->Frustum.SphereCheck(DynamicActor->BoundingSphere)) {
                ShadowState->Actors = new(GSceneMem)
                    TList<FDynamicActor *>(DynamicActor, ShadowState->Actors);
                State->DrawActor(DynamicActor, 0, 0);
            }
        }

        if (!ViewScene->ViewZone) {
            for (TList<FDynamicActor *> *Node = State->VisibleActors; Node; Node = Node->Next) {
                FDynamicActor *DynamicActor = Node->Element;
                if (CanActorReceiveLight(DynamicActor->Actor, LightActor) &&
                    Light->Frustum.SphereCheck(DynamicActor->BoundingSphere)) {
                    ShadowState->Actors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, ShadowState->Actors);
                    State->DrawActor(DynamicActor, 0, 0);
                }
            }
        }

        ShadowState->Batches.Render(ShadowScene, RI);
        State->SceneNode = ViewScene;
        ShadowScene->Viewport->Actor->RendMap = SavedRendMap;
        RI->PopState();
    }
    RI->SetRenderPass(0);
    RI->Slot78();
    return ShadowScene;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_DrawShadowBuffer(FLevelRenderState *State, AActor *LightActor, INT ShadowSlot)
{
    Escape(DrawShadowBuffer(State, LightActor, ShadowSlot));
    Escape(DrawShadowBuffer(State, LightActor + 1, ShadowSlot + 1));
}
