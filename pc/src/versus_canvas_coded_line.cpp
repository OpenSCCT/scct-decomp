// versus_canvas_coded_line.cpp -- UCanvas: drawing one line of text with button codes
#include "versus_canvas_button_texture.h"

// UCanvas::DrawCodedGlyphLine (name invented): UCanvas::DrawGlyphLine for text in which a backslash
// and a character stand for the picture of a controller button. A button is as large as the '@'
// of the font is tall.
INT UCanvas::DrawCodedGlyphLine(UFont *Font, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y,
    const TCHAR *Text, UBOOL Clip)
{
    UMaterial *Buttons = LoadButtonTexture();
    const FFontCharacter &Tall = Font->Characters.Data['@'];
    FLOAT ButtonXL = Tall.VSize * ScaleX;
    FLOAT ButtonYL = Tall.VSize * ScaleY;
    INT LineX = 0;
    for (INT i = 0; Text[i]; i++) {
        if (Text[i] == '\\') {
            INT U, V;
            if (GetButtonPicture(Text[i + 1], U, V)) {
                i++;
                FLOAT DX = OrgX + (X + LineX), DY = OrgY + Y;
                if (Text[i] == '0')
                    DRAW_BUTTON(DX, DY, ButtonXL, ButtonYL, U, V, 40.f, 40.f, GWhiteColor);
                else if (Text[i] == '5')
                    DRAW_BUTTON(DX, DY, ButtonXL * 2, ButtonYL, U, V, 64.f, 32.f, DrawColor);
                else
                    DRAW_BUTTON(DX, DY, ButtonXL, ButtonYL, U, V, 32.f, 32.f, GWhiteColor);
                LineX += Tall.VSize;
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
                    LineX += (INT)((GlyphWidth + Font->Kerning) * ScaleX);
                }
            }
        }
    }
    return LineX;
}

void Escape(const void *);

// Scaffolding for the link, not part of the unit.
void Driver_CodedLine(UCanvas *Canvas, UFont *Font, const TCHAR *Text, INT X)
{
    Escape(&GNatives);
    Canvas->DrawCodedGlyphLine(Font, 1.f, X, X, 2, Text + 1, X);
    Canvas[1].DrawCodedGlyphLine(Font, X, 2.f, 1, X, Text, 1);
}
