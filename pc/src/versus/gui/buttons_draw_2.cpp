// Work item 0141: Versus RVA 0x15bda0, UGUIVertScrollButton::Draw (LTCG).
// UCanvas tile helpers and UGUIComponent/UGUIVertScrollButton layouts follow
// published Versus units (gui/gui_classes.h, gui/bounds.c,
// canvas/canvas_tiles_draw_tile_stretched.cpp, canvas/canvas_tiles.cpp).

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../object/object_unmerged.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);
inline INT appFloor(FLOAT F) { return (INT)floor(F); }

template<class T> inline T Min(const T A, const T B)
{
    return (A <= B) ? A : B;
}

class UMaterial
{
public:
    virtual void Vf00(); virtual void Vf04(); virtual void Vf08(); virtual void Vf0c();
    virtual void Vf10(); virtual void Vf14(); virtual void Vf18(); virtual void Vf1c();
    virtual void Vf20(); virtual void Vf24(); virtual void Vf28(); virtual void Vf2c();
    virtual void Vf30(); virtual void Vf34(); virtual void Vf38(); virtual void Vf3c();
    virtual void Vf40(); virtual void Vf44(); virtual void Vf48(); virtual void Vf4c();
    virtual void Vf50(); virtual void Vf54(); virtual void Vf58(); virtual void Vf5c();
    virtual void Vf60(); virtual void Vf64();
    virtual INT MaterialUSize();   // 0x68
    virtual INT MaterialVSize();   // 0x6c
};

#include "../canvas/canvas.h"
#include "gui_controls.h"

// UGUIVertScrollButton::Draw (Versus RVA 0x15bda0)
void UGUIVertScrollButton::Draw(UCanvas *Canvas)
{
    if (!bVisible)
        return;

    UGUIButton::Draw(Canvas);

    if (!Graphic)
        return;

    if (bCheckBox && !bChecked)
        return;

    FLOAT UL, VL;
    if (TexWidth && TexHeight)
    {
        UL = (FLOAT)TexWidth;
        VL = (FLOAT)TexHeight;
    }
    else
    {
        UL = (FLOAT)Graphic->MaterialUSize();
        VL = (FLOAT)Graphic->MaterialVSize();
    }

    Canvas->DrawColor = Style->ImgColors[MenuState];

    FLOAT W, H, Left, Top;
    if (bClientBound)
    {
        W = ClientBounds[2] - ClientBounds[0];
        H = ClientBounds[3] - ClientBounds[1];
        Left = ClientBounds[0];
        Top = ClientBounds[1];
    }
    else
    {
        W = ActualWidth();
        H = ActualHeight();
        Left = ActualLeft();
        Top = ActualTop();
    }

    FLOAT DrawW = Min(W, UL);
    FLOAT DrawH = Min(H, VL);

    if (Position == 1)
    {
        if (!UpButton)
        {
            Canvas->DrawTile(Graphic, Left + (W - DrawW) * 0.5f, Top + (H - DrawH) * 0.5f,
                             DrawW, DrawH, (FLOAT)TexLeft, (FLOAT)TexTop, UL, VL, 0.f, Canvas->DrawColor);
        }
        else
        {
            Canvas->DrawTile(Graphic, Left + (W - DrawW) * 0.5f, Top + (H - DrawH) * 0.5f,
                             DrawW, DrawH, (FLOAT)TexLeft, VL - (FLOAT)TexTop, UL, -VL, 0.f, Canvas->DrawColor);
        }
    }
    else if (Position == 3)
    {
        Canvas->DrawTileStretched(Graphic, Left, Top, W, H);
    }
    else if (Position == 2)
    {
        if (!UpButton)
        {
            Canvas->DrawTileScaleBound(Graphic, Left, Top, W, H);
        }
        else
        {
            Canvas->DrawTile(Graphic, Left, Top, W, H, 0.f, VL, UL, -VL, 0.f, Canvas->DrawColor);
        }
    }
    else if (Position == 4)
    {
        Canvas->DrawTileBound(Graphic, Left, Top, W, H);
    }
    else
    {
        Canvas->DrawTile(Graphic, Left, Top, DrawW, DrawH, 0.f, 0.f, DrawW, DrawH, 0.f, Canvas->DrawColor);
    }
}

// ---------------------------------------------------------------------------
// Scaffolding for the link, not part of the unit: stand-in bodies for the
// UCanvas LTCG callees so the linker reproduces their retail register
// conventions, and a driver rooting UGUIVertScrollButton::Draw.
void Escape(void *);
void ExtPrepare(UCanvas *, UMaterial *);
void ExtTile(UCanvas *, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FColor);

#pragma auto_inline(off)
void UCanvas::DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL,
                       FLOAT U, FLOAT V, FLOAT UL, FLOAT VL, FLOAT Z, FColor Color)
{
    ExtPrepare(this, Material);
    ExtTile(this, X, Y, XL, YL, U, V, UL, VL, Z, Color);
    ExtPrepare(this, 0);
}

void UCanvas::DrawTileStretched(UMaterial *Mat, FLOAT Left, FLOAT Top, FLOAT AWidth, FLOAT AHeight)
{
    CurX = Left;
    CurY = Top;
    if (!Mat || !Style)
        return;

    FLOAT mW = (FLOAT)Mat->MaterialUSize();
    FLOAT mH = (FLOAT)Mat->MaterialVSize();
    FLOAT MidX = (FLOAT)appFloor(mW * 0.5f);
    FLOAT MidY = (FLOAT)appFloor(mH * 0.5f);
    FLOAT SmallTileW = AWidth - mW;
    FLOAT SmallTileH = AHeight - mH;
    FLOAT fX, fY;

    if (mW < AWidth) {
        fX = MidX;
        if (mH > AHeight)
            fY = AHeight * 0.5f;
        else
            fY = MidY;
        DrawTile(Mat, CurX + fX, CurY, SmallTileW, fY, fX, 0, 1.f, fY, 0, DrawColor);
        DrawTile(Mat, CurX + fX, CurY + AHeight - fY, SmallTileW, fY, fX, mH - fY, 1.f, fY, 0, DrawColor);
    } else
        fX = AWidth * 0.5f;

    if (mH < AHeight) {
        fY = MidY;
        DrawTile(Mat, CurX, CurY + fY, fX, SmallTileH, 0, fY, fX, 1.f, 0, DrawColor);
        DrawTile(Mat, CurX + AWidth - fX, CurY + fY, fX, SmallTileH, mW - fX, fY, fX, 1.f, 0, DrawColor);
    } else
        fY = AHeight * 0.5f;

    if (mH < AHeight && mW < AWidth)
        DrawTile(Mat, CurX + fX, CurY + fY, SmallTileW, SmallTileH, fX, fY, 1.f, 1.f, 0, DrawColor);

    DrawTile(Mat, CurX, CurY, fX, fY, 0, 0, fX, fY, 0, DrawColor);
    DrawTile(Mat, CurX + AWidth - fX, CurY, fX, fY, mW - fX, 0, fX, fY, 0, DrawColor);
    DrawTile(Mat, CurX, CurY + AHeight - fY, fX, fY, 0, mH - fY, fX, fY, 0, DrawColor);
    DrawTile(Mat, CurX + AWidth - fX, CurY + AHeight - fY, fX, fY, mW - fX, mH - fY, fX, fY, 0, DrawColor);
}

void UCanvas::DrawTileBound(UMaterial *Mat, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL)
{
    if (Style)
        DrawTile(Mat, X, Y, XL, YL, 0, 0, XL, YL, 0, DrawColor);
}

void UCanvas::DrawTileScaleBound(UMaterial *Mat, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL)
{
    if (Style)
    {
        FLOAT USize = (FLOAT)Mat->MaterialUSize();
        FLOAT VSize = (FLOAT)Mat->MaterialVSize();
        DrawTile(Mat, X, Y, XL, YL, 0, 0, USize, VSize, 0, DrawColor);
    }
}
#pragma auto_inline(on)

void Driver_15bda0(UGUIVertScrollButton *Btn, UCanvas *C)
{
    UGUIVertScrollButton Obj;
    Escape(&Obj);
    Btn->UGUIVertScrollButton::Draw(C);
}
