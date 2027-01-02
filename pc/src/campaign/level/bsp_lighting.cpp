// bsp_lighting.cpp -- lights the surfaces of a brush or a level: which lights reach a surface, and a picture of their
// shadows for each. The names of the functions are invented.
#include "bsp_lighting.h"
#include "../actor/controllers.h"
#include "../core/compiled_out_check.h"
#include "../core/feedback_context.h"
#include "../engine/client.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../input/input.h"
#include "../render/light_map_scene_node.h"
#include "../render/render_device.h"
#include "../render/render_interface_views.h"

// What is done to a surface, bits of FBspSurf::PolyFlags. The names are invented but for those of Versus.
enum {
    PF_Invisible = 0x1,
    PF_FakeBackdrop = 0x80,
    PF_TwoSided = 0x100,
    PF_NoLightMap = 0x400091
};

// VIEW: the constructor of FLightMapData, to be joined with model.h
struct FLightMapBits : FLightMapData {
    FLightMapBits(UObject *InObject, INT SizeX, INT SizeY);
};

// FLightMapBits::FLightMapBits: the points of a light map for one light, all of them in the shadow
FLightMapBits::FLightMapBits(UObject *InObject, INT SizeX, INT SizeY)
{
    Object = InObject;
    unk_c = SizeX;
    unk_10 = SizeY;
    unk_14 = appCeil(SizeX * 0.125f);
    Data.AddZeroed(unk_10 * unk_14);
}

// FLightList::FLightList: the lights that the model lists for a leaf, but for those that are gone
FLightList::FLightList(ULevel *Level, INT iLeaf)
{
    FLeaf &Leaf = Level->Model->Leaves(iLeaf);
    if (Leaf.unk_4 != -1) {
        for (INT i = 0; Level->Model->Lights(Leaf.unk_4 + i); i++) {
            AActor *Light = Level->Model->Lights(Leaf.unk_4 + i);
            if (!Light->bDeleteMe)
                AddUniqueItem(Light);
        }
    }
}

// FLightList::FLightList: those of some lights that reach the sphere around a node
FLightList::FLightList(ULevel *Level, const FLightList &Lights, INT iNode)
{
    FBspNode &Node = Level->Model->Nodes(iNode);
    for (INT i = 0; i < Lights.Num(); i++) {
        AActor *Light = Lights(i);
        FVector Delta = Light->Location - Node.unk_34;
        if (Delta.SizeSquared() < Square(((ALightSource *)Light)->GetRadius() + Node.unk_34.W))
            AddItem(Light);
    }
}

// FLightList::FLightList: the lights of two lists, each once
FLightList::FLightList(const FLightList &First, const FLightList &Second)
{
    INT i;
    for (i = 0; i < First.Num(); i++)
        AddUniqueItem(First(i));
    for (i = 0; i < Second.Num(); i++)
        AddUniqueItem(Second(i));
}

// FBspLighting::AssignLightMaps: gives a light map to each surface of a node, of the nodes in its plane and of those
// below it, if light falls on the surface
void FBspLighting::AssignLightMaps(INT iNode)
{
    do {
        FBspNode &Node = Model->Nodes(iNode);
        FBspSurf &Surf = Model->Surfs(Node.iSurf);
        if (Node.NumVertices && !(Surf.PolyFlags & PF_NoLightMap) && Surf.unk_18 == -1) {
            Surf.unk_18 = Model->LightMap.Num();
            check(Surf.unk_18 >= 0);
            new (Model->LightMap) FLightMapSurface;
        }
        if (Node.iChild[1] != -1)
            AssignLightMaps(Node.iChild[1]);
        if (Node.iChild[0] != -1)
            AssignLightMaps(Node.iChild[0]);
        iNode = Node.iPlane;
    } while (iNode != -1);
}

// FBspLighting::AddLights: adds lights to those of a surface
void FBspLighting::AddLights(INT iSurf, FLightList Lights)
{
    for (INT i = 0; i < Lights.Num(); i++)
        SurfLights(iSurf).AddUniqueItem(Lights(i));
}

// FBspLighting::GatherLights: finds the lights on both sides of a node, gives them to the surfaces in its plane and
// returns them
FLightList FBspLighting::GatherLights(INT iNode)
{
    FBspNode &Node = Model->Nodes(iNode);
    FLightList Front, Back;
    if (Node.iLeaf[1] != -1)
        Front = FLightList(Level, Node.iLeaf[1]);
    else if (Node.iChild[1] != -1)
        Front = GatherLights(Node.iChild[1]);
    if (Node.iLeaf[0] != -1)
        Back = FLightList(Level, Node.iLeaf[0]);
    else if (Node.iChild[0] != -1)
        Back = GatherLights(Node.iChild[0]);

    FVector Normal = Node.Plane;
    while (iNode != -1) {
        FVector CoplanarNormal = Model->Nodes(iNode).Plane;
        if ((Normal | CoplanarNormal) > 0.f) {
            AddLights(Model->Nodes(iNode).iSurf, FLightList(Level, Front, iNode));
            if (Model->Surfs(Model->Nodes(iNode).iSurf).PolyFlags & PF_TwoSided)
                AddLights(Model->Nodes(iNode).iSurf, FLightList(Level, Back, iNode));
        } else {
            AddLights(Model->Nodes(iNode).iSurf, FLightList(Level, Back, iNode));
            if (Model->Surfs(Model->Nodes(iNode).iSurf).PolyFlags & PF_TwoSided)
                AddLights(Model->Nodes(iNode).iSurf, FLightList(Level, Front, iNode));
        }
        iNode = Model->Nodes(iNode).iPlane;
    }
    return FLightList(Front, Back);
}

// FBspLighting::LightSurface: draws the picture of a surface that each of its lights sees and keeps those points that
// nothing hides, one bit for each. A light that reaches no point is left out.
void FBspLighting::LightSurface(INT iSurf)
{
    FBspSurf &Surf = Model->Surfs(iSurf);
    FLightMapSurface *LightMap = PlaceLightMap(iSurf);
    DWORD OldFlags = Surf.PolyFlags;
    Surf.PolyFlags |= PF_Invisible;
    LightMap->unk_0 = Model->LightMapData.Num();
    LightMap->unk_4 = 0;
    INT OldSizeX = Viewport->SizeX;
    INT OldSizeY = Viewport->SizeY;
    Viewport->SizeX = LightMap->unk_b0;
    Viewport->SizeY = LightMap->unk_b4;
    for (INT i = 0; i < SurfLights(iSurf).Num(); i++) {
        AActor *Light = SurfLights(iSurf)(i);
        FLightMapData *Data = new (Model->LightMapData) FLightMapBits(Light, LightMap->unk_b0, LightMap->unk_b4);
        UBOOL bLit = 0;
        if (((Surf.PolyFlags & PF_TwoSided) || Surf.Plane.PlaneDot(Light->Location) > 0.f) && Viewport->Lock(0, 0)) {
            TArray<FColor> Pixels(LightMap->unk_b0 * LightMap->unk_b4);
            FLightMapSceneNode SceneNode(Viewport, Light, &Surf, LightMap);
            SceneNode.Render(Viewport->RI, 1, Viewport->Actor->bRemote);
            Viewport->Unlock();
            Viewport->RenDev->ReadPixels(Viewport, &Pixels(0));
            for (INT Y = 0; Y < LightMap->unk_b4; Y++) {
                BYTE *Bits = &Data->Data(Y * Data->unk_14);
                BYTE Mask = 1;
                for (INT X = 0; X < LightMap->unk_b0; X++) {
                    FColor Color = Pixels((LightMap->unk_b4 - Y - 1) * LightMap->unk_b0 + X);
                    if (Color.R == 255 && Color.G == 255 && Color.B == 255) {
                        bLit = 1;
                        *Bits |= Mask;
                    }
                    Mask <<= 1;
                    if (!Mask) {
                        Bits++;
                        Mask = 1;
                    }
                }
            }
        }
        if (bLit)
            LightMap->unk_4++;
        else
            Model->LightMapData.Remove(Model->LightMapData.Num() - 1);
    }
    Viewport->SizeX = OldSizeX;
    Viewport->SizeY = OldSizeY;
    Surf.PolyFlags = OldFlags;
}

// FBspLighting::FBspLighting: lights all surfaces of a model
FBspLighting::FBspLighting(ULevel *InLevel, UModel *InModel)
{
    Level = InLevel;
    Model = InModel;
    GWarn->BeginSlowTask(L"Illuminating BSP", 1);
    Viewport = Level->Engine->Client->NewViewport(FName(L"LightingViewport"));
    Level->SpawnViewActor(Viewport);
    Viewport->Input->Init(Viewport, 0);
    Viewport->OpenWindow(0, 0, 128, 128, 64, 64);
    Viewport->Actor->RendMap = 6;
    Viewport->Actor->ShowFlags = Viewport->Actor->ShowFlags & ~0x4 | 0x800;
    if (Viewport->Lock(0, 0)) {
        Viewport->RI->Clear(1, FColor(0, 0, 0), 1, 1.f, 1, 0);
        Viewport->Unlock();
        Viewport->Present(0);
    }

    TArray<DWORD> OldFlags(Model->Surfs.Num());
    INT i;
    for (i = 0; i < Model->Surfs.Num(); i++) {
        FBspSurf &Surf = Model->Surfs(i);
        new (SurfLights) FLightList;
        Surf.unk_18 = -1;
        OldFlags(i) = Surf.PolyFlags;
        if ((Surf.PolyFlags & PF_FakeBackdrop) || (Surf.unk_58 & 0x8))
            Surf.PolyFlags |= PF_Invisible;
    }
    AssignLightMaps(0);
    GatherLights(0);
    for (i = 0; i < Model->Surfs.Num(); i++) {
        GWarn->StatusUpdatef(i, Model->Surfs.Num(), L"Illuminating BSP");
        if (Model->Surfs(i).unk_18 != -1)
            LightSurface(i);
    }
    for (i = 0; i < Model->Surfs.Num(); i++)
        Model->Surfs(i).PolyFlags = OldFlags(i);
    delete Viewport;
    GWarn->EndSlowTask();
}
