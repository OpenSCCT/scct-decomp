// canvas_text.cpp -- UCanvas: text in lines and the natives for tiles and text
#include "../actor/actor.h"
#include "../core/app_strings.h"
#include "../render/canvas_batches.h"
#include "ucanvas.h"

// FColor::Plane: the four parts as floats from 0 to 1. The name is from Versus.
FPlane FColor::Plane() const
{
    return FPlane(R / 255.f, G / 255.f, B / 255.f, A / 255.f);
}

// UCanvas::execDrawTile: draws a part of a material and moves the pen.
void UCanvas::execDrawTile(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UMaterial, Material);
    P_GET_FLOAT(XL);
    P_GET_FLOAT(YL);
    P_GET_FLOAT(U);
    P_GET_FLOAT(V);
    P_GET_FLOAT(UL);
    P_GET_FLOAT(VL);
    P_FINISH;

    if (!Material) {
        Stack.Logf(L"DrawTile: Missing Material");
        return;
    }
    if (Style != STY_None)
        DrawTile(Material, OrgX + CurX, OrgY + CurY, XL, YL, U, V, UL, VL, Z, DrawColor.Plane(),
                 FPlane(0.f, 0.f, 0.f, 0.f));
    CurX += SpaceX + XL;
    CurYL = Max(CurYL, YL);
}

// UCanvas::execDrawTileClipped: draws the part of a material that lies inside of the clip region.
void UCanvas::execDrawTileClipped(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UMaterial, Material);
    P_GET_FLOAT(XL);
    P_GET_FLOAT(YL);
    P_GET_FLOAT(U);
    P_GET_FLOAT(V);
    P_GET_FLOAT(UL);
    P_GET_FLOAT(VL);
    P_FINISH;

    if (!Material) {
        Stack.Logf(L"DrawTileClipped: Missing Material");
        return;
    }
    if (XL > 0.f && YL > 0.f) {
        if (CurX < 0.f) {
            FLOAT C = CurX * UL / XL;
            U -= C;
            UL += C;
            XL += CurX;
            CurX = 0.f;
        }
        if (CurY < 0.f) {
            FLOAT C = CurY * VL / YL;
            V -= C;
            VL += C;
            YL += CurY;
            CurY = 0.f;
        }
        if (XL > ClipX - CurX) {
            UL += (ClipX - CurX - XL) * UL / XL;
            XL = ClipX - CurX;
        }
        if (YL > ClipY - CurY) {
            VL += (ClipY - CurY - YL) * VL / YL;
            YL = ClipY - CurY;
        }
        if (Style != STY_None)
            DrawTile(Material, OrgX + CurX, OrgY + CurY, XL, YL, U, V, UL, VL, Z, DrawColor.Plane(),
                     FPlane(0.f, 0.f, 0.f, 0.f));
        CurX += SpaceX + XL;
        CurYL = Max(CurYL, YL);
    }
}

// Asks a font for the size of a character. The name is from Versus.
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

// UCanvas::execStrLen: measures a text in lines.
void UCanvas::execStrLen(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_GET_FLOAT_REF(XL);
    P_GET_FLOAT_REF(YL);
    P_FINISH;

    INT OldX = (INT)CurX, OldY = (INT)CurY;
    INT XLi, YLi;
    CurX = 0.f;
    CurY = 0.f;
    WrappedStrLenf(Font, XLi, YLi, L"%s", *Text);
    CurY = OldY;
    CurX = OldX;
    *XL = XLi;
    *YL = YLi;
}

// UCanvas::TextSize: the width of a text and the height of its tallest character. Named after its native.
void UCanvas::TextSize(const TCHAR *Text, FLOAT &XL, FLOAT &YL)
{
    if (Font) {
        if (Text) {
            INT Width = 0, Height = 0;
            INT W, H;
            for (; *Text; Text++) {
                GetCharSize(Font, *Text, W, H);
                Width += W;
                if (Height < H)
                    Height = H;
            }
            XL = Width;
            YL = Height;
        }
    }
}

// UCanvas::DrawText: draws a text at the pen and moves the pen behind it. Named after its native.
void UCanvas::DrawText(const TCHAR *Text, UBOOL CarriageReturn)
{
    if (!Font)
        return;
    INT XL = 0, YL = 0;
    if (Style != STY_None)
        WrappedPrint(this, Style, XL, YL, Font, bCenter, Text);
    CurX += XL;
    CurYL = Max(CurYL, (FLOAT)YL);
    if (CarriageReturn) {
        CurX = 0.f;
        CurY += CurYL;
        CurYL = 0.f;
    }
}

// UCanvas::execDrawTextClipped: draws one line of text inside of the clip region.
void UCanvas::execDrawTextClipped(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_GET_UBOOL(CheckHotKey);
    P_FINISH;

    if (!Font) {
        Stack.Logf(L"DrawTextClipped: No font");
        return;
    }
    FPlane Color = DrawColor.Plane();
    DrawString(this, Font, (INT)CurX, (INT)CurY, *Text, Color, 1, CheckHotKey, 0, 0);
}

// WrappedPrint: draws a text in lines, or measures it when Style is 0. The name is from Versus.
void WrappedPrint(UCanvas *Canvas, INT Style, INT &XL, INT &YL, UFont *Font, UBOOL Center, const TCHAR *Text)
{
    if (Canvas->ClipX < 0.f || Canvas->ClipY < 0.f)
        return;
    FPlane Color = Canvas->DrawColor.Plane();
    if (Style)
        Canvas->CanvasUtil->SetViewport(Canvas->Viewport, Canvas->Viewport->RI);
    XL = YL = 0;
    do {
        INT Break = 0;
        INT LineWidth = (INT)Canvas->CurX, WidthAtBreak = 0;
        INT LineHeight = 0, HeightAtBreak = 0;
        UBOOL FoundWord = 0;
        for (INT i = 0; Text[i] && Text[i] != '\n'; ) {
            INT Width, Height;
            GetCharSize(Font, Text[i], Width, Height);
            LineWidth += (INT)(Width + Canvas->SpaceX);
            LineHeight = Max(LineHeight, Height + (INT)Canvas->SpaceY);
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
            INT X = Center ? (INT)(Canvas->CurX + (Canvas->ClipX - WidthAtBreak) * 0.5f) : (INT)Canvas->CurX;
            X += DrawString(Canvas, Font, X, (INT)Canvas->CurY, *Line.Left(Break), Color, 0, 0, 0, 0);
            Canvas->CurX = X;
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
