// versus_canvas_justified_line_link.cpp -- UCanvas: one line spread over a width
#include "versus_canvas_button_texture.h"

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
    FFontCharacter *Characters = Font->Characters.Data;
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
                FFontCharacter &Glyph = Font->Characters.Data[Ch];
                if (Glyph.TextureIndex < Font->Textures.ArrayNum
                    && Font->Textures.Data[Glyph.TextureIndex]) {
                    UMaterial *Tex = Font->Textures.Data[Glyph.TextureIndex];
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
