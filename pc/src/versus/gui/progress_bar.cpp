// progress_bar.cpp -- UGUIProgressBar::Draw
#include "script_layout.h"
#include "gui_controls.h"

enum { STY_Normal = 1 };

// UGUIProgressBar::Draw: the caption, the value beside it, then the bar between them
void UGUIProgressBar::Draw(UCanvas *Canvas)
{
    if (!bVisible)
        return;
    UGUIComponent::Draw(Canvas);

    FLOAT Left = ActualLeft();
    FLOAT Width = ActualWidth();
    FLOAT Top = ActualTop();
    FLOAT Height = ActualHeight();

    if (CaptionWidth > 0.0 && Width > 0.f) {
        FLOAT TextWidth = CaptionWidth;
        if (TextWidth < 1.0)
            TextWidth *= Width;
        if (TextWidth > Width)
            TextWidth = Width;
        UGUIFont *MenuFont = Controller->eventGetMenuFont(FontName);
        if (MenuFont)
            Canvas->Font = MenuFont->eventGetFont(Canvas->SizeX);
        Canvas->DrawTextJustified(CaptionAlign, Left, Top, Left + TextWidth, Top + Height,
                                  *Caption);
        Left += TextWidth;
        Width -= TextWidth;
    }

    if ((bShowHigh || bShowValue) && ValueRightWidth > 0.0 && Width > 0.0) {
        FLOAT TextWidth = ValueRightWidth;
        FString Text;
        if (TextWidth < 1.0)
            TextWidth *= Width;
        if (TextWidth > Width)
            TextWidth = Width;
        if (bShowValue && bShowHigh)
            Text = FString::Printf(L"%0.0f/%0.0f", Value, High);
        else if (bShowValue)
            Text = FString::Printf(L"%0.0f", Value);
        else
            Text = FString::Printf(L"%0.0f", High);
        Canvas->DrawTextJustified(ValueRightAlign, Left + Width - TextWidth, Top, Left + Width,
                                  Top + Height, *Text);
        Width -= TextWidth;
    }

    if (Width > GraphicMargin) {
        Width -= GraphicMargin;
        Left += GraphicMargin * 0.5f;
    }

    Canvas->DrawColor = FColor(128, 128, 128, 255);
    if (Width > 0.0 && BarBack)
        Canvas->DrawTileStretched(BarBack, Left, Top, Width, Height);
    if (Width > 0.0 && BarTop && Value > Low) {
        Canvas->Style = STY_Normal;
        Canvas->DrawColor = BarColor;
        Canvas->DrawTileStretched(BarTop, Left, Top, Width * (Value / High), Height);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ProgressBar(UGUIProgressBar *Bar, UCanvas *Canvas)
{
    Bar->UGUIProgressBar::Draw(Canvas);
}
