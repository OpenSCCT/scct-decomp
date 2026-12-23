// w4_item_0139.cpp -- Versus GUI PreDraw and Draw methods (RVA 0x15b720-0x15ba2b)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "gui_controls.h"

// The name of the style's OnDrawText delegate; the retail table has no text at this index.
static const EName NAME_unk_ce75 = (EName)0xce75;

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appRound(FLOAT F)
{
    return (INT)floor(F + 0.5f);
}

inline INT appFloor(FLOAT F)
{
    return (INT)floor(F);
}

struct FGuid;
struct FStateFrame;
class UClass;
class UFunction;
class UCanvas;
class UFont;
class UMaterial;

enum eMenuState {
    MSAT_Blurry   = 0,
    MSAT_Watched  = 1,
    MSAT_Focused  = 2,
    MSAT_Pressed  = 3,
    MSAT_Disabled = 4
};

enum eTextAlign {
    TXTA_Left   = 0,
    TXTA_Center = 1,
    TXTA_Right  = 2
};

class UMaterial : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
};

#include "../canvas/canvas.h"

// UGUISessionInfoBox::PreDraw (RVA 0x15b720)
void UGUISessionInfoBox::PreDraw(UCanvas *Canvas)
{
    if (!bVisible)
        return;

    UGUIMultiComponent::PreDraw(Canvas);

    Controls(0)->WinTop    = ActualTop();
    Controls(0)->WinLeft   = ActualLeft();
    Controls(0)->WinWidth  = ActualWidth();
    Controls(0)->WinHeight = ActualHeight();

    Controls(1)->WinTop    = ActualTop();
    Controls(1)->WinLeft   = ActualLeft();
    Controls(1)->WinWidth  = ActualWidth();
    Controls(1)->WinHeight = 0.04f;
}

// UGUIMOTDInfoBox::PreDraw (RVA 0x15b7e0)
void UGUIMOTDInfoBox::PreDraw(UCanvas *Canvas)
{
    if (!bVisible)
        return;

    UGUIMultiComponent::PreDraw(Canvas);

    Controls(0)->WinLeft   = ActualLeft();
    Controls(0)->WinTop    = ActualTop();
    Controls(0)->WinWidth  = ActualWidth();
    Controls(0)->WinHeight = ActualHeight();

    Controls(1)->WinLeft   = ActualLeft();
    Controls(1)->WinTop    = ActualTop();
    Controls(1)->WinWidth  = ActualWidth();
    Controls(1)->WinHeight = 0.04f;

    Controls(2)->WinLeft   = ActualLeft() + 2.0f;
    Controls(2)->WinTop    = ActualTop() + Controls(1)->ActualHeight() + 2.0f;
    Controls(2)->WinWidth  = ActualWidth() - 4.0f;
    Controls(2)->WinHeight = ActualHeight() - Controls(1)->ActualHeight() - 4.0f;
}

// UGUIButton::Draw (RVA 0x15b930)
void UGUIButton::Draw(UCanvas *Canvas)
{
    if (!bVisible || !Style)
        return;

    UGUIComponent::Draw(Canvas);

    if (MenuState == MSAT_Watched || MenuState == MSAT_Focused)
        Style->Draw(Canvas, MSAT_Blurry, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());
    else
        Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());

    Style->DrawText(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight(),
                    TXTA_Center, *Caption);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void ExtPrepare(UCanvas *, UMaterial *);
void ExtTile(UCanvas *, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FColor);

struct UGUIFont_eventGetFont_Parms {
    INT    XRes;
    UFont *ReturnValue;
};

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

void UCanvas::DrawTileScaleBound(UMaterial *Mat, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL)
{
    if (Style) {
        FLOAT USize = (FLOAT)Mat->MaterialUSize();
        FLOAT VSize = (FLOAT)Mat->MaterialVSize();
        DrawTile(Mat, X, Y, XL, YL, 0, 0, USize, VSize, 0, DrawColor);
    }
}

UFont *UGUIFont::eventGetFont(INT XRes)
{
    UGUIFont_eventGetFont_Parms Parms;
    Parms.XRes = XRes;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_GetFont), &Parms);
    return Parms.ReturnValue;
}

UBOOL UGUIStyles::delegateOnDraw(UCanvas *Canvas, BYTE MenuState, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height)
{
    UGUIStyles_eventOnDraw_Parms Parms;
    Parms.Canvas = Canvas;
    Parms.MenuState = MenuState;
    Parms.Left = Left;
    Parms.Top = Top;
    Parms.Width = Width;
    Parms.Height = Height;
    Parms.ReturnValue = 0;
    ProcessDelegate(NAME_OnDraw, &__OnDraw__Delegate, &Parms);
    return Parms.ReturnValue;
}

UBOOL UGUIStyles::delegateOnDrawText(UCanvas *Canvas, BYTE MenuState, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height,
                                     BYTE Align, const FString &Text)
{
    UGUIStyles_eventOnDrawText_Parms Parms;
    Parms.Canvas = Canvas;
    Parms.MenuState = MenuState;
    Parms.Left = Left;
    Parms.Top = Top;
    Parms.Width = Width;
    Parms.Height = Height;
    Parms.Align = Align;
    Parms.Text = Text;
    Parms.ReturnValue = 0;
    ProcessDelegate(NAME_unk_ce75, &__OnDrawText__Delegate, &Parms);
    return Parms.ReturnValue;
}

void UGUIStyles::Draw(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height)
{
    if (State > 5)
        return;
    if (delegateOnDraw(Canvas, State, Left, Top, Width, Height))
        return;
    if (!Images[State])
        return;

    FColor Color;
    Color.A = 255;
    if (State == 4) {
        Color.R = Color.G = Color.B = 64;
    } else {
        Color.R = Color.G = Color.B = 128;
    }
    Canvas->DrawColor = Color;

    UMaterial *Img = Images[State];
    if (!Img)
        return;
    FLOAT mW = (FLOAT)Img->MaterialUSize();
    FLOAT mH = (FLOAT)Img->MaterialVSize();
    Canvas->Style = RStyles[State];
    Canvas->DrawColor = ImgColors[State];
    switch (ImgStyle[State]) {
    case 0: {
        FColor C;
        C.B = C.G = C.R = 128;
        C.A = 255;
        Canvas->DrawTile(Img, Left, Top, mW, mH, 0.0f, 0.0f, mW, mH, 0.0f, C);
        break;
    }
    case 1:
        Canvas->DrawTileStretched(Img, Left, Top, Width, Height);
        break;
    case 2:
        Canvas->DrawTileScaleBound(Img, Left, Top, Width, Height);
        break;
    }
}

void UGUIStyles::DrawText(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height,
                          BYTE Just, const TCHAR *Text)
{
    BYTE OldStyle = Canvas->Style;
    FColor OldColor = Canvas->DrawColor;
    UFont *OldFont = Canvas->Font;

    Left = (FLOAT)appRound(Left);
    Top = (FLOAT)appRound(Top);
    Width = (FLOAT)appRound(Width);
    Height = (FLOAT)appRound(Height);

    if (State > 5 || !Fonts[State])
        return;

    if (delegateOnDrawText(Canvas, State, Left, Top, Width, Height, Just, Text))
        return;

    Canvas->Style = RStyles[State];
    Canvas->DrawColor = FontColors[State];
    Canvas->Font = Fonts[State]->eventGetFont(Canvas->SizeX);

    if (CheckTRCButton)
        Just += 10;

    if (Canvas->Font)
        Canvas->DrawTextJustified(Just, Left, Top, Left + Width, Top + Height, Text);

    Canvas->Style = OldStyle;
    Canvas->DrawColor = OldColor;
    Canvas->Font = OldFont;
}
#pragma auto_inline(on)

void Driver_15b930()
{
    UGUIButton Btn;
    Escape(&Btn);
}
