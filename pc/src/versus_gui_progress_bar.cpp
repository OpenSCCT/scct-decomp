// versus_gui_progress_bar.cpp -- UGUIProgressBar::Draw
//
// Member names and offsets are those the script packages record for GUI.GUIProgressBar.
#include "versus_gui_script_layout.h"

enum { STY_Normal = 1 };

extern const TCHAR EmptyText[];     // L"", shared with the rest of the program

// The characters of a string. FString::operator* of the header would place its own L"" among the
// unpooled literals of this file. The name is invented.
inline const TCHAR *TextOf(const FString &String)
{
    return String.Num() ? (const TCHAR *)String.Data : EmptyText;
}

// GUI.GUIProgressBar
class UGUIProgressBar : public UGUIComponent {
public:
    virtual void Draw(UCanvas *Canvas);

    UMaterial *BarBack;             // 0x190
    UMaterial *BarTop;              // 0x194
    FColor     BarColor;            // 0x198
    FLOAT      Low;                 // 0x19c
    FLOAT      High;                // 0x1a0
    FLOAT      Value;               // 0x1a4
    FLOAT      CaptionWidth;        // 0x1a8: a share of the width below 1, else units
    BYTE       CaptionAlign;        // 0x1ac
    BYTE       ValueRightAlign;     // 0x1ad
    FString    Caption;             // 0x1b0
    FString    FontName;            // 0x1bc
    FString    ValueFontName;       // 0x1c8
    FLOAT      GraphicMargin;       // 0x1d4
    FLOAT      ValueRightWidth;     // 0x1d8: as CaptionWidth
    BITFIELD   bShowLow : 1;        // 0x1dc
    BITFIELD   bShowHigh : 1;
    BITFIELD   bShowValue : 1;
    INT        NumDecimals;         // 0x1e0
};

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
                                  TextOf(Caption));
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
                                  Top + Height, TextOf(Text));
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
