// echelon_canvas_tiles.cpp -- UECanvas: a part of a material at the pen, and the text of the display in its language
#include "../../core/app_text.h"
#include "../../script/script_frame.h"
#include "../../actor/actor.h"
#include "echelon_canvas_methods.h"

// UECanvas::LocalizeHud (0x3321c0): a text of the display in the language of the player. The name is invented.
const TCHAR *UECanvasMethods::LocalizeHud(const TCHAR *Key)
{
    return Localize(L"HUD", Key, L"Localization\\HUD", 0, 0, 1);
}

// UECanvas::execDraw3DLine (0x3325b0): reads its parameters and does nothing. The name comes from the native table.
void UECanvas::execDraw3DLine(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Start);
    P_GET_VECTOR(End);
    FColor Color(255, 255, 255, 255);
    Stack.Step(Stack.Object, &Color);
    P_FINISH;
}

// UECanvas::DrawTileAtPen (0x332bc0): draws a part of a material and moves the pen, as execDrawTile of the base does.
void UECanvasMethods::DrawTileAtPen(UMaterial *Material, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V, FLOAT UL, FLOAT VL)
{
    if (!Material)
        return;
    if (Style != STY_None)
        DrawTile(Material, OrgX + CurX, OrgY + CurY, XL, YL, U, V, UL, VL, Z, DrawColor.Plane(),
            FPlane(0.0f, 0.0f, 0.0f, 0.0f));
    CurX += SpaceX + XL;
    CurYL = Max(CurYL, YL);
}

// UECanvas::DrawPatternAtPen (0x332db0): the same code as DrawTileAtPen. Nothing calls it; the name is invented.
void UECanvasMethods::DrawPatternAtPen(UMaterial *Material, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V, FLOAT UL, FLOAT VL)
{
    if (!Material)
        return;
    if (Style != STY_None)
        DrawTile(Material, OrgX + CurX, OrgY + CurY, XL, YL, U, V, UL, VL, Z, DrawColor.Plane(),
            FPlane(0.0f, 0.0f, 0.0f, 0.0f));
    CurX += SpaceX + XL;
    CurYL = Max(CurYL, YL);
}
