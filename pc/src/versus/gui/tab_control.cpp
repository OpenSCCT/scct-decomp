// Work item 0149: Versus RVA 0x15e9f0-0x15ef3f (UGUITabControl, UGUIMenuOption).
// Types follow gui/gui_classes.h, gui/bounds.c, gui/layout.c,
// and canvas/canvas_tiles.cpp.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"

enum EMenuState
{
    MSAT_Blurry   = 0,
    MSAT_Watched  = 1,
    MSAT_Focused  = 2,
    MSAT_Pressed  = 3,
    MSAT_Disabled = 4,
};

enum ETextAlign
{
    TXTA_Left   = 0,
    TXTA_Center = 1,
    TXTA_Right  = 2,
};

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

// UGUITabControl::Draw (RVA 0x15e9f0)
void UGUITabControl::Draw(UCanvas *Canvas)
{
    if (!bVisible)
        return;

    if (BackgroundStyle)
    {
        if (MenuState == MSAT_Focused && !FocusedControl)
            BackgroundStyle->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());
        else
            BackgroundStyle->Draw(Canvas, MSAT_Blurry, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());
    }

    if (BackgroundImage)
        Canvas->DrawTileScaleBound(BackgroundImage, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());

    for (INT i = 0; i < TabStack.Num(); i++)
    {
        if (TabStack(i) != ActiveTab)
        {
            TabStack(i)->MenuState = (TabStack(i) == Controller->ActiveControl) ? MSAT_Watched : MSAT_Blurry;
            TabStack(i)->SaveCanvasState(Canvas);
            TabStack(i)->Draw(Canvas);
            TabStack(i)->RestoreCanvasState(Canvas);
        }
    }

    if (ActiveTab)
    {
        ActiveTab->MenuState = FocusedControl ? MSAT_Pressed : MSAT_Focused;
        ActiveTab->SaveCanvasState(Canvas);
        ActiveTab->Draw(Canvas);
        ActiveTab->RestoreCanvasState(Canvas);
        ActiveTab->MyPanel->Draw(Canvas);
        ActiveTab->MenuState = MenuState;
    }
}

// UGUITabControl::UnderCursor (RVA 0x15eba0)
UGUIComponent *UGUITabControl::UnderCursor(FLOAT MouseX, FLOAT MouseY)
{
    UGUIComponent *tComp;

    if (ActiveTab)
    {
        tComp = ActiveTab->UnderCursor(MouseX, MouseY);
        if (tComp)
            return tComp;
        if (ActiveTab->MyPanel)
        {
            tComp = ActiveTab->MyPanel->UnderCursor(MouseX, MouseY);
            if (tComp)
                return tComp;
        }
    }

    for (INT i = TabStack.Num(); i > 0; i--)
    {
        tComp = TabStack(i - 1)->UnderCursor(MouseX, MouseY);
        if (tComp)
            return tComp;
    }

    return UGUIMultiComponent::UnderCursor(MouseX, MouseY);
}

// UGUIMenuOption::PreDraw (RVA 0x15ec50)
void UGUIMenuOption::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);

    if (!MyLabel || !MyComponent)
        return;

    if (bVerticalLayout)
    {
        if (CaptionWidth <= 1.0f)
            MyLabel->WinHeight = ActualHeight() * CaptionWidth;
        else
            MyLabel->WinHeight = CaptionWidth;

        MyLabel->WinTop = ActualTop();
        MyLabel->WinLeft = ActualLeft();
        MyLabel->WinWidth = ActualWidth();

        MyComponent->WinHeight = ActualHeight() - MyLabel->WinHeight;
        MyComponent->WinTop = ActualTop() + MyLabel->WinHeight;
        MyComponent->WinLeft = MyLabel->WinLeft;
        MyComponent->WinWidth = MyLabel->WinWidth;
        return;
    }

    if (CaptionWidth <= 1.0f)
        MyLabel->WinWidth = ActualWidth() * CaptionWidth;
    else
        MyLabel->WinWidth = CaptionWidth;

    MyLabel->WinHeight = ActualHeight();
    if (bLabelOnBottom)
        MyLabel->WinTop = ActualTop() + ActualHeight();
    else
        MyLabel->WinTop = ActualTop();

    MyComponent->WinHeight = ActualHeight();

    if (ComponentWidth > 0.0f)
        MyComponent->WinWidth = ComponentWidth;
    else if (!bSquare)
        MyComponent->WinWidth = ActualWidth() - MyLabel->WinWidth;
    else
        MyComponent->WinWidth = MyComponent->WinHeight;

    MyComponent->WinTop = ActualTop();

    if (bFlipped)
    {
        MyLabel->WinLeft = ActualLeft() + MyComponent->WinWidth;
        if (ComponentJustification == TXTA_Left)
            MyComponent->WinLeft = ActualLeft();
        else
            MyComponent->WinLeft = MyLabel->WinLeft - MyComponent->WinWidth;

        if (ComponentJustification == TXTA_Center)
        {
            MyComponent->WinLeft = ActualLeft();
            INT TextWidth = MyComponent->MyTextLength(Canvas);
            MyComponent->ComponentLeft = (MyComponent->WinWidth - TextWidth) * 0.5f;
        }
    }
    else
    {
        MyLabel->WinLeft = ActualLeft();
        if (ComponentJustification == TXTA_Left)
            MyComponent->WinLeft = ActualLeft() + MyLabel->WinWidth;
        else
            MyComponent->WinLeft = ActualLeft() + ActualWidth() - MyComponent->WinWidth;

        if (ComponentJustification == TXTA_Center)
        {
            MyComponent->WinLeft = ActualLeft() + MyLabel->WinWidth;
            INT TextWidth = MyComponent->MyTextLength(Canvas);
            MyComponent->ComponentLeft = (MyComponent->WinWidth - TextWidth) * 0.5f;
        }
    }
}

// Scaffolding for the link, not part of the unit: stand-in bodies for the two
// LTCG callees so LINK /LTCG assigns them retail's register calling conventions.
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

void UCanvas::DrawTileScaleBound(UMaterial *Mat, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL)
{
    if (Style)
    {
        FLOAT USize = (FLOAT)Mat->MaterialUSize();
        FLOAT VSize = (FLOAT)Mat->MaterialVSize();
        DrawTile(Mat, X, Y, XL, YL, 0, 0, USize, VSize, 0, DrawColor);
    }
}

void UGUIStyles::Draw(UCanvas *Canvas, BYTE MenuState, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height)
{
    if (MenuState > 5)
        return;
    if (delegateOnDraw(Canvas, MenuState, Left, Top, Width, Height))
        return;
    if (!Images[MenuState])
        return;

    FColor C;
    C.A = 255;
    if (MenuState == MSAT_Disabled)
        C.R = C.G = C.B = 64;
    else
        C.R = C.G = C.B = 128;
    Canvas->DrawColor = C;

    UMaterial *Mat = Images[MenuState];
    if (Mat)
    {
        FLOAT U = (FLOAT)Mat->MaterialUSize();
        FLOAT V = (FLOAT)Mat->MaterialVSize();
        Canvas->Style = RStyles[MenuState];
        Canvas->DrawColor = ImgColors[MenuState];
        switch (ImgStyle[MenuState])
        {
        case 0:
            {
                FColor W(128, 128, 128, 255);
                Canvas->DrawTile(Mat, Left, Top, U, V, 0, 0, U, V, 0, W);
            }
            break;
        case 1:
            Canvas->DrawTileStretched(Mat, Left, Top, Width, Height);
            break;
        case 2:
            Canvas->DrawTileScaleBound(Mat, Left, Top, Width, Height);
            break;
        }
    }
}
#pragma auto_inline(on)
