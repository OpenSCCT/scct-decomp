// versus_gui_canvas_link.cpp -- whole-material tiles of the canvas, linked in as context
#include "versus_gui_script_layout.h"

// Draws a material at its natural scale. The name is invented.
__declspec(noinline) void UCanvas::DrawTileRect_102550(UMaterial *Material, FLOAT X, FLOAT Y,
    FLOAT XL, FLOAT YL)
{
    if (Style)
        DrawTile(Material, X, Y, XL, YL, 0.f, 0.f, XL, YL, 0.f, DrawColor);
}

// Stretches the whole material over the box. The name is invented.
__declspec(noinline) void UCanvas::DrawTileFull_102590(UMaterial *Material, FLOAT X, FLOAT Y,
    FLOAT XL, FLOAT YL)
{
    if (Style) {
        FLOAT USize = (FLOAT)Material->MaterialUSize();
        FLOAT VSize = (FLOAT)Material->MaterialVSize();
        DrawTile(Material, X, Y, XL, YL, 0.f, 0.f, USize, VSize, 0.f, DrawColor);
    }
}

// Fits the whole material into the box and keeps its proportions; Align 1 centres it, 2 moves it to
// the right or the bottom. The name is invented.
__declspec(noinline) void UCanvas::DrawTileAspect_102600(UMaterial *Material, FLOAT X, FLOAT Y,
    FLOAT XL, FLOAT YL, BYTE Align)
{
    if (!Style)
        return;

    FLOAT USize = (FLOAT)Material->MaterialUSize();
    FLOAT VSize = (FLOAT)Material->MaterialVSize();
    if (USize <= 0.f || VSize <= 0.f)
        return;
    FLOAT MatRatio = VSize / USize;
    FLOAT BoxRatio = YL / XL;
    if (MatRatio == BoxRatio) {
        DrawTile(Material, X, Y, XL, YL, 0.f, 0.f, USize, VSize, 0.f, DrawColor);
        return;
    }
    if (MatRatio > BoxRatio) {
        FLOAT NewXL = BoxRatio / MatRatio * XL;
        FLOAT NewX = X;
        if (Align == 1)
            NewX = (XL - NewXL) * 0.5f + X;
        else if (Align == 2)
            NewX = XL - NewXL + X;
        DrawTile(Material, NewX, Y, NewXL, YL, 0.f, 0.f, USize, VSize, 0.f, DrawColor);
        return;
    }
    FLOAT NewYL = MatRatio / BoxRatio * YL;
    FLOAT NewY = Y;
    if (Align == 1)
        NewY = (YL - NewYL) * 0.5f + Y;
    else if (Align == 2)
        NewY = YL - NewYL + Y;
    DrawTile(Material, X, NewY, XL, NewYL, 0.f, 0.f, USize, VSize, 0.f, DrawColor);
}
