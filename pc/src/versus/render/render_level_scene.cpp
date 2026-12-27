// render_level_scene.cpp -- draws a level through one scene node (Versus)
#include "render_level_scene.h"

enum { MAX_SCENE_LIGHTS = 256, MAX_SCENE_PROJECTORS = 256 };

// One pending node of the BSP walk. The light and projector arrays follow it in memory.
struct FBspTraversal {
    FBspTraversal *Next;
    INT iNode;
    UBOOL Outside;
    INT iBack;
    UBOOL BackOutside;
    INT iBackLeaf;
    INT Pass;
    FProjectorRenderInfo **Projectors;
    FDynamicLight **Lights;
    INT NumLights;
    INT NumProjectors;
};

__forceinline FBspTraversal *NewTraversal(FDynamicLight **Lights, INT NumLights,
                                          FProjectorRenderInfo **Projectors, INT NumProjectors)
{
    FBspTraversal *Result = (FBspTraversal *)GSceneMem.PushBytes(
        sizeof(FBspTraversal) + (NumProjectors + NumLights) * sizeof(void *), 8);
    FDynamicLight **ResultLights = (FDynamicLight **)(Result + 1);
    Result->Lights = ResultLights;
    Result->NumLights = NumLights;
    Result->Projectors = (FProjectorRenderInfo **)(ResultLights + NumLights);
    Result->NumProjectors = NumProjectors;
    appMemcpy(ResultLights, Lights, NumLights * sizeof(FDynamicLight *));
    appMemcpy(Result->Projectors, Projectors, NumProjectors * sizeof(FProjectorRenderInfo *));
    return Result;
}

inline bool IsHeatSource(const AActor *Actor)
{
    return Actor->HeatRadius != 0.f && Actor->HeatIntensity != 0.f;
}

inline bool IsAntiPortal(const AActor *Actor)
{
    return Actor->DrawType == DT_AntiPortal && Actor->AntiPortal;
}

inline bool IsSpotShadow(const AActor *Actor)
{
    return Actor->LightEffect == LE_ESpotShadow;
}

inline UBOOL IsSameSide(const FPlane &Plane, const FVector &A, const FVector &B)
{
    return Plane.PlaneDot(A) * Plane.PlaneDot(B) > 0.f;
}

// RenderLevelScene
void RenderLevelScene(FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    ULevel *Level = SceneNode->Level;
    UModel *Model = SceneNode->Model;
    AActor *LightActor = SceneNode->Viewport->Actor->RendMap == REN_23 && SceneNode->ViewActor &&
            SceneNode->ViewActor->LightEffect == LE_ESpotShadow
        ? SceneNode->ViewActor
        : 0;

    StartTimer(GTimerSetup);
    FLevelRenderState *State = new(GSceneMem) FLevelRenderState;
    SceneNode->RenderState = State;
    State->SceneNode = SceneNode;
    State->RI = RI;
    State->Level = Level;
    State->Model = Model;
    State->unk_10 = SceneNode->Viewport->unk_18;

    if (++GVisibilityTag == 0) {
        GVisibilityTag = 1;
        for (INT i = 0; i < Level->Actors.Num(); i++) {
            AActor *Actor = Level->Actors(i);
            if (Actor && Actor->ActorRenderData)
                Actor->ActorRenderData->VisibilityTag = 0;
        }
    }

    if (!SceneNode->Parent && SceneNode->Viewport->Actor->RendMap != REN_23) {
        unk_10ca777c = 0;
        appMemzero(unk_10ca766c, sizeof(unk_10ca766c));
    }

    APlayerController *Actor = SceneNode->Viewport->Actor;
    if (Actor->UseFixedVisibility)
        RI->SetTransform(1, Actor->RenderWorldToCamera);
    else
        RI->SetTransform(1, SceneNode->WorldToCamera);
    RI->SetTransform(2, SceneNode->CameraToScreen);
    RI->SetCullMode(SceneNode->Determinant < 0.f);

    FDynamicLight *Lights[MAX_SCENE_LIGHTS];
    FProjectorRenderInfo *Projectors[MAX_SCENE_PROJECTORS];
    INT NumLights = 0;
    INT NumProjectors = 0;

    if (!GRenderState) {
        State->VisibleActors = 0;
        State->LeafActors = NewZeroed<TList<FDynamicActor *> *>(GSceneMem, Model->Leaves.Num());
        State->LightActors = 0;

        UViewport *Viewport = SceneNode->Viewport;
        UBOOL bDynamicLighting = Viewport->Actor && Viewport->Actor->RendMap == REN_DynLight;
        for (INT i = SceneNode->Viewport->Actor->RendMap == REN_Heat
                 ? 2
                 : Level->iFirstDynamicActor;
             i < Level->Actors.Num(); i++) {
            AActor *Actor = Level->Actors(i);
            if (Actor) {
                if (GIsSSE)
                    _mm_prefetch((const char *)&Actor->LightBrightness, 0);
                if (SceneNode->ShouldDrawActor(Actor) && !Actor->bStatic) {
                    FDynamicActor *DynamicActor = Actor->GetActorRenderData();
                    bool bValid = true;
                    if (DynamicActor->BoundingBox.Min.X - DynamicActor->BoundingBox.Max.X == 1.f)
                        bValid = false;
                    if ((!Actor->bHideInNormalVision ||
                         State->SceneNode->Viewport->Actor->RendMap == REN_Heat ||
                         State->SceneNode->Viewport->Actor->RendMap == REN_EMF) && bValid) {
                        if (SceneNode->ViewZone && Actor->Leaves.Num()) {
                            for (INT j = 0; j < Actor->Leaves.Num(); j++)
                                State->LeafActors[Actor->Leaves(j)] = new(GSceneMem)
                                    TList<FDynamicActor *>(DynamicActor,
                                                           State->LeafActors[Actor->Leaves(j)]);
                        } else if (!SceneNode->ViewZone) {
                            State->VisibleActors = new(GSceneMem)
                                TList<FDynamicActor *>(DynamicActor, State->VisibleActors);
                        }
                    }
                }
                if ((!SceneNode->Parent || SceneNode->Viewport->Actor->RendMap == REN_23) &&
                    NumLights < MAX_SCENE_LIGHTS &&
                    (SceneNode->Viewport->Actor->RendMap == REN_DynLight ||
                     SceneNode->Viewport->Actor->RendMap == REN_Heat) &&
                    Actor->LightType) {
                    UBOOL bSpotShadow = IsSpotShadow(Actor);
                    UBOOL bHeatSource = IsHeatSource(Actor);
                    FDynamicLight *Light = Actor->GetLightRenderData();
                    if (!SceneNode->Parent &&
                        (Actor->bDynamicLight || Light->Dynamic || Light->Changed ||
                         Actor->bLightChanged || Actor->bDeleteMe))
                        Light->Update();
                    if (SceneNode->Viewport->Actor->RendMap == REN_Heat && bHeatSource)
                        Lights[NumLights++] = Light;
                    if (Actor->LightBrightness != 0.f &&
                        (bSpotShadow || Light->Dynamic || Light->Changed)) {
                        Lights[NumLights++] = Light;
                        if (bSpotShadow) {
                            static_cast<FSpotShadowLight *>(Light)->SetupMatrices(SceneNode);
                            State->LightActors = new(GSceneMem)
                                TList<AActor *>(Light->Actor, State->LightActors);
                        }
                    }
                }
            }
        }

        if (!SceneNode->Parent && SceneNode->Viewport->Actor->RendMap != REN_23) {
            if (!SceneNode->Viewport->Actor->bBehindView && SceneNode->Viewport->Actor->Pawn)
                SceneNode->Viewport->Actor->Pawn->Invalidate();
        }

        if (SceneNode->Viewport->Actor->RendMap != REN_23) {
            INT i;
            for (i = 0; i < Level->StaticProjectors.Num(); i++) {
                FProjectorRenderInfo *Info = Level->StaticProjectors(i);
                if (!Info->Render(Level->GetLevelInfo()->TimeSeconds)) {
                    Level->StaticProjectors(i--) =
                        Level->StaticProjectors(Level->StaticProjectors.Num() - 1);
                    Level->StaticProjectors.Remove(Level->StaticProjectors.Num() - 1);
                } else if (SceneNode->ShouldDrawProjector(Info->Projector)) {
                    Projectors[NumProjectors++] = Info;
                    if (NumProjectors == MAX_SCENE_PROJECTORS)
                        break;
                }
            }
            for (i = 0; i < Level->FadingProjectors.Num(); i++) {
                FProjectorRenderInfo *Info = Level->FadingProjectors(i);
                if (!Info->Render(Level->GetLevelInfo()->TimeSeconds)) {
                    if (!Info->Projector)
                        for (INT j = 0; j < Level->DynamicProjectors.Num(); j++)
                            if (Level->DynamicProjectors(j) == Info) {
                                INT Last = Level->DynamicProjectors.Num() - 1;
                                Level->DynamicProjectors(j) = Level->DynamicProjectors(Last);
                                Level->DynamicProjectors.Remove(Last);
                                break;
                            }
                    Info->Detach(Level, 1, 0);
                    Level->FadingProjectors(i--) =
                        Level->FadingProjectors(Level->FadingProjectors.Num() - 1);
                    Level->FadingProjectors.Remove(Level->FadingProjectors.Num() - 1);
                }
            }
        }

        if (!SceneNode->Parent && bDynamicLighting) {
            for (INT i = 0; i < Model->DynamicLightMaps.Num(); i++) {
                FLightMap &LightMap = Model->LightMaps(Model->DynamicLightMaps(i));
                LightMap.DynamicLights.Empty();
                LightMap.Revision++;
                Model->LightMapTextures(LightMap.iTexture).Revision++;
            }
            Model->DynamicLightMaps.Empty();
        }

        GRenderState = State;
        GSceneLights = Lights;
        GSceneProjectors = Projectors;
        GNumSceneLights = NumLights;
        GNumSceneProjectors = NumProjectors;
    } else {
        State->LeafActors = GRenderState->LeafActors;
        State->VisibleActors = GRenderState->VisibleActors;
        appMemcpy(Lights, GSceneLights, GNumSceneLights * sizeof(FDynamicLight *));
        appMemcpy(Projectors, GSceneProjectors,
                  GNumSceneProjectors * sizeof(FProjectorRenderInfo *));
        NumLights = GNumSceneLights;
        NumProjectors = GNumSceneProjectors;
        State->LightActors = GRenderState->LightActors;
    }

    State->SurfLights = NewZeroed<DWORD>(GSceneMem, Model->Surfs.Num());
    State->LeafFlags = NewZeroed<DWORD>(GSceneMem, Model->Leaves.Num());
    State->LightBeamActors = 0;
    State->FadedActors = 0;
    State->LeafLights = NewZeroed<FDynamicLight **>(GSceneMem, Model->Leaves.Num());
    State->LeafProjectors = NewZeroed<FProjectorRenderInfo **>(GSceneMem, Model->Leaves.Num());
    State->SurfBits = NewZeroed<BYTE>(GSceneMem, (Model->Surfs.Num() + 7) / 8);
    State->Translucent = 0;
    State->PostActors = 0;
    State->Actors = 0;
    State->RegularActors = 0;
    State->LightFriendlyActors = 0;
    State->GlassActors = 0;
    State->AdditionalActors = 0;
    State->StaticActors = 0;
    State->Batches.Level = Level;
    State->Batches.unk_04 = New<DWORD>(GSceneMem, Level->NumStaticMeshBatches);
    State->Batches.unk_08 = NewZeroed<DWORD>(GSceneMem, Level->NumStaticMeshBatches);
    State->Batches.unk_0c = New<DWORD>(GSceneMem, Level->NumStaticMeshBatches);
    State->Batches.unk_10 = 0;

    TList<FProjectorRenderBatch *> *SavedProjectors = GProjectorList;
    GProjectorList = 0;

    State->SectionDrawLists = NewZeroed<DWORD>(GSceneMem, Model->Sections.Num());
    State->SectionLightLists =
        NewZeroed<TList<FDynamicLight *> *>(GSceneMem, Model->Sections.Num());
    State->SectionList = 0;
    State->StencilDrawLists = 0;
    State->StencilMask = 0;
    State->SceneDrawLists = 0;

    if (SceneNode->Viewport->Precaching) {
        State->VisibleZones = 0;
        INT i;
        for (i = 1; i < Model->Zones.Num(); i++)
            State->VisibleZones = new(GSceneMem) TList<INT>(i, State->VisibleZones);
        State->ZoneMask = ((QWORD)1 << Model->Zones.Num()) - 1;
        for (i = 0; i < Model->Zones.Num(); i++)
            State->Zones[i].Portals = new(GSceneMem)
                TList<FConvexVolume *>(new(GSceneMem) FConvexVolume, 0);
    } else {
        State->Zones[SceneNode->ViewZone].Portals = new(GSceneMem)
            TList<FConvexVolume *>(new(GSceneMem) FConvexVolume(SceneNode->GetViewVolume()), 0);
        State->VisibleZones = new(GSceneMem) TList<INT>(SceneNode->ViewZone, 0);
        State->ZoneMask = (QWORD)1 << SceneNode->ViewZone;
    }
    AddAntiPortals(State, SceneNode->ViewZone);

    if (!SceneNode->Parent && !SceneNode->ViewZone)
        RI->Clear(1, FColor(0, 0, 0, 0), 0, 0.f, 0, 0);

    AZoneInfo *ViewZoneActor = SceneNode->Level->GetZoneActor(SceneNode->ViewZone);
    if (!SceneNode->Parent && ViewZoneActor->bClearToFogColor && ViewZoneActor->bDistanceFog &&
        State->SceneNode->Viewport->Actor->RendMap != REN_Heat &&
        State->SceneNode->Viewport->Actor->RendMap != REN_EMF)
        RI->Clear(1, ViewZoneActor->DistanceFogColor, 0, 0.f, 0, 0);

    FBspTraversal *Stack = 0;
    StopTimer(GTimerSetup);
    StartTimer(GTimerWalk);
    if (Model->Nodes.Num()) {
        FBspTraversal *Root = NewTraversal(Lights, NumLights, Projectors, NumProjectors);
        Root->Pass = 0;
        Root->iNode = 0;
        Root->Outside = Model->RootOutside;
        Root->Next = 0;
        Stack = Root;
    }

    if (State->SceneNode->Viewport->Actor->RendMap != REN_Heat &&
        State->SceneNode->Viewport->Actor->RendMap != REN_EMF) {
        for (TList<FDynamicActor *> *List = State->VisibleActors; List; List = List->Next) {
            FDynamicActor *DynamicActor = List->Element;
            if (IsAntiPortal(DynamicActor->Actor) &&
                State->Zones[0].FilterBox(DynamicActor->BoundingBox) &&
                FDynamicActor::CheckCullDistance(DynamicActor, State->SceneNode->Viewport,
                                                 State->SceneNode->ViewOrigin)) {
                FConvexVolume *Volume = BuildAntiPortalVolume(State->SceneNode->ViewOrigin,
                                                              DynamicActor);
                State->Zones[0].AntiPortals = new(GSceneMem)
                    TList<FConvexVolume *>(Volume, State->Zones[0].AntiPortals);
            }
        }
    }

    while (Stack) {
        INT iNode = Stack->iNode;
        FBspNode *Node = &Model->Nodes(iNode);
        if (Stack->Pass == 0) {
            if (SceneNode->ViewZone && !(Node->ZoneMask & State->ZoneMask)) {
                Stack = Stack->Next;
                continue;
            }
            if (Node->iRenderBound != INDEX_NONE) {
                const FBox &Box = Model->Bounds(Node->iRenderBound);
                UBOOL bVisible = 0;
                if (SceneNode->ViewZone) {
                    for (TList<INT> *Zone = State->VisibleZones; Zone; Zone = Zone->Next)
                        if ((((QWORD)1 << Zone->Element) & Node->ZoneMask) &&
                            State->Zones[Zone->Element].FilterBox(Box)) {
                            bVisible = 1;
                            break;
                        }
                } else {
                    bVisible = State->Zones[0].FilterBox(Box);
                }
                if (!bVisible) {
                    Stack = Stack->Next;
                    continue;
                }
            }

            FDynamicLight *ChildLights[2][MAX_SCENE_LIGHTS];
            FProjectorRenderInfo *ChildProjectors[2][MAX_SCENE_PROJECTORS];
            INT NumChildLights[2] = { 0, 0 };
            for (INT i = 0; i < Stack->NumLights; i++) {
                FDynamicLight *Light = Stack->Lights[i];
                BYTE LightEffect = Light->Actor->LightEffect;
                if (LightEffect == LE_Sunlight) {
                    check(NumChildLights[1] < MaxNbLights);
                    ChildLights[1][NumChildLights[1]++] = Light;
                    check(NumChildLights[0] < MaxNbLights);
                    ChildLights[0][NumChildLights[0]++] = Light;
                } else {
                    FLOAT Distance = Node->Plane.PlaneDot(Light->Position);
                    FLOAT Radius = SceneNode->Viewport->Actor->RendMap == REN_Heat &&
                            IsHeatSource(Light->Actor)
                        ? Light->Actor->HeatRadius
                        : LightEffect == LE_ESpotShadow
                        ? static_cast<FSpotShadowLight *>(Light)->Radius
                        : Light->Radius;
                    if (Distance > -Radius) {
                        check(NumChildLights[1] < MaxNbLights);
                        ChildLights[1][NumChildLights[1]++] = Light;
                    }
                    if (Distance < Radius) {
                        check(NumChildLights[0] < MaxNbLights);
                        ChildLights[0][NumChildLights[0]++] = Light;
                    }
                }
            }

            INT NumChildProjectors[2] = { 0, 0 };
            for (INT j = 0; j < Stack->NumProjectors; j++) {
                FProjectorRenderInfo *Info = Stack->Projectors[j];
                FLOAT PushOut = FBoxPushOut(Node->Plane, Info->Extents);
                FLOAT Distance = Node->Plane.PlaneDot(Info->Center);
                if (Distance > -PushOut) {
                    check(NumChildProjectors[0] < MaxNbProjectors);
                    ChildProjectors[1][NumChildProjectors[1]++] = Info;
                }
                if (Distance < PushOut) {
                    check(NumChildProjectors[0] < MaxNbProjectors);
                    ChildProjectors[0][NumChildProjectors[0]++] = Info;
                }
            }

            INT Front = Node->Plane.PlaneDot(SceneNode->ViewOrigin) > 0.f;
            Stack->Pass = 1;
            Stack->iBack = Node->iChild[1 - Front];
            Stack->BackOutside = Node->ChildOutside(1 - Front, Stack->Outside);
            Stack->iBackLeaf = Node->iLeaf[1 - Front];
            appMemcpy(Stack->Lights, ChildLights[1 - Front],
                      NumChildLights[1 - Front] * sizeof(FDynamicLight *));
            Stack->NumLights = NumChildLights[1 - Front];
            appMemcpy(Stack->Projectors, ChildProjectors[1 - Front],
                      NumChildProjectors[1 - Front] * sizeof(FProjectorRenderInfo *));
            Stack->NumProjectors = NumChildProjectors[1 - Front];

            if (Node->iChild[Front] != INDEX_NONE) {
                FBspTraversal *Child = (FBspTraversal *)GSceneMem.PushBytes(
                    sizeof(FBspTraversal) +
                        (NumChildProjectors[Front] + NumChildLights[Front]) * sizeof(void *), 8);
                Child->Lights = (FDynamicLight **)(Child + 1);
                Child->Projectors =
                    (FProjectorRenderInfo **)(Child->Lights + NumChildLights[Front]);
                Child->NumLights = NumChildLights[Front];
                Child->NumProjectors = NumChildProjectors[Front];
                appMemcpy(Child->Lights, ChildLights[Front], NumChildLights[Front] << 2);
                appMemcpy(Child->Projectors, ChildProjectors[Front],
                          NumChildProjectors[Front] * sizeof(void *));
                Child->iNode = Node->iChild[Front];
                Child->Outside = Node->ChildOutside(Front, Stack->Outside);
                Child->Next = Stack;
                Child->Pass = 0;
                Stack = Child;
            } else if (Node->iLeaf[Front] != INDEX_NONE) {
                if (NumChildLights[Front]) {
                    ChildLights[Front][NumChildLights[Front]] = 0;
                    State->LeafLights[Node->iLeaf[Front]] =
                        New<FDynamicLight *>(GSceneMem, NumChildLights[Front] + 1);
                    appMemcpy(State->LeafLights[Node->iLeaf[Front]], ChildLights[Front],
                              (NumChildLights[Front] + 1) << 2);
                }
                if (NumChildProjectors[Front]) {
                    ChildProjectors[Front][NumChildProjectors[Front]] = 0;
                    State->LeafProjectors[Node->iLeaf[Front]] =
                        New<FProjectorRenderInfo *>(GSceneMem, NumChildProjectors[Front] + 1);
                    appMemcpy(State->LeafProjectors[Node->iLeaf[Front]], ChildProjectors[Front],
                              (NumChildProjectors[Front] + 1) * sizeof(FProjectorRenderInfo *));
                }
                AddLeafActors(State, Node->iLeaf[Front], LightActor);
            }
        } else {
            FilterBspNodes(State, Stack->iNode, Stack->Lights, Stack->NumLights, Stack->Projectors,
                        Stack->NumProjectors);
            if (Stack->iBack != INDEX_NONE) {
                Stack->iNode = Stack->iBack;
                Stack->Outside = Stack->BackOutside;
                Stack->Pass = 0;
            } else {
                if (Stack->iBackLeaf != INDEX_NONE) {
                    if (Stack->NumLights) {
                        State->LeafLights[Stack->iBackLeaf] =
                            New<FDynamicLight *>(GSceneMem, Stack->NumLights + 1);
                        appMemcpy(State->LeafLights[Stack->iBackLeaf], Stack->Lights,
                                  Stack->NumLights * sizeof(FDynamicLight *));
                        State->LeafLights[Stack->iBackLeaf][Stack->NumLights] = 0;
                    }
                    if (Stack->NumProjectors) {
                        State->LeafProjectors[Stack->iBackLeaf] =
                            New<FProjectorRenderInfo *>(GSceneMem, Stack->NumProjectors + 1);
                        appMemcpy(State->LeafProjectors[Stack->iBackLeaf], Stack->Projectors,
                                  Stack->NumProjectors * sizeof(FProjectorRenderInfo *));
                        State->LeafProjectors[Stack->iBackLeaf][Stack->NumProjectors] = 0;
                    }
                    AddLeafActors(State, Stack->iBackLeaf, LightActor);
                }
                Stack = Stack->Next;
            }
        }
    }

    for (TList<FDynamicActor *> *ActorList = State->VisibleActors; ActorList;
         ActorList = ActorList->Next) {
        FDynamicActor *DynamicActor = ActorList->Element;
        if (!IsAntiPortal(DynamicActor->Actor) &&
            State->Zones[0].FilterBox(DynamicActor->BoundingBox) &&
            FDynamicActor::CheckCullDistance(DynamicActor, State->SceneNode->Viewport,
                                             State->SceneNode->ViewOrigin)) {
            if (DynamicActor->Actor->UsesLightBeam)
                State->LightBeamActors = new(GSceneMem)
                    TList<FDynamicActor *>(DynamicActor, State->LightBeamActors);
            if (State->SceneNode->Viewport->Actor->RendMap == REN_EMF) {
                if (DynamicActor->Actor->EMFOpacity < 0.99f) {
                    if (DynamicActor->Actor->EMFOpacity != 0.f)
                        State->FadedActors = new(GSceneMem)
                            TList<FDynamicActor *>(DynamicActor, State->FadedActors);
                } else {
                    State->Actors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->Actors);
                }
            } else if (SceneNode->Viewport->Actor->RendMap == REN_Heat &&
                       DynamicActor->Actor->HeatOpacity < 0.99f) {
                if (DynamicActor->Actor->HeatOpacity != 0.f)
                    State->FadedActors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->FadedActors);
            } else if (DynamicActor->bTranslucent &&
                       State->SceneNode->Viewport->Actor->RendMap != REN_Heat) {
                if (DynamicActor->Actor->GlassEffect &&
                    State->SceneNode->Viewport->Actor->RendMap == REN_DynLight) {
                    State->GlassActors = new(GSceneMem)
                        TList<FDynamicActor *>(DynamicActor, State->GlassActors);
                } else if (!DynamicActor->Actor->UsesLightBeam) {
                    TList<FTranslucentElement> **Link = &State->Translucent;
                    FLOAT Distance = ((const FVector &)DynamicActor->BoundingSphere -
                                      FVector(State->SceneNode->ViewOrigin)).SizeSquared();
                    while (*Link) {
                        if (!(*Link)->Element.bIsBsp &&
                            ((const FVector &)(*Link)->Element.DynamicActor->BoundingSphere -
                             FVector(State->SceneNode->ViewOrigin)).SizeSquared() > Distance) {
                            Link = &(*Link)->Next;
                        } else if ((*Link)->Element.bIsBsp) {
                            if (IsSameSide(State->Model->Nodes((*Link)->Element.iNode).Plane,
                                           DynamicActor->BoundingSphere,
                                           State->SceneNode->ViewOrigin))
                                Link = &(*Link)->Next;
                            else
                                break;
                        } else {
                            break;
                        }
                    }
                    FTranslucentElement Element(DynamicActor);
                    *Link = new(GSceneMem) TList<FTranslucentElement>(Element, *Link);
                    DynamicActor->unk_c4 = 0;
                }
            } else if (!LightActor || CanActorReceiveLight(DynamicActor->Actor, LightActor)) {
                State->Actors = new(GSceneMem) TList<FDynamicActor *>(DynamicActor, State->Actors);
            }
        }
    }

    StopTimer(GTimerWalk);
    for (TList<FDynamicActor *> *GlassList = State->GlassActors; GlassList;
         GlassList = GlassList->Next) {
        FDynamicActor *DynamicActor = GlassList->Element;
        TList<FTranslucentElement> **Link = &State->Translucent;
        FLOAT Distance =
            ((const FVector &)DynamicActor->BoundingSphere - FVector(State->SceneNode->ViewOrigin)).SizeSquared();
        while (*Link) {
            if ((*Link)->Element.bIsBsp) {
                if (IsSameSide(State->Model->Nodes((*Link)->Element.iNode).Plane,
                               DynamicActor->BoundingSphere, State->SceneNode->ViewOrigin))
                    Link = &(*Link)->Next;
                else
                    break;
            } else {
                FDynamicActor *OtherActor = (*Link)->Element.DynamicActor;
                FLOAT CenterDistance =
                    ((const FVector &)DynamicActor->BoundingSphere - OtherActor->BoundingSphere).SizeSquared();
                FLOAT Radii = OtherActor->BoundingSphere.W + DynamicActor->BoundingSphere.W;
                if (OtherActor->Actor->bPlanarDepthSortingWithGlass &&
                    CenterDistance < Radii * Radii) {
                    if (CompareBounds(DynamicActor, OtherActor, &State->SceneNode->ViewOrigin))
                        Link = &(*Link)->Next;
                    else
                        break;
                } else if (((const FVector &)OtherActor->BoundingSphere - FVector(State->SceneNode->ViewOrigin))
                               .SizeSquared() > Distance) {
                    Link = &(*Link)->Next;
                } else {
                    break;
                }
            }
        }
        FTranslucentElement Element(DynamicActor);
        *Link = new(GSceneMem) TList<FTranslucentElement>(Element, *Link);
    }

    {
        State->SpotShadowLights = 0;
        FViewFrustum ViewFrustum;
        ViewFrustum.Set(SceneNode->WorldToScreen);

        if (SceneNode->Viewport->Actor->RendMap != REN_23) {
            TList<FDynamicActor *> Actors(0, State->Actors);
            TList<FDynamicActor *> *Previous = &Actors;
            TList<FDynamicActor *> LightFriendly(0, 0);
            TList<FDynamicActor *> *LastLightFriendly = &LightFriendly;
            TList<FDynamicActor *> Regular(0, 0);
            TList<FDynamicActor *> *LastRegular = &Regular;
            while (Previous->Next) {
                FDynamicActor *DynamicActor = Previous->Next->Element;
                UBOOL bBatched = CollectActorLights(State, DynamicActor, ViewFrustum);
                if (DynamicActor->unk_ec) {
                    if (bBatched && DynamicActor->bLightFriendly) {
                        AddStaticMeshAndProjectorBatches(&State->Batches, DynamicActor,
                                                         State->SceneNode, State->RI);
                        TList<FDynamicActor *> *Entry = RemoveNext(Previous);
                        Entry->Next = State->StaticActors;
                        State->StaticActors = Entry;
                    } else if (DynamicActor->bLightFriendly) {
                        TList<FDynamicActor *> *Entry = RemoveNext(Previous);
                        LastLightFriendly->Next = Entry;
                        LastLightFriendly = Entry;
                    } else {
                        TList<FDynamicActor *> *Entry = RemoveNext(Previous);
                        LastRegular->Next = Entry;
                        LastRegular = Entry;
                    }
                } else if (bBatched) {
                    AddStaticMeshAndProjectorBatches(&State->Batches, DynamicActor,
                                                     State->SceneNode, State->RI);
                    Previous->Next = Previous->Next->Next;
                } else {
                    Previous = Previous->Next;
                }
            }
            State->Actors = Actors.Next;
            State->LightFriendlyActors = LightFriendly.Next;
            LastLightFriendly->Next = 0;
            State->RegularActors = Regular.Next;
            LastRegular->Next = 0;

            if (SceneNode->Viewport->Actor->RendMap == REN_DynLight) {
                Actors.Next = State->AdditionalActors;
                Previous = &Actors;
                while (Previous->Next) {
                    FDynamicActor *DynamicActor = Previous->Next->Element;
                    CollectActorLights(State, DynamicActor, ViewFrustum);
                    if (!DynamicActor->unk_ec) {
                        DynamicActor->unk_c4 = 0;
                        Previous->Next = Previous->Next->Next;
                    } else {
                        Previous = Previous->Next;
                    }
                }
                State->AdditionalActors = Actors.Next;
            } else {
                for (TList<FDynamicActor *> *List = State->AdditionalActors; List;
                     List = List->Next)
                    List->Element->unk_c4 = 0;
                State->AdditionalActors = 0;
            }

            for (TList<FDynamicActor *> *List = State->GlassActors; List; List = List->Next)
                CollectActorLights(State, List->Element, ViewFrustum);

            FViewFrustum LightViewFrustum;
            LightViewFrustum.Set(SceneNode->WorldToScreen);
            for (TList<INT> *Section = State->SectionList; Section; Section = Section->Next) {
                TList<FDynamicLight *> SectionLights(0, State->SectionLightLists[Section->Element]);
                TList<FDynamicLight *> *PreviousLight = &SectionLights;
                while (PreviousLight->Next) {
                    if (PreviousLight->Next->Element->IsInViewFrustum(State, LightViewFrustum))
                        PreviousLight = PreviousLight->Next;
                    else
                        PreviousLight->Next = PreviousLight->Next->Next;
                }
                State->SectionLightLists[Section->Element] = SectionLights.Next;
            }
        }

        RI->Slot9c(0);
        UBOOL bMainScene = !State->SceneNode->Viewport->Precaching &&
            !SceneNode->Viewport->bHitTesting && !SceneNode->Parent;
        if (bMainScene && SceneNode->Viewport->Actor->RendMap == REN_DynLight) {
            RI->SetRenderPass(0);
            if (!SceneNode->Viewport->RenDev->unk_5c) {
                if (State->SceneDrawLists) {
                    State->RenderDrawLists(RI);
                    RI->Clear(0, FColor(0, 0, 0), 1, 1.f, 0, 0);
                }
            }
            State->Batches.Render(State->SceneNode, RI);
            RI->unk_1c = 1;
            {
                INT NumShadowLights;
                INT NumBeamLights;
                CollectSpotShadowLights(State, ViewFrustum, NumShadowLights, NumBeamLights);
            }
            GRenderState = 0;
            RI->SetRenderPass(0);
            DrawLevelPass(*State, 1, 1, 0);
            RI->Slot28(0);
            RI->SetRenderPass(5);
            DrawLevelPass(*State, 1, 0, 0);
            for (TList<FDynamicLight *> *Light = State->SpotShadowLights; Light;
                 Light = Light->Next) {
                RI->bInverseDepthTest = Light->Element->Actor->bInversZTest;
                RI->bPerspectiveShadow = Light->Element->Actor->bIsPerspective;
                RI->CurrentLight = Light->Element;
                RI->SetRenderPass(4);
                FLevelSceneNode *ShadowScene = DrawShadowBuffer(State, Light->Element->Actor,
                                                                Light->Element->ShadowSlot);
                RI->SetTransform(1, State->SceneNode->WorldToCamera);
                RI->SetTransform(2, State->SceneNode->CameraToScreen);
                RI->SetRenderPass(8);
                RI->Slot2c();
                RI->Slot28(1);
                DrawLevelPass(*State, 0, 1, ShadowScene);
                RI->Slot2c();
                RI->Slot28(0);
                RI->SetRenderPass(7);
                DrawLevelPass(*State, 0, 0, ShadowScene);
            }
            RI->bInverseDepthTest = 0;
            RI->CurrentLight = 0;
            RI->SetRenderPass(6);
            DrawLevelPass(*State, 2, 0, 0);
            GRenderState = State;
            RI->Slot2c();
            RI->SetRenderPass(0);
            DrawLevelProjectors(*State, 0, 1);
            if (SceneNode->Viewport->RenDev->unk_5c) {
                State->RenderStencils(SceneNode, RI);
                if (State->StencilMask) {
                    StartTimer(GTimerStencil);
                    RI->PushState();
                    // The materials this block makes once. guess: function statics in the
                    // original; here they have names of their own because the link gives a
                    // local static none.
                    extern UProxyBitmapMaterial *Main_Proxy; // 0x10ccad1c
                    extern UFinalBlend *Main_FinalBlend;     // 0x10ccad18
                    if (!Main_Proxy) {
                        Main_Proxy = ConstructObject<UProxyBitmapMaterial>(
                            UProxyBitmapMaterial::StaticClass());
                        GGlobalTempObjects->AddReference((UObject **)&Main_Proxy);
                        static FSolidColorTexture Texture(FColor(0, 0, 0));
                        Main_Proxy->SetTextureInterface(&Texture);
                    }
                    if (!Main_FinalBlend) {
                        Main_FinalBlend = ConstructObject<UFinalBlend>(UFinalBlend::StaticClass());
                        GGlobalTempObjects->AddReference((UObject **)&Main_FinalBlend);
                        Main_FinalBlend->Material = Main_Proxy;
                        Main_FinalBlend->FrameBufferBlending = 7;
                        Main_FinalBlend->ZWrite = 0;
                        Main_FinalBlend->TwoSided = 1;
                    }
                    RI->SetStencilOp(8, ~State->StencilMask, 0xffffffff, 1, 1, 3,
                                     State->StencilMask);
                    {
                        FCanvasUtil(&SceneNode->Viewport->RenderTarget, RI)
                            .DrawTile(0.f, 0.f, SceneNode->Viewport->SizeX,
                                      SceneNode->Viewport->SizeY, 0.f, 0.f, 0.f, 0.f, 1.f,
                                      Main_FinalBlend, FColor(0, 0, 0));
                    }
                    RI->PopState();
                    StopTimer(GTimerStencil);
                }
                State->RenderDrawLists(RI);
            }
            RI->Slot28(1);
            State->RenderSpecialActors(RI);
            RI->Slot2c();
            RI->SetRenderPass(0);
            RI->SetTransform(0, GIdentityMatrix);
            DrawTranslucent(*State, SavedProjectors, ViewFrustum);
            RI->SetRenderPass(0);
        } else if (SceneNode->Viewport->Actor->RendMap == REN_23) {
            State->Batches.Render(State->SceneNode, RI);
            DrawLevelProjectors(*State, 1, 0);
            GProjectorList = SavedProjectors;
        } else if (bMainScene && SceneNode->Viewport->Actor->RendMap == REN_Heat) {
            RI->SetRenderPass(1);
            RI->Slot3c(0);
            State->Batches.Render(State->SceneNode, RI);
            DrawLevelProjectors(*State, 1, 0);
            if (NumLights) {
                RI->SetRenderPass(2);
                DrawLevelPass(*State, 3, 0, 0);
            }
            if (State->FadedActors) {
                RI->SetRenderPass(3);
                for (TList<FDynamicActor *> *List = State->FadedActors; List; List = List->Next) {
                    CollectActorLights(State, List->Element, ViewFrustum);
                    State->DrawActor(List->Element, 0);
                }
            }
            RI->SetRenderPass(0);
        } else if (bMainScene && SceneNode->Viewport->Actor->RendMap == REN_EMF) {
            RI->SetRenderPass(13);
            RI->Slot48(1, 0, 0);
            State->Batches.Render(State->SceneNode, RI);
            DrawLevelProjectors(*State, 1, 0);
            RI->SetTransform(0, GIdentityMatrix);
            DrawTranslucent(*State, SavedProjectors, ViewFrustum);
            if (State->FadedActors) {
                RI->SetRenderPass(14);
                for (TList<FDynamicActor *> *List = State->FadedActors; List; List = List->Next) {
                    CollectActorLights(State, List->Element, ViewFrustum);
                    State->DrawActor(List->Element, 0);
                }
            }
            if (!SceneNode->Viewport->bHitTesting)
                for (TList<FProjectorRenderBatch *> *Batch = GProjectorList; Batch;
                     Batch = Batch->Next)
                    Batch->Element->Render(SceneNode, RI);
            GProjectorList = SavedProjectors;
            RI->SetRenderPass(0);
        } else {
            if (!SceneNode->Viewport->RenDev->unk_5c) {
                if (State->SceneDrawLists) {
                    State->RenderDrawLists(RI);
                    RI->Clear(0, FColor(0, 0, 0), 1, 1.f, 0, 0);
                }
            }
            INT SavedPass = RI->CurrentPass;
            if (State->SceneNode->Viewport->Actor->RendMap == REN_Heat) {
                RI->SetRenderPass(1);
                RI->Slot3c(0);
            } else if (State->SceneNode->Viewport->Actor->RendMap == REN_EMF) {
                RI->SetRenderPass(13);
                RI->Slot48(1, 0, 0);
            }
            State->Batches.Render(State->SceneNode, RI);
            DrawLevelProjectors(*State, 1, 0);
            if (SceneNode->Viewport->RenDev->unk_5c) {
                State->RenderStencils(SceneNode, RI);
                if (State->StencilMask) {
                    StartTimer(GTimerStencil);
                    RI->PushState();
                    // guess: function statics in the original, as above.
                    extern UProxyBitmapMaterial *Nested_Proxy; // 0x10ccad14
                    extern UFinalBlend *Nested_FinalBlend;     // 0x10ccad10
                    if (!Nested_Proxy) {
                        Nested_Proxy = ConstructObject<UProxyBitmapMaterial>(
                            UProxyBitmapMaterial::StaticClass());
                        GGlobalTempObjects->AddReference((UObject **)&Nested_Proxy);
                        static FSolidColorTexture Texture(FColor(0, 0, 0));
                        Nested_Proxy->SetTextureInterface(&Texture);
                    }
                    if (!Nested_FinalBlend) {
                        Nested_FinalBlend =
                            ConstructObject<UFinalBlend>(UFinalBlend::StaticClass());
                        GGlobalTempObjects->AddReference((UObject **)&Nested_FinalBlend);
                        Nested_FinalBlend->Material = Nested_Proxy;
                        Nested_FinalBlend->FrameBufferBlending = 7;
                        Nested_FinalBlend->ZWrite = 0;
                        Nested_FinalBlend->TwoSided = 1;
                    }
                    RI->SetStencilOp(8, ~State->StencilMask, 0xffffffff, 1, 1, 3,
                                     State->StencilMask);
                    {
                        FCanvasUtil(&SceneNode->Viewport->RenderTarget, RI)
                            .DrawTile(0.f, 0.f, SceneNode->Viewport->SizeX,
                                      SceneNode->Viewport->SizeY, 0.f, 0.f, 0.f, 0.f, 1.f,
                                      Nested_FinalBlend, FColor(0, 0, 0));
                    }
                    RI->PopState();
                    StopTimer(GTimerStencil);
                }
                State->RenderDrawLists(RI);
            }
            DrawTranslucent(*State, SavedProjectors, ViewFrustum);
            RI->SetRenderPass(SavedPass);
        }
    }

    if (GRenderState == State)
        GRenderState = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_LevelSceneRender(FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    RenderLevelScene(SceneNode, RI);
}
