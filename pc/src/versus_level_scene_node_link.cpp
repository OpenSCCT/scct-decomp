// versus_level_scene_node_link.cpp -- callees of FLevelSceneNode::Render, linked in as context
//
// Never a unit of its own. The bodies are those of the recorded functions at the offsets given.
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "versus_level_scene_node.h"

// 0x92850
__declspec(noinline) AZoneInfo *ULevel::GetZoneActor(INT iZone)
{
    AZoneInfo *Zone;
    if (iZone < Model->Zones.Num() && (Zone = Model->Zones(iZone).ZoneActor) != 0)
        return Zone;
    return (AZoneInfo *)Actors(0);
}

// 0xfbf20
__declspec(noinline) INT LerpByte(const BYTE &A, const BYTE &B, FLOAT Alpha)
{
    return (INT)((B - A) * Alpha + A);
}

INT NextGraphLine(INT Line);
void DrawGraphLine(FStatGraph *Graph, INT First, INT Second, INT Third);

// FAKEMATCH: the original is FStatGraph::Render, 0x135050. The stand-in keeps the graph in ebp as
// the original does, which leaves the graph and the render interface on the stack and the viewport
// in ecx.
__declspec(noinline) void FStatGraph::Render(UViewport *Viewport, FRenderInterface *RI)
{
    if (bHideGraph)
        return;
    INT First = NextGraphLine(0);
    FCanvasUtil Canvas(&Viewport->RenderTarget, RI);
    INT SizeX = Viewport->SizeX;
    INT SizeY = Viewport->SizeY;
    for (INT i = First; i < SizeX; i++)
        for (INT j = i; j < SizeY; j++) {
            INT Line = NextGraphLine(i + j);
            DrawGraphLine(0, i, j, Line);
            DrawGraphLine(0, j, Line, i);
            DrawGraphLine(0, Line, j, i);
        }
    DrawGraphLine(this, 0, 0, 0);
}
