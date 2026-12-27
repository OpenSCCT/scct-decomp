// canvas_coded_wrap.cpp -- UCanvas: measuring and drawing wrapped text with button codes
#include "canvas_coded_text.h"
#include "character_map_find.h"
#include "font_char_size.h"

class UViewport {
public:
    BYTE unk_00[0xa4];
    INT SizeY;                  // 0xa4
};

// UCanvas::WrappedPrintTRCButton (name invented): UCanvas::WrappedPrint for text in which a backslash
// and a character stand for the picture of a controller button. A button counts as 16 pixels each
// way.
void UCanvas::WrappedPrintTRCButton(DWORD Draw, INT &XL, INT &YL, UFont *InFont,
    FLOAT ScaleX, FLOAT ScaleY, UBOOL Center, const TCHAR *Text)
{
    if (ClipX < 0.f || ClipY < 0.f)
        return;
    XL = YL = 0;
    do {
        INT Break = 0, i = 0;
        INT LineWidth = CurX, WidthAtBreak = 0;
        INT LineHeight = 0, HeightAtBreak = 0;
        UBOOL FoundWord = 0;
        while (Text[i] && Text[i] != '\n') {
            if (Text[i] == '\\') {
                INT U, V;
                if (GetButtonPicture(Text[i + 1], U, V)) {
                    LineWidth += 16;
                    LineHeight = Max(LineHeight, 16);
                    i++;
                }
            } else {
                INT Width, Height;
                InFont->GetCharSize(Text[i], Width, Height);
                LineWidth += (INT)((Width + InFont->Kerning) * ScaleX);
                LineHeight = Max(LineHeight, (INT)(Height * ScaleY));
            }
            if (LineWidth > ClipX)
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
        if (Draw && OrgY + CurY < Viewport->SizeY && OrgY + CurY + HeightAtBreak > 0.f) {
            FString TextLine(Text);
            INT X = Center ? (INT)(CurX + (ClipX - WidthAtBreak) * 0.5f) : (INT)CurX;
            X += DrawCodedGlyphLine(InFont, ScaleX, ScaleY, X, CurY,
                *TextLine.Left(Break), 0);
            CurX = X;
        }
        CurX = 0.f;
        CurY += HeightAtBreak;
        YL += HeightAtBreak;
        XL = Max(XL, WidthAtBreak);
        Text += Break;
        while (*Text == ' ')
            Text++;
    } while (*Text);
}

// Scaffolding for the link, not part of the unit.
void Driver_CodedWrap(UCanvas *Canvas, UFont *Font, INT *Values, const TCHAR *Text, FLOAT Scale)
{
    Canvas->WrappedPrintTRCButton(Values[0], Values[1], Values[2], Font, Scale, 1.f, Values[3], Text);
    Canvas[1].WrappedPrintTRCButton(Values[4], Values[5], Values[6], Font, 2.f, Scale, Values[7],
        Text + 1);
}
