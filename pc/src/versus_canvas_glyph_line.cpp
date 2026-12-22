// versus_canvas_glyph_line.cpp -- UCanvas: drawing one line of text
#include "versus_canvas_glyph_tile.h"

// UCanvas::DrawGlyphLine: draws the glyphs side by side, cut at the clip rectangle when asked to,
// and returns the width of the line.
INT UCanvas::DrawGlyphLine(UFont *Font, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, const TCHAR *Text,
    UBOOL Clip)
{
    INT LineX = 0;
    for (INT i = 0; Text[i]; i++) {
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
                LineX += (INT)((GlyphWidth + Font->Kerning) * ScaleX);
            }
        }
    }
    return LineX;
}

void Escape(const void *);

// Scaffolding for the link, not part of the unit.
void Driver_GlyphLine(UCanvas *Canvas, UFont *Font, const TCHAR *Text, INT X)
{
    Escape(&GNatives);
    Canvas->DrawGlyphLine(Font, 1.f, X, X, 2, Text + 1, X);
    Canvas[1].DrawGlyphLine(Font, X, 2.f, 1, X, Text, 1);
}
