// versus_gui_image.cpp -- how an image control draws itself
#include "versus_gui_script_layout.h"

// UGUIImage::Draw
// BUG: for a stretched image the width comes from x2 even when x2 is not set: the test looks at y2.
void UGUIImage::Draw(UCanvas *Canvas)
{
    if (!bVisible || !Image)
        return;

    UGUIComponent::Draw(Canvas);
    Canvas->Style = ImageRenderStyle;
    Canvas->DrawColor = ImageColor;

    switch (ImageStyle) {
    case 0: {
        FLOAT U = x1 != -1 ? (FLOAT)x1 : 0.f;
        FLOAT V = y1 != -1 ? (FLOAT)y1 : 0.f;
        FLOAT UL = x2 == -1 ? Min(ActualWidth(), (FLOAT)Image->MaterialUSize()) : (FLOAT)(x2 - x1);
        FLOAT VL = y2 == -1 ? Min(ActualHeight(), (FLOAT)Image->MaterialVSize()) : (FLOAT)(y2 - y1);
        if (ImageAlign == 1)
            Canvas->DrawTile(Image, ActualLeft() - UL * 0.5f, ActualTop() - VL * 0.5f, UL, VL,
                U, V, UL, VL, 0.f, Canvas->DrawColor);
        else
            Canvas->DrawTile(Image, ActualLeft(), ActualTop(), UL, VL, U, V, UL, VL, 0.f,
                Canvas->DrawColor);
        break;
    }

    case 1:
        if (x1 < 0 && x2 < 0 && y1 < 0 && y2 < 0)
            Canvas->DrawTileStretched(Image, ActualLeft(), ActualTop(), ActualWidth(),
                ActualHeight());
        else {
            FLOAT U = x1 != -1 ? (FLOAT)x1 : 0.f;
            FLOAT V = y1 != -1 ? (FLOAT)y1 : 0.f;
            FLOAT UL = y2 == -1 ? Min(ActualWidth(), (FLOAT)Image->MaterialUSize())
                                : (FLOAT)(x2 - x1);
            FLOAT VL = y2 == -1 ? Min(ActualHeight(), (FLOAT)Image->MaterialVSize())
                                : (FLOAT)(y2 - y1);
            if (ImageAlign == 1)
                Canvas->DrawTile(Image, ActualLeft() - UL * 0.5f, ActualTop() - VL * 0.5f,
                    ActualWidth(), ActualHeight(), U, V, UL, VL, 0.f, Canvas->DrawColor);
            else
                Canvas->DrawTile(Image, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight(),
                    U, V, UL, VL, 0.f, Canvas->DrawColor);
        }
        break;

    case 2:
        if (x1 < 0 && x2 < 0 && y1 < 0 && y2 < 0)
            Canvas->DrawTileFull_102590(Image, ActualLeft(), ActualTop(), ActualWidth(),
                ActualHeight());
        else
            Canvas->DrawTile(Image, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight(),
                (FLOAT)x1, (FLOAT)y1, (FLOAT)(x2 - x1), (FLOAT)(y2 - y1), 0.f, Canvas->DrawColor);
        break;

    case 3:
        Canvas->DrawTileRect_102550(Image, ActualLeft(), ActualTop(), ActualWidth(),
            ActualHeight());
        break;

    case 4:
        Canvas->DrawTileAspect_102600(Image, ActualLeft(), ActualTop(), ActualWidth(),
            ActualHeight(), ImageAlign);
        break;
    }

    delegateOnDraw(Canvas);
}

// Scaffolding for the link, not part of the unit.
void Driver_Image(UGUIImage *Image, UCanvas *Canvas)
{
    Image->UGUIImage::Draw(Canvas);
}
