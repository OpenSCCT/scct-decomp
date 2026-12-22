// versus_gui_styles_link.cpp -- text drawing of the GUI styles, linked in as context
#include "versus_gui_script_layout.h"

// Retail keeps eventGetFont, TextSize and DrawText out of line, each with a register convention of
// its own that the linker chooses from the body.

// UGUIFont::eventGetFont
__declspec(noinline) UFont *UGUIFont::eventGetFont(INT XRes)
{
    struct { INT XRes; UFont *ReturnValue; } Parms;
    Parms.XRes = XRes;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(FName(NAME_GetFont), 0), &Parms, 0);
    return Parms.ReturnValue;
}

// UGUIStyles::TextSize
__declspec(noinline) void UGUIStyles::TextSize(UCanvas *Canvas, BYTE State, const TCHAR *Text,
    INT &XL, INT &YL)
{
    Canvas->Font = Fonts[State]->eventGetFont(Canvas->SizeX);
    if (Canvas->Font) {
        if (*Text == 0) {
            Canvas->StrLen(Canvas->Font, 1.f, 1.f, XL, YL, L"W");
            XL = 0;
        } else
            Canvas->StrLen(Canvas->Font, 1.f, 1.f, XL, YL, Text);
    }
}

// UGUIStyles::delegateOnDrawText
struct FGUIStyles_OnDrawText_Parms {
    UCanvas *Canvas;
    BYTE     State;
    FLOAT    Left, Top, Width, Height;
    BYTE     Align;
    FString  Text;
    BITFIELD ReturnValue;
};

UBOOL UGUIStyles::delegateOnDrawText(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top,
    FLOAT Width, FLOAT Height, BYTE Align, const FString &Text)
{
    FGUIStyles_OnDrawText_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.Canvas = Canvas;
    Parms.State = State;
    Parms.Left = Left;
    Parms.Top = Top;
    Parms.Width = Width;
    Parms.Height = Height;
    Parms.Align = Align;
    Parms.Text = Text;
    ProcessDelegate(FName(NAME_OnDrawText), &__OnDrawText__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

// UGUIStyles::DrawText
__declspec(noinline) void UGUIStyles::DrawText(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top,
    FLOAT Width, FLOAT Height, BYTE Just, const TCHAR *Text)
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
