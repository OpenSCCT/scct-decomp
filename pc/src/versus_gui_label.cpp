// versus_gui_label.cpp -- UGUILabel::Draw
//
// Member names and offsets are those the script packages record for GUI.GUILabel.
#include "versus_gui_script_layout.h"


// FAKEMATCH: the original is the array template's own destructor (0xc5f0), which retail calls here
template<> __declspec(noinline) TArray<FString>::~TArray()
{
    Remove(0, ArrayNum);
}

// Rounds to the nearest whole number, which stays a float. The name is invented.
inline FLOAT Round(FLOAT Value)
{
    return (FLOAT)floor(Value + 0.5f);
}

// UGUILabel::Draw: one line placed by the alignment, or the caption wrapped into the client area
void UGUILabel::Draw(UCanvas *Canvas)
{
    if (!bVisible)
        return;

    UGUIComponent::Draw(Canvas);

    UFont *Font;
    if (Style)
        Font = Style->Fonts[0]->eventGetFont(Canvas->SizeX);
    else {
        UGUIFont *MenuFont = Controller->eventGetMenuFont(TextFont);
        if (!MenuFont)
            return;
        Font = MenuFont->eventGetFont(Canvas->SizeX);
        if (!Font)
            return;
    }
    Canvas->Font = Font;

    FLOAT Decal = DecalY;
    if (Decal < 1.0)
        Decal = Canvas->SizeY * Decal;

    if (!bTransparent) {
        if (!Style)
            Canvas->DrawTile(Controller->DefaultPens[0], ActualLeft(), ActualTop(), ActualWidth(),
                ActualHeight(), 0.f, 0.f, 32.f, 32.f, 0.f, BackColor);
        else
            Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(),
                ActualHeight());
    }

    if (!bMultiLine) {
        FLOAT X = ActualLeft();
        FLOAT Y = ActualTop();
        FLOAT Width = ActualWidth();
        FLOAT Height = ActualHeight();
        if (!Style) {
            Canvas->DrawColor = TextColor;
            Canvas->Style = TextStyle;
            Canvas->DrawTextJustified(TextAlign + 10, (FLOAT)appRound(X),
                (FLOAT)appRound(Y + Decal), (FLOAT)appRound(X + Width),
                (FLOAT)appRound(Y + Height), *Caption);
        } else
            Style->DrawText(Canvas, MenuState, X, Y + Decal, Width, Height, TextAlign, *Caption);
        return;
    }

    TArray<FString> Lines;
    FLOAT X = ClientBounds[0];
    FLOAT Y = ClientBounds[1];
    FLOAT Width = ClientBounds[2] - ClientBounds[0];
    FLOAT Bottom = ClientBounds[3];
    INT XL, YL;
    Canvas->StrLen(0, 1.f, 1.f, XL, YL, L"W");

    if (wcschr(*Caption, '\\')) {
        TCHAR Text[1024];
        appStrcpy(Text, *Caption);
        Canvas->ReplaceTextTokens(Text);
        UCanvas::WrapStringToArray(Canvas, Text, &Lines, Width, 0, '|');
    } else
        UCanvas::WrapStringToArray(Canvas, *Caption, &Lines, Width, 0, '|');

    if (!Style) {
        Canvas->DrawColor = TextColor;
        Canvas->Style = TextStyle;
        for (INT i = 0; i < Lines.Num(); i++) {
            INT Align = TextAlign;
            if (i == Lines.Num() - 1 && Align == 3)
                Align = 0;
            const TCHAR *Line = *Lines(i);
            FLOAT LineBottom = Round(Y + YL + Decal);
            FLOAT Right = Round(X + Width);
            FLOAT Top = Round(Y);
            FLOAT Left = Round(X);
            Canvas->DrawTextJustified(Align + 10, (FLOAT)(INT)Left, (FLOAT)(INT)Top,
                (FLOAT)(INT)Right, (FLOAT)(INT)LineBottom, Line);
            Y += YL;
            if (Y + YL >= Bottom)
                break;
        }
    } else {
        Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(), ActualWidth(), ActualHeight());
        for (INT i = 0; i < Lines.Num(); i++) {
            INT Align = TextAlign;
            if (i == Lines.Num() - 1 && Align == 3)
                Align = 0;
            Style->DrawText(Canvas, MenuState, X, Y + Decal, Width, (FLOAT)YL, Align, *Lines(i));
            Y += YL;
            if (Y + YL >= Bottom)
                break;
        }
    }
}
