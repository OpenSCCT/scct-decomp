// canvas_justified_text.cpp -- UCanvas: formatted text placed inside a rectangle

#include "canvas_natives.h"
#include "canvas_button_texture.h"
#include "../build.h"
#include "canvas_constants.h"
#include "canvas_font.h"

typedef char *va_list;
#define va_start(ap, v) (ap = (va_list)&(v) + sizeof(v))
#define va_end(ap) (ap = (va_list)0)

extern "C" {
__declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *, unsigned int, const TCHAR *, va_list);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *, TCHAR);
}

// UCanvas::DrawTextJustified: draws text in the rectangle (X1, Y1)-(X2, Y2), centred in height.
// Justification 0 is left, 1 centred, 2 right and 3 filled to the width; 10 more understands
// button codes.
void __cdecl UCanvas::DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
    const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    va_list ArgPtr;
    va_start(ArgPtr, Format);
    _vsnwprintf(Text, 4096, Format, ArgPtr);
    va_end(ArgPtr);
    if (wcschr(Text, '\\'))
        ReplaceTextTokens(Text);

    CurX = 0.f;
    CurY = 0.f;
    INT XL, YL;
    StrLen(Font, 1.f, 1.f, XL, YL, Text);
    FLOAT Y = (Y2 - Y1) * 0.5f - YL / 2;
    CurY = Y;

    UBOOL bCoded = Justification > 9;
    if (bCoded)
        Justification -= 10;
    if (Justification == 0) {
        CurX = 0.f;
    } else if (Justification == 1) {
        if (XL > X2 - X1)
            CurX = 0.f;
        else
            CurX = (X2 - X1) * 0.5f - XL / 2;
    } else if (Justification == 2) {
        CurX = X2 - X1 - XL;
    }

    INT OldClipX = static_cast<INT>(ClipX);
    INT OldClipY = static_cast<INT>(ClipY);
    INT OldOrgX = static_cast<INT>(OrgX);
    INT OldOrgY = static_cast<INT>(OrgY);
    FLOAT Width = X2 - X1;
    OrgX = X1;
    OrgY = Y1;
    ClipX = Width;
    ClipY = Y2 - Y1;
    if (Justification == 3)
        DrawJustifiedLine(Font, 1.f, 1.f, static_cast<INT>(CurX), static_cast<INT>(Y),
            static_cast<INT>(Width), bCoded, Text, 1);
    else if (bCoded)
        DrawCodedGlyphLine(Font, 1.f, 1.f, static_cast<INT>(CurX), static_cast<INT>(Y), Text, 1);
    else
        DrawGlyphLine(Font, 1.f, 1.f, static_cast<INT>(CurX), static_cast<INT>(Y), Text, 1);
    ClipX = static_cast<FLOAT>(OldClipX);
    ClipY = static_cast<FLOAT>(OldClipY);
    OrgX = static_cast<FLOAT>(OldOrgX);
    OrgY = static_cast<FLOAT>(OldOrgY);
}

// Scaffolding for the link, not part of the unit.
void Driver_CanvasJustifiedText(UCanvas *Canvas, BYTE Justification, FLOAT *Box)
{
    Canvas->DrawTextJustified(Justification, Box[0], Box[1], Box[2], Box[3], L"%s", Box);
    Canvas->DrawTextJustified(Justification, Box[1], Box[2], Box[3], Box[0], L"%i", 1);
}

// The link reads the functions below as context. Other sources record them.

inline FLOAT appRoundF(FLOAT Value) { return floor(Value + 0.5f); }

// FAKEMATCH: the original is UCanvas::DrawJustifiedLine, 0xff7b0. This body has every instruction
// of it but exchanges esi and edi in the first loop, so it is no match; it stands here for the
// convention its caller DrawTextJustified passes the canvas in.
INT UCanvas::DrawJustifiedLine(UFont *Font, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, INT Width,
    UBOOL Coded, const TCHAR *Text, UBOOL Clip)
{
    INT Count = 0;
    FLOAT Extra = 0.f;
    FLOAT Fraction = 0.f;
    INT TextWidth = 0;
    UMaterial *Buttons = LoadButtonTexture();
    const FFontCharacter *Characters = &Font->Characters(0);
    for (INT i = 0; Text[i]; i++) {
        if (Coded && Text[i] == '\\') {
            INT U, V;
            if (GetButtonPicture(Text[i + 1], U, V)) {
                i++;
                TextWidth += Characters[64].VSize;
                Count++;
            }
        } else {
            INT CharWidth, CharHeight;
            Font->GetCharSize(Text[i], CharWidth, CharHeight);
            TextWidth += CharWidth * ScaleX;
            Count++;
        }
    }
    if (Count) {
        Extra = (FLOAT)(Width - TextWidth) / Count;
        if (Extra > TextWidth * 1.5f / Count)
            Extra = 0.f;
    }
    INT LineX = 0;
    for (INT Index = 0; Text[Index]; Index++) {
        if (Text[Index] == '\\') {
            INT U, V;
            if (GetButtonPicture(Text[Index + 1], U, V)) {
                Index++;
                FLOAT DX = OrgX + (X + LineX), DY = OrgY + Y;
                if (Text[Index] == '0')
                    DrawTile(Buttons, (INT)appRoundF(DX), (INT)appRoundF(DY),
                        Characters[64].VSize, Characters[64].VSize, U, V, 40.f, 40.f, 0.f,
                        GWhiteColor);
                else if (Text[Index] == '5')
                    DrawTile(Buttons, (INT)appRoundF(DX), (INT)appRoundF(DY),
                        Characters[64].VSize, Characters[64].VSize, U, V, 48.f, 40.f, 0.f,
                        GWhiteColor);
                else
                    DrawTile(Buttons, (INT)appRoundF(DX), (INT)appRoundF(DY),
                        Characters[64].VSize, Characters[64].VSize, U, V, 32.f, 32.f, 0.f,
                        GWhiteColor);
                INT Pixels = 0;
                Fraction += Extra;
                if (Fraction > 1.0) {
                    while (Fraction > 1.0) {
                        Fraction -= 1.0;
                        Pixels++;
                    }
                }
                LineX += Characters[64].VSize + Pixels;
            }
        } else {
            INT Ch = Font->RemapChar(Text[Index]);
            if (Ch < Font->Characters.ArrayNum) {
                const FFontCharacter &Glyph = Font->Characters(Ch);
                if (Glyph.TextureIndex < Font->Textures.ArrayNum
                    && Font->Textures(Glyph.TextureIndex)) {
                    UMaterial *Tex = Font->Textures(Glyph.TextureIndex);
                    INT W = Glyph.USize;
                    INT X0 = X + LineX, Y0 = Y;
                    INT CU = Glyph.StartU, CV = Glyph.StartV;
                    INT CUSize = W, CVSize = Glyph.VSize;
                    if (!Clip
                        || (X0 + CUSize > 0 && X0 <= ClipX && Y0 + CVSize > 0 && Y0 <= ClipY)) {
                        if (Clip) {
                            if (X0 < 0) {
                                CU -= X0;
                                CUSize += X0;
                                X0 = 0;
                            }
                            if (Y0 < 0) {
                                CV -= Y0;
                                CVSize += Y0;
                                Y0 = 0;
                            }
                            if (X0 + CUSize > ClipX)
                                CUSize = (INT)(ClipX - X0);
                            if (Y0 + CVSize > ClipY)
                                CVSize = (INT)(ClipY - Y0);
                        }
                        FLOAT DX = OrgX + X0, DY = OrgY + Y0;
                        DrawRoundedTile(Tex, DX, DY, CUSize * ScaleX, CVSize * ScaleY,
                            CU, CV, CUSize, CVSize);
                    }
                    INT Pixels = 0;
                    Fraction += Extra;
                    if (Fraction > 1.0) {
                        while (Fraction > 1.0) {
                            Fraction -= 1.0;
                            Pixels++;
                        }
                    }
                    LineX += (INT)((W + Font->Kerning) * ScaleX) + Pixels;
                }
            }
        }
    }
    return LineX;
}
void Escape(const void *);

// Scaffolding for the link, not part of the unit.
void Driver_CanvasJustifiedLine(UCanvas *Canvas, UFont *Font, const TCHAR *Text, INT X)
{
    Escape(&GNatives);
    Canvas->DrawJustifiedLine(Font, 1.f, X, X, 2, X, 1, Text + 1, X);
    Canvas[1].DrawJustifiedLine(Font, X, 2.f, 1, X, 3, X, Text, 1);
}

// UCanvas::StrLen (a unit of canvas/canvas_text_size.cpp)
void UCanvas::StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text)
{
    XL = 0;
    YL = 0;
    if (!InFont) {
        // StrLen reads the member through a reference, so a caller reads its font again after the
        // call.
        UFont *&CanvasFont = Font;
        InFont = CanvasFont;
        if (!InFont)
            return;
    }

    for (INT i = 0; Text[i]; ++i) {
        INT Width, Height;
        InFont->GetCharSize(Text[i], Width, Height);
        INT ScaledWidth;
        if (Text[i + 1])
            ScaledWidth = (INT)((Width + InFont->Kerning) * ScaleX);
        else
            ScaledWidth = (INT)(Width * ScaleX);
        INT ScaledHeight = (INT)(Height * ScaleY);
        XL += ScaledWidth;
        if (YL < ScaledHeight)
            YL = ScaledHeight;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_CanvasStringExtent(UCanvas *Canvas, UFont *Font, INT *Size, const TCHAR *Text)
{
    Canvas->StrLen(Font, 1.f, 2.f, Size[0], Size[1], Text);
    Canvas->StrLen(Canvas->Font, 2.f, 1.f, Size[2], Size[3], Text + 1);
}
