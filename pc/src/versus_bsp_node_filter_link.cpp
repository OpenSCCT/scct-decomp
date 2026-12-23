// versus_bsp_node_filter_link.cpp -- link context for versus_bsp_node_filter.cpp: the functions it
// calls, so that link-time code generation gives them the retail register conventions. The other
// callees come from versus_level_draw.cpp, versus_convex_volume.cpp, versus_vd9_item_0369.cpp,
// versus_global_math_sincos.cpp, versus_scene_render_memory.cpp and the _matrix, _volume and
// _section files next to this one.
#include "versus_bsp_node_filter.h"
#include "versus_core_globals.h"

INT Sink(INT A, INT B, INT C, INT D);

enum { OUTCODE_Inside = 1, OUTCODE_Outside = 2 };

// operator new on a memory stack, 0x9e4d0
__declspec(noinline) void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align)
{
    return Mem.PushBytes(Size * Count, Align);
}

// ULevel::GetZoneActor
__declspec(noinline) AZoneInfo *ULevel::GetZoneActor(INT iZone) const
{
    AZoneInfo *Zone;
    if (iZone < Model->Zones.Num() && (Zone = Model->Zones(iZone).ZoneActor) != 0)
        return Zone;
    return (AZoneInfo *)Actors(0);
}

// FZoneVisibility::FilterSphere
__declspec(noinline) UBOOL FZoneVisibility::FilterSphere(const FSphere &Sphere) const
{
    UBOOL Visible = 0;
    for (TList<FConvexVolume *> *Volume = Portals; Volume; Volume = Volume->Next)
        if (Volume->Element->SphereCheck(Sphere) & 1) {
            Visible = 1;
            break;
        }
    if (Visible)
        for (TList<FConvexVolume *> *Volume = AntiPortals; Volume; Volume = Volume->Next)
            if (!(Volume->Element->SphereCheck(Sphere) & 2)) {
                Visible = 0;
                break;
            }
    return Visible;
}

// FAKEMATCH: the original FConvexVolume::SphereCheck (0x110e00) tests four planes at a time with SSE
__declspec(noinline) BYTE FConvexVolume::SphereCheck(const FSphere &Sphere) const
{
    __declspec(align(16)) FLOAT LocalBuf[8];
    BYTE Result = OUTCODE_Inside;
    if (GIsSSE && NumPlanes >= 4) {
        INT Rem = NumPlanes % 4;
        INT Count = NumPlanes - Rem;
        LocalBuf[0] = Sphere.X * 1.0f;
        for (INT i = 0; i < Count; i += 4) {
            LocalBuf[0] += BoundingPlanes[i].PlaneDot(Sphere);
        }
        if (LocalBuf[0] > Sphere.W)
            return OUTCODE_Outside;
        if (Rem) {
            for (INT i = Count; i < NumPlanes; i++) {
                FLOAT Dist = BoundingPlanes[i].PlaneDot(Sphere);
                if (Dist > Sphere.W)
                    return OUTCODE_Outside;
                if (Dist > -Sphere.W)
                    Result |= OUTCODE_Outside;
            }
        }
        return Result;
    }
    for (INT i = 0; i < NumPlanes; i++) {
        FLOAT Dist = BoundingPlanes[i].PlaneDot(Sphere);
        if (Dist > Sphere.W)
            return OUTCODE_Outside;
        if (Dist > -Sphere.W)
            Result |= OUTCODE_Outside;
    }
    return Result;
}

// FBspNodeList::FBspNodeList
__declspec(noinline) FBspNodeList::FBspNodeList(UModel *InModel, INT InSection)
    : Model(InModel), iSection(InSection), NumNodes(0), NumTriangles(0)
{
    Nodes = (INT *)GSceneMem.PushBytes(Model->Sections(InSection).NumNodes * 4, 8);
}

// FBspNodeList::AddNode
__declspec(noinline) void FBspNodeList::AddNode(INT iNode)
{
    FBspNode &Node = Model->Nodes(iNode);
    if (Node.iSectionVertex != INDEX_NONE) {
        Nodes[NumNodes++] = iNode;
        NumTriangles += Node.NumVertices - 2;
    }
}

// FAKEMATCH: the original clips the node against its lights and projectors, 0x14e9f0
__declspec(noinline) void FBspDrawList::AddLitNode(INT iNode, FDynamicLight **Lights, INT NumLights,
    FProjectorRenderInfo **Projectors, INT NumProjectors, FLevelSceneNode *SceneNode)
{
    INT Local[24];
    for (INT i = 0; i < NumLights; i++) {
        INT A = Sink(1, 2, iNode, (INT)Local);
        INT B = Sink((INT)Lights[i], 2, 3, A), C = Sink((INT)this, NumLights, 3, B);
        INT D = Sink(1, (INT)SceneNode, C, B);
        for (INT j = 0; j < NumProjectors; j++)
            Sink((INT)Projectors[j], A * B, C + D, (INT)Model->Nodes(iNode).Plane.X);
        NumNodes += A + B * C + D;
    }
}
