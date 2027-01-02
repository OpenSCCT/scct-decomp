// echelon_canvas_scaled_text.cpp -- UECanvas: text whose characters are drawn larger or smaller than in their font
#include "../../actor/actor.h"
#include "../../core/app_strings.h"
#include "../../render/canvas_batches.h"
#include "../../canvas/ucanvas.h"
#include "echelon_canvas_methods.h"

// Asks a font for the size of a character, as the function of canvas_text.cpp does. The name is from Versus.
static void GetCharSize(UFont *Font, TCHAR InCh, INT &Width, INT &Height)
{
    Width = 0;
    Height = 0;
    INT Ch = Font->RemapChar(InCh);
    INT Page = Ch / Font->CharactersPerPage;
    INT Index = Ch - Page * Font->CharactersPerPage;
    if (Page < Font->Pages.Num() && Index < Font->Pages(Page).Characters.Num()) {
        FFontCharacter &Char = Font->Pages(Page).Characters(Index);
        Width = Char.USize;
        Height = Char.VSize;
    }
}

// Draws one line of text with a scale and returns its width, as DrawString does without one. The name is invented.
INT DrawScaledString(UCanvas *Canvas, UFont *Font, INT StartX, INT StartY, const TCHAR *Text, FPlane Color, UBOOL Clip,
    UBOOL HotKeys, FLOAT ScaleX, FLOAT ScaleY, UBOOL bSkipHidden);                          // 0x333fd0

// WrappedPrintScaled (0x334550): WrappedPrint with a scale. Without bWrap it draws one line. The name is invented.
void WrappedPrintScaled(UCanvas *Canvas, INT Style, FLOAT &XL, FLOAT &YL, UFont *Font, const TCHAR *Text,
    FLOAT ScaleX, FLOAT ScaleY, UBOOL bWrap)
{
    if (Canvas->ClipX < 0.f || Canvas->ClipY < 0.f)
        return;
    FPlane Color = Canvas->DrawColor.Plane();
    if (!bWrap) {
        DrawScaledString(Canvas, Font, (INT)Canvas->CurX, (INT)Canvas->CurY, Text, Color, 0, 0, ScaleX, ScaleY, 0);
        return;
    }
    XL = YL = 0.f;
    do {
        INT Break = 0;
        FLOAT LineWidth = Canvas->CurX, WidthAtBreak = 0.f;
        FLOAT LineHeight = 0.f, HeightAtBreak = 0.f;
        UBOOL FoundWord = 0;
        for (INT i = 0; Text[i] && Text[i] != '\n';) {
            INT Width, Height;
            GetCharSize(Font, Text[i], Width, Height);
            LineWidth += (Width + Canvas->SpaceX) * ScaleX;
            LineHeight = Max(LineHeight, (Height + Canvas->SpaceY) * ScaleY);
            if (LineWidth > Canvas->ClipX)
                break;
            i++;
            UBOOL AtBoundary = Text[i] == ' ' || Text[i] == '\n' || !Text[i];
            if (AtBoundary || !FoundWord) {
                Break = i;
                WidthAtBreak = LineWidth;
                HeightAtBreak = LineHeight;
                FoundWord = FoundWord || AtBoundary;
            }
        }
        if (Break == 0)
            break;
        if (Style && Canvas->OrgY + Canvas->CurY < Canvas->Viewport->SizeY
            && Canvas->OrgY + Canvas->CurY + HeightAtBreak > 0.f) {
            FString Line(Text);
            Canvas->CurX += DrawScaledString(Canvas, Font, (INT)Canvas->CurX, (INT)Canvas->CurY, *Line.Left(Break),
                Color, 0, 0, ScaleX, ScaleY, bWrap);
        }
        Canvas->CurX = 0.f;
        Canvas->CurY += HeightAtBreak;
        YL += HeightAtBreak;
        XL = Max(XL, WidthAtBreak);
        Text += Break;
        while (*Text == ' ')
            Text++;
    } while (*Text);
}

// UECanvas::DrawScaledText (0x334a00): draws a text with a scale and moves the pen, as DrawText of the base does.
// Nothing calls it; the name is invented.
void UECanvasMethods::DrawScaledText(const TCHAR *Text, UBOOL, UBOOL CarriageReturn, FLOAT ScaleX, FLOAT ScaleY)
{
    if (!Font)
        return;
    FLOAT XL = 0.f, YL = 0.f;
    if (Style != STY_None)
        WrappedPrintScaled(this, Style, XL, YL, Font, Text, ScaleX, ScaleY, CarriageReturn);
    CurX += XL;
    CurYL = Max(CurYL, YL);
    if (CarriageReturn) {
        CurX = 0.f;
        CurY += CurYL;
        CurYL = 0.f;
    }
}
