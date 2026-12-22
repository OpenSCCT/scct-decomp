// versus_canvas_tile_clipped.cpp -- UCanvas: the script native that draws a clipped tile
#include "versus_canvas_natives.h"

// UCanvas::execDrawTileClipped: draws a tile at the pen, cut at the clip region. The Engine native
// registration table names it.
void UCanvas::execDrawTileClipped(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UMaterial, Material);
    P_GET_FLOAT(XL);
    P_GET_FLOAT(YL);
    P_GET_FLOAT(U);
    P_GET_FLOAT(V);
    P_GET_FLOAT(UL);
    P_GET_FLOAT(VL);
    P_FINISH;

    if (!Material) {
        Stack.Logf(L"DrawTileClipped: Missing Material");
        return;
    }
    if (XL > 0.f && YL > 0.f) {
        if (CurX < 0.f) {
            FLOAT Cut = CurX / XL * UL;
            U -= Cut;
            UL += Cut;
            XL += CurX;
            CurX = 0.f;
        }
        if (CurY < 0.f) {
            FLOAT Cut = CurY / YL * VL;
            V -= Cut;
            VL += Cut;
            YL += CurY;
            CurY = 0.f;
        }
        if (XL > ClipX - CurX) {
            UL += (ClipX - CurX - XL) * UL / XL;
            XL = ClipX - CurX;
        }
        if (YL > ClipY - CurY) {
            VL += (ClipY - CurY - YL) * VL / YL;
            YL = ClipY - CurY;
        }
        if (Style)
            DrawTile(Material, OrgX + CurX, OrgY + CurY, XL, YL, U, V, UL, VL, Z, DrawColor);
        CurX += XL;
        CurYL = Max(CurYL, YL);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CanvasTileClipped(Native *Out)
{
    Out[0] = reinterpret_cast<Native>(&UCanvas::execDrawTileClipped);
    Escape(GNatives);
}
