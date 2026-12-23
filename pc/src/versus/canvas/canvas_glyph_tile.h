// canvas_glyph_tile.h -- UCanvas: one glyph's tile, snapped to whole pixels
#ifndef VERSUS_CANVAS_CANVAS_GLYPH_TILE_H
#define VERSUS_CANVAS_CANVAS_GLYPH_TILE_H

#include "canvas_coded_text.h"

extern "C" __declspec(dllimport) double __cdecl floor(double Value);

class FCanvasUtil {
public:
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
        FLOAT Z, UMaterial *Material, FColor Color);
};

// Macros, not functions: retail's order of stores needs the parentheses round the casts.
#define ROUND_PIXEL(Value) ((FLOAT)(INT)floor((Value) + 0.5f))
#define ROUND_EXTENT(Value) ((FLOAT)floor((Value) + 0.5f))

// Draws a tile whose corners are rounded to pixels. Name invented: every caller expands it.
__forceinline void UCanvas::DrawRoundedTile(UMaterial *Tex, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL,
    FLOAT U, FLOAT V, FLOAT UL, FLOAT VL)
{
    FLOAT X1 = ROUND_PIXEL(X);
    FLOAT Y1 = ROUND_PIXEL(Y);
    XL = ROUND_EXTENT(XL);
    YL = ROUND_EXTENT(YL);
    FLOAT U1 = ROUND_PIXEL(U);
    FLOAT V1 = ROUND_PIXEL(V);
    UL = ROUND_EXTENT(UL);
    VL = ROUND_EXTENT(VL);
    pCanvasUtil->DrawTile(X1, Y1, (FLOAT)(X1 + (INT)XL), (FLOAT)(Y1 + (INT)YL), U1, V1,
        (FLOAT)(U1 + (INT)UL), (FLOAT)(V1 + (INT)VL), 0.f, GetStyleMaterial(Tex), DrawColor);
}

#endif
