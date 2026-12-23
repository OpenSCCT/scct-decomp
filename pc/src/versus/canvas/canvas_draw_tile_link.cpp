// canvas_draw_tile_link.cpp -- UCanvas::DrawTile, linked in as context
//
// The body follows the unit versus-vd-ff300. Retail calls it from many places, too many to inline;
// noinline stands for the callers this link does not have.
#include "../build.h"
#include "../object/native_class_types.h"
#include "canvas_constants.h"
#include "canvas_util.h"
#include "../core/output_device_includes.h"
#include "../engine/viewport_types.h"

__declspec(noinline) void UCanvas::DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL,
    FLOAT U, FLOAT V, FLOAT UL, FLOAT VL, FLOAT Z, FColor Color)
{
    Material = GetStyleMaterial(Material);
    FLOAT SY = (FLOAT)Viewport->SizeY;
    FLOAT SX = (FLOAT)Viewport->SizeX;
    FLOAT X1 = SX * X;
    FLOAT Y1 = SY * Y;
    FLOAT X2 = (X + XL) * SX;
    FLOAT Y2 = (Y + YL) * SY;
    const FLOAT ScaleX = 1.f / 640.f;
    const FLOAT ScaleY = 1.f / 480.f;
    pCanvasUtil->DrawTile(X1 * ScaleX, Y1 * ScaleY, X2 * ScaleX, Y2 * ScaleY, U, V, U + UL, V + VL,
        0.f, Material, Color);
}
