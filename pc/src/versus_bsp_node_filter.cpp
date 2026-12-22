// versus_bsp_node_filter.cpp -- what the level renderer does with the BSP nodes of one plane: it
// draws them, or it looks through them into the zone, the sky or the mirror image behind them.
// Built at 13.00.9466 /O2 /Gy /GX /GL and linked with the functions of
// versus_bsp_node_filter_link.cpp and the files listed there.
#include "versus_bsp_node_filter.h"

// Values of APlayerController::RendMap. The names say what the renderer does with them.
enum { REN_23 = 0x23, REN_Heat = 0x24, REN_EMF = 0x26 };

// How many scenes may be drawn inside one another.
enum { MAX_SCENE_RECURSION = 3 };

// FilterBspNodes (name invented): sorts one node, and the nodes on the same plane after it, into
// the draw lists of the scene. A portal adds the zone behind it to the visible zones.
void FilterBspNodes(FLevelRenderState *State, INT iNode, FDynamicLight **Lights, INT NumLights,
    FProjectorRenderInfo **Projectors, INT NumProjectors)
{
    {
        FBspNode &Node = State->Model->Nodes(iNode);
        FBspSurf &Surf = State->Model->Surfs(Node.iSurf);
        FLOAT Distance = Node.Plane.PlaneDot(State->SceneNode->ViewOrigin);
        INT IsFront = Distance > 0.f ? 1 : 0;

        if (!IsFront && !(Surf.PolyFlags & (PF_TwoSided | PF_Portal)) &&
            State->SceneNode->ViewZone)
            goto NextNode;
        if (!State->Zones[State->SceneNode->ViewZone ? Node.iZone[IsFront] : 0].FilterSphere(
                Node.Sphere))
            goto NextNode;

        DWORD StencilRef = 0;
        UBOOL bDraw = 0;
        if (Surf.PolyFlags &
            (PF_Invisible | PF_FakeBackdrop | PF_Portal | PF_AntiPortal | PF_Mirrored)) {
            if (Surf.PolyFlags & PF_FakeBackdrop) {
                // The sky: draw the zone of the sky actor instead of the surface.
                if (!(Surf.PolyFlags & PF_Invisible))
                    bDraw = 1;
                if (State->SceneNode->Viewport->Actor->RendMap == REN_Heat ||
                    State->SceneNode->Viewport->Actor->RendMap == REN_EMF ||
                    State->SceneNode->Viewport->Actor->RendMap == REN_23)
                    goto NextNode;
                if (State->SceneNode->Recursion < MAX_SCENE_RECURSION &&
                    State->SceneNode->Viewport->NextStencilBit) {
                    AActor *SkyZone = State->Level->GetZoneActor(Node.iZone[IsFront])->SkyZone;
                    if (SkyZone &&
                        !State->Level->GetZoneActor(State->SceneNode->ViewZone)->bLonelyZone) {
                        SkyZone->LastRenderTime = SkyZone->Level->TimeSeconds;
                        FLevelSceneNode *SkyScene = 0;
                        for (TList<FLevelSceneNode *> *Scene = State->ChildScenes; Scene;
                             Scene = Scene->Next)
                            if (Scene->Element->ViewZone == SkyZone->Region.ZoneNumber)
                                SkyScene = Scene->Element;
                        if (!SkyScene) {
                            SkyScene =
                                new FSkySceneNode(State->SceneNode, SkyZone->Region.ZoneNumber);
                            State->ChildScenes = new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                                TList<FLevelSceneNode *>(SkyScene, State->ChildScenes);
                        }
                        State->SkyStencilRef = SkyScene->StencilRef;
                        goto NextNode;
                    }
                }
            } else if (Surf.PolyFlags & PF_Mirrored) {
                bDraw = 1;
                if (State->SceneNode->Recursion < MAX_SCENE_RECURSION &&
                    State->SceneNode->Viewport->NextStencilBit) {
                    FMirrorSceneNode *MirrorScene = 0;
                    for (TList<FLevelSceneNode *> *Scene = State->ChildScenes; Scene;
                         Scene = Scene->Next) {
                        FMirrorSceneNode *Mirror = Scene->Element->AsMirrorSceneNode();
                        if (Mirror && Mirror->iSurf == Node.iSurf &&
                            Mirror->ViewZone == Node.iZone[IsFront])
                            MirrorScene = Mirror;
                    }
                    if (!MirrorScene) {
                        MirrorScene = new FMirrorSceneNode(
                            State->SceneNode, Node.Plane, Node.iZone[IsFront], Node.iSurf);
                        State->ChildScenes = new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                            TList<FLevelSceneNode *>(MirrorScene, State->ChildScenes);
                    }
                    StencilRef = MirrorScene->StencilRef;
                }
            } else if (State->SceneNode->ViewZone && (Surf.PolyFlags & PF_Portal)) {
                bDraw = 1;
                if (Surf.Polygon) {
                    if (!(State->SurfBits[Node.iSurf >> 3] & (1 << (Node.iSurf & 7))) &&
                        Node.iZone[0] != Node.iZone[1]) {
                        FPoly Poly = *Surf.Polygon;
                        INT iZone = Node.iZone[1 - IsFront];
                        if (!IsFront)
                            Poly.Reverse();
                        AZoneInfo *Zone = State->Level->GetZoneActor(iZone);
                        AZoneInfo *ViewZone =
                            State->Level->GetZoneActor(State->SceneNode->ViewZone);
                        if (!Zone->bLonelyZone && !ViewZone->bLonelyZone) {
                            for (INT i = 0; i < ViewZone->ManualExcludes.Num(); i++)
                                if (Zone == ViewZone->ManualExcludes(i))
                                    goto PortalDone;
                            FLOAT Area = Poly.Area();
                            const QWORD &ZoneMask = State->ZoneMask;
                            TList<FConvexVolume *> *Volume;
                            for (Volume = State->Zones[Node.iZone[IsFront]].AntiPortals; Volume;
                                 Volume = Volume->Next) {
                                FPoly Clipped = Volume->Element->ClipPolygon(Poly);
                                FLOAT ClippedArea = Clipped.Area();
                                if (ClippedArea >= Area)
                                    goto PortalDone;
                                if (ClippedArea > 0.f)
                                    State->Zones[iZone].AntiPortals =
                                        new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                                            TList<FConvexVolume *>(
                                                Volume->Element, State->Zones[iZone].AntiPortals);
                            }
                            for (Volume = State->Zones[Node.iZone[IsFront]].Portals; Volume;
                                 Volume = Volume->Next) {
                                if (Distance > 1.f || Distance < -1.f) {
                                    FPoly Clipped = Volume->Element->ClipPolygon(Poly);
                                    if (Clipped.NumVertices) {
                                        FConvexVolume *Portal =
                                            BuildPortalVolume(State, &Clipped, 1);
                                        State->Zones[iZone].Portals =
                                            new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                                                TList<FConvexVolume *>(
                                                    Portal, State->Zones[iZone].Portals);
                                    }
                                } else {
                                    // The viewer stands in the portal: clip nothing.
                                    FConvexVolume *Portal = Volume->Element;
                                    State->Zones[iZone].Portals =
                                        new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                                            TList<FConvexVolume *>(
                                                Portal, State->Zones[iZone].Portals);
                                }
                            }
                            QWORD ZoneBit = (QWORD)1 << Node.iZone[1 - IsFront];
                            if (!(ZoneMask & ZoneBit)) {
                                State->VisibleZones = new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                                    TList<INT>(iZone, State->VisibleZones);
                                State->ZoneMask |= ZoneBit;
                                AddAntiPortals(State, iZone);
                            }
                        }
                    PortalDone:
                        bDraw = 0;
                        State->SurfBits[Node.iSurf >> 3] |= 1 << (Node.iSurf & 7);
                    } else {
                        bDraw = 0;
                    }
                }
                if (!(Surf.PolyFlags & PF_Invisible))
                    bDraw = 1;
            } else if (Surf.PolyFlags & PF_AntiPortal) {
                if (State->SceneNode->Viewport->Actor->RendMap == REN_Heat ||
                    State->SceneNode->Viewport->Actor->RendMap == REN_EMF)
                    goto NextNode;
                if (Surf.Polygon &&
                    !(State->SurfBits[Node.iSurf >> 3] & (1 << (Node.iSurf & 7)))) {
                    FPoly Poly = *Surf.Polygon;
                    if (((State->SceneNode->ViewOrigin - Poly.Vertex[0]) | Poly.Normal) < 0.f)
                        Poly.Reverse();
                    FConvexVolume *AntiPortal = BuildPortalVolume(State, &Poly, 0);
                    State->Zones[Node.iZone[IsFront]].AntiPortals =
                        new (GSceneMem, 1, DEFAULT_ALIGNMENT) TList<FConvexVolume *>(
                            AntiPortal, State->Zones[Node.iZone[IsFront]].AntiPortals);
                    State->SurfBits[Node.iSurf >> 3] |= 1 << (Node.iSurf & 7);
                }
                if (!(Surf.PolyFlags & PF_Invisible))
                    bDraw = 1;
            } else if (!(Surf.PolyFlags & PF_Invisible)) {
                bDraw = 1;
            }
            if (!bDraw)
                goto NextNode;
        }

        if (Node.iZone[IsFront] != State->SceneNode->InvisibleZone &&
            Node.iSection != INDEX_NONE) {
            if (StencilRef) {
                FBspDrawList *DrawList = 0;
                for (TList<FBspDrawList *> *List = State->StencilDrawLists; List;
                     List = List->Next)
                    if (List->Element->StencilRef == StencilRef &&
                        List->Element->iSection == Node.iSection) {
                        DrawList = List->Element;
                        break;
                    }
                if (!DrawList) {
                    DrawList = new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                        FBspDrawList(State->Model, Node.iSection, StencilRef);
                    State->StencilDrawLists = new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                        TList<FBspDrawList *>(DrawList, State->StencilDrawLists);
                }
                DrawList->AddNode(iNode);
            }
            if (!(Surf.PolyFlags & PF_Invisible) ||
                (!(Surf.PolyFlags & PF_Mirrored) &&
                    State->SceneNode->Viewport->Actor->RendMap != REN_23)) {
                if (Surf.Material && Surf.Material->VirtualSlot28()) {
                    // A translucent surface waits for the back-to-front pass.
                    FTranslucentElement Element;
                    Element.bIsBsp = 1;
                    Element.iNode = iNode;
                    Element.NumLights = NumLights;
                    Element.NumProjectors = NumProjectors;
                    if (NumLights) {
                        Element.Lights =
                            New<FDynamicLight *>(GSceneMem, NumLights, DEFAULT_ALIGNMENT);
                        appMemcpy(Element.Lights, Lights, NumLights * sizeof(FDynamicLight *));
                    } else {
                        Element.Lights = 0;
                    }
                    if (NumProjectors) {
                        Element.Projectors = New<FProjectorRenderInfo *>(
                            GSceneMem, NumProjectors, DEFAULT_ALIGNMENT);
                        appMemcpy(Element.Projectors, Projectors,
                            NumProjectors * sizeof(FProjectorRenderInfo *));
                    } else {
                        Element.Projectors = 0;
                    }
                    State->Translucent = new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                        TList<FTranslucentElement>(Element, State->Translucent);
                } else {
                    if (!State->SectionDrawLists[Node.iSection]) {
                        State->SectionDrawLists[Node.iSection] =
                            new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                                FBspDrawList(State->Model, Node.iSection, 0);
                        State->SectionList = new (GSceneMem, 1, DEFAULT_ALIGNMENT)
                            TList<INT>(Node.iSection, State->SectionList);
                    }
                    State->SectionDrawLists[Node.iSection]->AddLitNode(
                        iNode, Lights, NumLights, Projectors, NumProjectors, State->SceneNode);
                    for (INT i = 0; i < NumLights; i++) {
                        FDynamicLight *Light = Lights[i];
                        if (Light->Actor->HeatRadius != 0.f && Light->Actor->HeatIntensity != 0.f)
                            AddSectionLight(Light, &Node, State);
                        if (Light->Actor->LightEffect == LE_ESpotShadow)
                            AddSectionProjector(&Node, State, (FSpotShadowLight *)Light);
                    }
                }
            }
        }
    NextNode:
        if (Node.iPlane != INDEX_NONE)
            FilterBspNodes(State, Node.iPlane, Lights, NumLights, Projectors, NumProjectors);
    }
}

// Scaffolding for the link: the second call keeps link-time code generation from folding the
// arguments, as the caller in the retail program does. Not part of the original.
void Escape(void *);

void Driver_FilterBspNodes(FLevelRenderState *State, INT iNode, FDynamicLight **Lights,
    INT NumLights, FProjectorRenderInfo **Projectors, INT NumProjectors)
{
    Escape(&GSceneMem);
    FilterBspNodes(State, iNode, Lights, NumLights, Projectors, NumProjectors);
    FilterBspNodes(State + 1, iNode + 2, Lights + 1, NumLights + 4, Projectors + 1,
        NumProjectors + 1);
}
