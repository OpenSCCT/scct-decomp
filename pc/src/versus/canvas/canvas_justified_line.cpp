// canvas_justified_line.cpp -- UCanvas: drawing one line of text spread over a width

#include "canvas_button_texture.h"
#include "canvas_natives.h"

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
    const FFontCharacter *Characters = &Font->Characters(0);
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
                const FFontCharacter &Glyph = Font->Characters(Ch);
                if (Glyph.TextureIndex < Font->Textures.ArrayNum
                    && Font->Textures(Glyph.TextureIndex)) {
                    UMaterial *Tex = Font->Textures(Glyph.TextureIndex);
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

// The link reads the functions below as context. Other sources record them.

// FAKEMATCH: the original is UCanvas::GetButtonPicture, 0x1037b0, a unit of
// canvas/canvas_button_picture.cpp. This copy has the same bytes, but it stores through pointers
// that are themselves read through references. The linker then assumes that the call can write any
// memory. DrawJustifiedLine 0xff7b0 shows that retail's linker assumed the same.
UBOOL UCanvas::GetButtonPicture(TCHAR Code, INT &U, INT &V)
{
    INT *PlaceU = &U, *PlaceV = &V;
    INT *&OutU = PlaceU, *&OutV = PlaceV;
    switch (Code) {
    case '2': *OutU = 0; *OutV = 0; return 1;
    case '4': *OutU = 0; *OutV = 32; return 1;
    case '8': *OutU = 32; *OutV = 32; return 1;
    case '6': *OutU = 32; *OutV = 0; return 1;
    case '1': *OutU = 64; *OutV = 32; return 1;
    case '3': *OutU = 96; *OutV = 32; return 1;
    case 'P': *OutU = 64; *OutV = 64; return 1;
    case 'M': *OutU = 96; *OutV = 64; return 1;
    case 'K': *OutU = 64; *OutV = 96; return 1;
    case 'L': *OutU = 96; *OutV = 96; return 1;
    case '7': *OutU = 96; *OutV = 0; return 1;
    case '9': *OutU = 64; *OutV = 0; return 1;
    case '5': *OutU = 128; *OutV = 64; return 1;
    case '0': *OutU = 192; *OutV = 64; return 1;
    case 'Q': *OutU = 192; *OutV = 32; return 1;
    case 'S': *OutU = 192; *OutV = 0; return 1;
    case 'U': *OutU = 128; *OutV = 32; return 1;
    case 'D': *OutU = 128; *OutV = 0; return 1;
    case 'R': *OutU = 0; *OutV = 64; return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_ButtonPicture(UCanvas *Canvas, const TCHAR *Text, INT *Places)
{
    Canvas->GetButtonPicture(Text[0], Places[0], Places[1]);
    Canvas[1].GetButtonPicture(Text[1], Places[2], Places[3]);
}
