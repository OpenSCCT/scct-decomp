// versus_canvas_justified_line.cpp -- UCanvas: drawing one line of text spread over a width
#include "versus_canvas_button_texture.h"

// UCanvas::DrawJustifiedLine: draws the glyphs side by side with extra room after each, so that the
// line fills Width. When Coded is set, a backslash and a character count as the picture of a
// controller button, as large as the '@' of the font is tall. A line whose characters would have
// to move apart by more than one and a half times their mean width keeps its natural width.
// Fraction gathers the extra room and gives it out in whole pixels. Returns the width of the line.
INT UCanvas::DrawJustifiedLine(UFont *Font, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, INT Width,
    UBOOL Coded, const TCHAR *Text, UBOOL Clip)
{
    INT Count = 0;
    FLOAT Extra = 0.f;
    FLOAT Fraction = 0.f;
    INT TextWidth = 0;
    UMaterial *Buttons = LoadButtonTexture();
    const FFontCharacter *Characters = Font->Characters.Data;
    for (const TCHAR *P = Text; *P; P++) {
        if (Coded && *P == '\\') {
            INT U, V;
            if (GetButtonPicture(P[1], U, V)) {
                P++;
                TextWidth += Characters['@'].VSize;
                Count++;
            }
        } else {
            INT CharWidth = 0;
            INT Ch = Font->RemapChar(*P);
            if (Ch < Font->Characters.Num())
                CharWidth = Characters[Ch].USize;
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
    for (INT i = 0; Text[i]; i++) {
        if (Text[i] == '\\') {
            INT U, V;
            if (GetButtonPicture(Text[i + 1], U, V)) {
                i++;
                FLOAT DX = OrgX + (X + LineX), DY = OrgY + Y;
                if (Text[i] == '0')
                    DRAW_BUTTON(DX, DY, Characters['@'].VSize, Characters['@'].VSize, U, V, 40.f,
                        40.f, GWhiteColor);
                else if (Text[i] == '5')
                    DRAW_BUTTON(DX, DY, Characters['@'].VSize, Characters['@'].VSize, U, V, 48.f,
                        40.f, GWhiteColor);
                else
                    DRAW_BUTTON(DX, DY, Characters['@'].VSize, Characters['@'].VSize, U, V, 32.f,
                        32.f, GWhiteColor);
                INT Pixels = 0;
                Fraction += Extra;
                if (Fraction > 1.0) {
                    while (Fraction > 1.0) {
                        Fraction -= 1.0;
                        Pixels++;
                    }
                }
                LineX += Characters['@'].VSize + Pixels;
            }
        } else {
            INT Ch = Font->RemapChar(Text[i]);
            if (Ch < Font->Characters.ArrayNum) {
                FFontCharacter &Glyph = Font->Characters.Data[Ch];
                if (Glyph.TextureIndex < Font->Textures.ArrayNum
                    && Font->Textures.Data[Glyph.TextureIndex]) {
                    UMaterial *Tex = Font->Textures.Data[Glyph.TextureIndex];
                    INT GlyphWidth = Glyph.USize;
                    INT X0 = X + LineX, Y0 = Y;
                    INT U = Glyph.StartU, V = Glyph.StartV;
                    INT USize = GlyphWidth, VSize = Glyph.VSize;
                    if (!Clip || (X0 + USize > 0 && X0 <= ClipX && Y0 + VSize > 0 && Y0 <= ClipY)) {
                        if (Clip) {
                            if (X0 < 0) {
                                U -= X0;
                                USize += X0;
                                X0 = 0;
                            }
                            if (Y0 < 0) {
                                V -= Y0;
                                VSize += Y0;
                                Y0 = 0;
                            }
                            if (X0 + USize > ClipX)
                                USize = (INT)(ClipX - X0);
                            if (Y0 + VSize > ClipY)
                                VSize = (INT)(ClipY - Y0);
                        }
                        FLOAT DX = OrgX + X0, DY = OrgY + Y0;
                        DrawRoundedTile(Tex, DX, DY, USize * ScaleX, VSize * ScaleY, U, V, USize,
                            VSize);
                    }
                    INT Pixels = 0;
                    Fraction += Extra;
                    if (Fraction > 1.0) {
                        while (Fraction > 1.0) {
                            Fraction -= 1.0;
                            Pixels++;
                        }
                    }
                    LineX += (INT)((GlyphWidth + Font->Kerning) * ScaleX) + Pixels;
                }
            }
        }
    }
    return LineX;
}

void Escape(const void *);

// Scaffolding for the link, not part of the unit.
void Driver_JustifiedLine(UCanvas *Canvas, UFont *Font, const TCHAR *Text, INT X)
{
    Escape(&GNatives);
    Canvas->DrawJustifiedLine(Font, 1.f, X, X, 2, X, 1, Text + 1, X);
    Canvas[1].DrawJustifiedLine(Font, X, 2.f, 1, X, 3, X, Text, 1);
}
