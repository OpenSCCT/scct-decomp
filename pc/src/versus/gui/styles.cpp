// Work item 0130: Versus RVA 0x158b50-0x158e8e
// UGUIStyles::DrawText, UGUIStyles::TextSize, UGUIComponent::PreDraw, UGUIMultiPageLabel::Draw

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../engine/interactions.h"
#include "../canvas/font.h"
#include "gui_controls.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appRound(FLOAT F)
{
    return (INT)floor(F + 0.5f);
}

class UFunction;
class UCanvas;

class UViewport
{
public:
    BYTE unk_00[0xa0];
    INT SizeX;
    INT SizeY;
};

class UClient
{
public:
    BYTE unk_00[0x2c];
    TArray<UViewport *> Viewports;
};

#include "../canvas/canvas.h"

struct UGUIFont_eventGetFont_Parms
{
    INT XRes;
    UFont *ReturnValue;
};

// Real body of UGUIFont::eventGetFont (RVA 0x1644d0) so LTCG sees its custom
// calling convention (this in ESI, XRes in EAX) when kept out of line.
UFont *UGUIFont::eventGetFont(INT XRes)
{
    UGUIFont_eventGetFont_Parms Parms;
    Parms.XRes = XRes;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_GetFont), &Parms);
    return Parms.ReturnValue;
}

struct UGUIComponent_eventOnPreDraw_Parms
{
    UCanvas *Canvas;
    UBOOL ReturnValue;
};

// 0x158b50: UGUIStyles::DrawText
void UGUIStyles::DrawText(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height, BYTE Just, const TCHAR *Text)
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
    {
        Canvas->DrawTextJustified(Just, Left, Top, Left + Width, Top + Height, Text);
    }

    Canvas->Style = OldStyle;
    Canvas->DrawColor = OldColor;
    Canvas->Font = OldFont;
}

// 0x158d20: UGUIStyles::TextSize
void UGUIStyles::TextSize(UCanvas *Canvas, BYTE State, const TCHAR *Test, INT &XL, INT &YL)
{
    Canvas->Font = Fonts[State]->eventGetFont(Canvas->SizeX);
    if (Canvas->Font)
    {
        if (*Test == 0)
        {
            Canvas->StrLen(Canvas->Font, 1.0f, 1.0f, XL, YL, L"W");
            XL = 0;
        }
        else
        {
            Canvas->StrLen(Canvas->Font, 1.0f, 1.0f, XL, YL, Test);
        }
    }
}

// 0x158db0: UGUIComponent::PreDraw
void UGUIComponent::PreDraw(UCanvas *Canvas)
{
    UpdateBounds();
    if (__OnPreDraw__Delegate.Object && !__OnPreDraw__Delegate.Object->IsPendingKill())
    {
        delegateOnPreDraw(Canvas);
    }
}

// 0x158e10: UGUIComponent::Draw
void UGUIComponent::Draw(UCanvas *Canvas)
{
    if (!bVisible)
        return;

    Canvas->CurX = ActualLeft();
    Canvas->CurY = ActualTop();

    if (Style)
    {
        Canvas->DrawColor = Style->FontColors[MenuState];
        Canvas->Style = Style->RStyles[MenuState];
        if (Style->Fonts[MenuState])
            Canvas->Font = Style->Fonts[MenuState]->eventGetFont(Controller->Master->Client->Viewports(0)->SizeX);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void UCanvas::StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text)
{
    XL = 0;
    YL = 0;
    if (!InFont)
    {
        InFont = Font;
        if (!InFont)
            return;
    }
    if (!*Text)
        return;
    for (const TCHAR *P = Text; *P; ++P)
    {
        TCHAR Ch = *P;
        if (InFont->IsRemapped)
        {
            INT Idx = InFont->CharRemap.Hash[Ch & (InFont->CharRemap.HashCount - 1)];
            TCHAR *Found = 0;
            while (Idx != -1)
            {
                if (InFont->CharRemap.Pairs(Idx).Key == Ch)
                {
                    Found = &InFont->CharRemap.Pairs(Idx).Value;
                    break;
                }
                Idx = InFont->CharRemap.Pairs(Idx).HashNext;
            }
            Ch = Found ? *Found : 0x20;
        }
        INT W = 0, H = 0;
        if ((INT)Ch < InFont->Characters.Num())
        {
            W = InFont->Characters(Ch).USize;
            H = InFont->Characters(Ch).VSize;
        }
        if (P[1])
            W += InFont->Kerning;
        INT SW = (INT)(W * ScaleX);
        INT SH = (INT)(H * ScaleY);
        XL += SW;
        if (YL < SH)
            YL = SH;
    }
}

void Driver_158d20(UGUIStyles *S, UCanvas *C, BYTE St, const TCHAR *T, INT *XL, INT *OutY,
                   UCanvas *C2, UFont *F2, FLOAT SX, FLOAT SY, INT *XL2, INT *YL2)
{
    INT YL = 0;
    Escape(&YL);
    for (INT i = 0; i < 4; ++i)
    {
        S->TextSize(C, (BYTE)(St + i), T + i, *XL, YL);
        OutY[i] = *XL + YL;
    }
    C2->StrLen(F2, SX, SY, *XL2, *YL2, T);
    C2->StrLen(F2, SY, SX, *YL2, *XL2, T + 1);
    C2->StrLen(C2->Font, 1.0f, 1.0f, *XL2, *YL2, T + 2);
    C2->StrLen(0, 1.0f, 1.0f, *XL2, *YL2, T + 3);
}

UBOOL UGUIStyles::delegateOnDrawText(UCanvas *Canvas, BYTE MenuState, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height, BYTE Align, const FString &Text)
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
    ProcessDelegate(NAME_OnDrawText, &__OnDrawText__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

extern "C" __declspec(dllimport) INT __cdecl _vsnwprintf(TCHAR *, unsigned int, const TCHAR *, char *);
void Sink_DrawTextJustified(UCanvas *, UFont *, BYTE, FLOAT, FLOAT, FLOAT, FLOAT, TCHAR *);

void __cdecl UCanvas::DrawTextJustified(BYTE Justification, FLOAT x1, FLOAT y1, FLOAT x2, FLOAT y2, const TCHAR *Fmt, ...)
{
    TCHAR TempStr[4096];
    _vsnwprintf(TempStr, 4096, Fmt, (char *)&Fmt + sizeof(Fmt));
    Sink_DrawTextJustified(this, Font, Justification, x1, y1, x2, y2, TempStr);
    Sink_DrawTextJustified(this, Font, Justification, x2, y2, x1, y1, TempStr);
}

void Driver_158b50(UGUIStyles **Styles, UCanvas *C, BYTE St, FLOAT L, FLOAT T, FLOAT W, FLOAT H, BYTE J, const TCHAR *Txt)
{
    for (INT i = 0; i < 4; ++i)
    {
        Styles[i]->DrawText(C, (BYTE)(St + i), L, T, W, H, J, Txt + i);
    }
    FString S(Txt);
    Styles[0]->delegateOnDrawText(C, St, L, T, W, H, J, S);
    C->DrawTextJustified(J, L, T, W, H, Txt);
}
