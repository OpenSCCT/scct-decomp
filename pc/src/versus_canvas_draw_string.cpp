// versus_canvas_draw_string.cpp -- FCanvasUtil::DrawString: one line of text with underlined keys
#include "versus_canvas_draw_string.h"

static inline INT Min(INT A, INT B)
{
    return A <= B ? A : B;
}

// 0x112420: FCanvasUtil::DrawString. A character after an ampersand is drawn, then underlined.
INT FCanvasUtil::DrawString(INT StartX, INT StartY, const TCHAR *Text, UFont *Font, FColor Color)
{
    INT LineX = 0;
    UBOOL bDrawUnderline = 0;
    INT UnderlineWidth = 0;
    for (INT i = 0; Text[i]; i++) {
        UBOOL bUnderlineNext = 0;
        INT Ch = Font->RemapChar(Text[i]);
        if (bDrawUnderline)
            Ch = Font->RemapChar('_');
        if (Text[i] == '&') {
            if (!Text[i + 1])
                break;
            if (Text[i + 1] != Text[i]) {
                bUnderlineNext = 1;
                Ch = Font->RemapKeyChar(Text[i + 1]);
            }
        }
        if (Ch < Font->Characters.Num()) {
            FFontCharacter &Char = Font->Characters(Ch);
            UMaterial *Page;
            if (Char.TextureIndex < Font->Textures.Num()
                && (Page = Font->Textures(Char.TextureIndex)) != 0) {
                INT Width = Char.USize;
                if (bDrawUnderline)
                    Width = Min(UnderlineWidth, Width);
                INT X = LineX + StartX;
                INT U = Char.StartU;
                INT V = Char.StartV;
                INT Height = Char.VSize;
                DrawTile(X, StartY, X + Width, StartY + Height, U, V, U + Width, V + Height, 0.0f,
                         Page, Color);
                if (bDrawUnderline)
                    Width = UnderlineWidth;
                if (!bUnderlineNext)
                    LineX += Width;
                else
                    UnderlineWidth = Char.USize;
                bDrawUnderline = bUnderlineNext;
            }
        }
    }
    return LineX;
}

// Scaffolding for the link, not part of the unit.
INT Driver_canvas_draw_string(FCanvasUtil *Canvas, FCanvasUtil *Other, INT X, INT Y,
                              const TCHAR *Text, UFont *Font, FColor *Colors)
{
    return Canvas->DrawString(X, Y, Text, Font, Colors[0])
         + Other->DrawString(Y, X, Text + 1, Font, Colors[1]);
}
