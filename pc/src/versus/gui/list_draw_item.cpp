// list_draw_item.cpp -- Versus GUI list item drawing (UGUIList::DrawItem)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "gui_controls.h"

extern "C" __declspec(dllimport) double __cdecl floor(double X);
extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buf, unsigned int Count,
                                                         const TCHAR *Fmt, char *Args);

// appRound
inline INT appRound(FLOAT F)
{
    return (INT)floor(F + 0.5f);
}

struct FGuid;

class UFunction;
class UFont;

#include "../canvas/canvas.h"

struct UGUIFont_eventGetFont_Parms {
    INT    XRes;
    UFont *ReturnValue;
};

// UGUIList::DrawItem (UGUIList vtable slot 44)
void UGUIList::DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT W, FLOAT H)
{
    Style->DrawText(Canvas, MenuState, X, Y, W, H, TextAlign, *Elements(Item).Item);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

// UCanvas::DrawTextJustified
void __cdecl UCanvas::DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
                                        const TCHAR *Fmt, ...)
{
    TCHAR Buffer[4096];
    char *Args = (char *)&Fmt + sizeof(Fmt);
    _vsnwprintf(Buffer, 4096, Fmt, Args);
    INT XL = 0, YL = 0;
    CurX = 0.0f;
    CurY = 0.0f;
    StrLen(Font, 1.0f, 1.0f, XL, YL, Buffer);
    CurY = (Y2 - Y1) * 0.5f - (FLOAT)(YL / 2);
    if (Justification == 0)
        CurX = X1;
    else if (Justification == 1)
        CurX = X2 - XL;
}

// UGUIFont::eventGetFont
UFont *UGUIFont::eventGetFont(INT XRes)
{
    UGUIFont_eventGetFont_Parms Parms;
    Parms.XRes = XRes;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(FName(NAME_GetFont)), &Parms);
    return Parms.ReturnValue;
}

// UGUIStyles::eventOnDrawText
UBOOL UGUIStyles::delegateOnDrawText(UCanvas *Canvas, BYTE MenuState, FLOAT Left, FLOAT Top,
                                  FLOAT Width, FLOAT Height, BYTE Align, const FString &Text)
{
    UGUIStyles_eventOnDrawText_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.Canvas = Canvas;
    Parms.MenuState = MenuState;
    Parms.Left = Left;
    Parms.Top = Top;
    Parms.Width = Width;
    Parms.Height = Height;
    Parms.Align = Align;
    Parms.Text = Text;
    ProcessEvent(FindFunctionChecked(FName(0xd19d)), &Parms);
    return Parms.ReturnValue;
}

// UGUIStyles::DrawText
void UGUIStyles::DrawText(UCanvas *Canvas, BYTE MenuState, FLOAT Left, FLOAT Top, FLOAT Width,
                          FLOAT Height, BYTE Align, const TCHAR *Text)
{
    BYTE   OldStyle = Canvas->Style;
    FColor OldColor = Canvas->DrawColor;
    UFont *OldFont  = Canvas->Font;

    Left   = (FLOAT)appRound(Left);
    Top    = (FLOAT)appRound(Top);
    Width  = (FLOAT)appRound(Width);
    Height = (FLOAT)appRound(Height);

    if (MenuState > 5)
        return;

    if (!Fonts[MenuState])
        return;

    if (delegateOnDrawText(Canvas, MenuState, Left, Top, Width, Height, Align, FString(Text)))
        return;

    Canvas->Style = RStyles[MenuState];
    Canvas->DrawColor = FontColors[MenuState];
    UFont *Font   = Fonts[MenuState]->eventGetFont(Canvas->SizeX);
    Canvas->Font  = Font;

    if (CheckTRCButton)
        Align += 10;

    if (Font)
        Canvas->DrawTextJustified(Align, Left, Top, Left + Width, Top + Height, Text);

    Canvas->Style = OldStyle;
    Canvas->DrawColor = OldColor;
    Canvas->Font  = OldFont;
}

void Driver_15e000(UGUIList *List, UCanvas *Canvas, UGUIFont *GF, UGUIStyles *St,
                   const FString &S, INT N, FLOAT A, FLOAT B, FLOAT C, FLOAT D)
{
    UGUIList Local;
    Escape(&Local);
    if (N == 1)
        Escape(GF->eventGetFont(N));
    else if (N == 2)
        Escape((void *)St->delegateOnDrawText(Canvas, (BYTE)N, A, B, C, D, (BYTE)N, S));
    else if (N == 3)
        Canvas->DrawTextJustified((BYTE)N, A, B, C, D, *S);
    else if (N == 4)
        St->DrawText(Canvas, (BYTE)N, A, B, C, D, (BYTE)N, *S);
    else
        List->DrawItem(Canvas, N, A, B, C, D);
}
