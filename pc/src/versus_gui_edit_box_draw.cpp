// versus_gui_edit_box_draw.cpp -- UGUIEditBox::Draw
//
// Member names and offsets are those the script packages record for GUI.GUIEditBox.
#include "versus_gui_script_layout.h"

extern "C" double __cdecl fabs(double Value);
#pragma intrinsic(fabs)

// The absolute value
inline FLOAT Abs(FLOAT Value)
{
    return (FLOAT)fabs(Value);
}

enum { TXTA_Center = 1 };
enum { STY_Alpha = 5 };

// UGUIEditBox::Draw: the part of the text that keeps the caret in view, and the caret or the
// selection behind it
void UGUIEditBox::Draw(UCanvas *Canvas)
{
    if (!bVisible || !Style)
        return;

    UGUIButton::Draw(Canvas);
    UpdateBounds();

    FString Text;
    FString VisText;
    Text = TextStr;
    if (bMaskText && Text.Len() > 0)
        for (INT i = 0; i < Text.Len(); i++)
            ((TCHAR *)Text.Data)[i] = *L"#";

    INT OldClipX = (INT)Canvas->ClipX;
    INT OldClipY = (INT)Canvas->ClipY;
    Canvas->DrawColor = Style->FontColors[MenuState];
    INT Width = (INT)(ClientBounds[2] - ClientBounds[0]);
    INT XL, YL;

    if (Text.Len() != LastLength || CaretPos != LastCaret) {
        if (CaretPos <= FirstVis)
            FirstVis = Max(0, CaretPos - 1);
        else {
            VisText = Text.Mid(FirstVis, CaretPos - FirstVis);
            Style->TextSize(Canvas, MenuState, *VisText, XL, YL);
            while (XL > Width && FirstVis < Text.Len()) {
                FirstVis++;
                VisText = Text.Mid(FirstVis, CaretPos - FirstVis);
                Style->TextSize(Canvas, MenuState, *VisText, XL, YL);
            }
        }
    }
    LastLength = Text.Len();
    if (bReadOnly)
        FirstVis = 0;
    VisText = Text.Mid(FirstVis, Text.Len() - FirstVis);

    if (!bReadOnly && bHasFocus) {
        if (FirstVis != CaretPos && VisText.Len() != 0) {
            FString BeforeCaret = VisText.Mid(0, CaretPos - FirstVis);
            Style->TextSize(Canvas, MenuState, *BeforeCaret, XL, YL);
        } else {
            Style->TextSize(Canvas, MenuState, L"W", XL, YL);
            XL = 0;
            bAllSelected = 0;
        }

        FLOAT Y = (ActualTop() + (ActualHeight() * 0.5f)) - (YL / 2) + 1.f;
        Canvas->Style = STY_Alpha;
        if (CaptionJustification == TXTA_Center) {
            if (bAllSelected) {
                FLOAT SelectedWidth = (FLOAT)XL;
                FLOAT X = (ActualWidth() - SelectedWidth) * 0.5f + ActualLeft();
                Canvas->DrawTile(Controller->DefaultPens[0], X, Y, SelectedWidth, (FLOAT)YL,
                    0.f, 0.f, 3.f, 1.f, 0.f,
                    FColor(128, 128, 128, (BYTE)(Controller->CursorFade * 0.5f)));
            } else {
                INT TextXL, TextYL;
                Style->TextSize(Canvas, MenuState, *VisText, TextXL, TextYL);
                FLOAT X = (ActualWidth() - TextXL) * 0.5f;
                if (X < 0.f)
                    X = 0.f;
                X += ActualLeft();
                Canvas->DrawTile(Controller->DefaultPens[0], X + XL, Y, 3.f, (FLOAT)YL,
                    0.f, 0.f, 3.f, 1.f, 0.f,
                    FColor(128, 128, 128, (BYTE)Controller->CursorFade));
            }
        } else {
            if (bAllSelected)
                Canvas->DrawTile(Controller->DefaultPens[0], ClientBounds[0], Y, (FLOAT)XL,
                    (FLOAT)YL, 0.f, 0.f, 3.f, 1.f, 0.f,
                    FColor(128, 128, 128, (BYTE)(Controller->CursorFade * 0.5f)));
            else
                Canvas->DrawTile(Controller->DefaultPens[0], ClientBounds[0] + XL, Y, 3.f,
                    (FLOAT)YL, 0.f, 0.f, 3.f, 1.f, 0.f,
                    FColor(128, 128, 128, (BYTE)Controller->CursorFade));
        }
    }

    if (Abs(ComponentLeft) > 0.01f)
        ClientBounds[0] -= Style->BorderOffsets[0];
    Canvas->CurX = ClientBounds[0] + ComponentLeft;
    Canvas->CurY = Bounds[1] + 1.f;
    Canvas->ClipX = ClientBounds[2];
    Canvas->ClipY = Bounds[3];
    Style->DrawText(Canvas, MenuState, ClientBounds[0] + ComponentLeft, Bounds[1] + 1.f,
        ClientBounds[2] - ClientBounds[0], Bounds[3] - Bounds[1], CaptionJustification, *VisText);
    Canvas->ClipX = (FLOAT)OldClipX;
    Canvas->ClipY = (FLOAT)OldClipY;

    // Retail reads this flag word last and nothing depends on it; which flag it tests is a guess.
    if (!bHasFocus)
        return;
}
