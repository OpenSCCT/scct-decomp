// versus_canvas_wrap_to_array.cpp -- breaking a text into the lines that fit a width
#include "versus_canvas_string_array.h"

extern const TCHAR EmptyLine[];         // ""
extern const TCHAR NoFitLine[];         // ""
extern const TCHAR SingleCharFormat[];  // "%c"

class UCanvas : public UObject {
public:
    UFont *Font;

    void WrapStringToArray(const TCHAR *Text, TArray<FString> *OutArray, FLOAT Width, UFont *InFont,
        TCHAR EOL);
};

// UCanvas::WrapStringToArray: each EOL character ends a line unless it is a space. A character too
// wide for the line gets one of its own. Retail passes the text pointer where the format wants the
// character.
void UCanvas::WrapStringToArray(const TCHAR *Text, TArray<FString> *OutArray, FLOAT Width,
    UFont *InFont, TCHAR EOL)
{
    UBOOL HasEOL = EOL != ' ';
    if (!*Text)
        return;
    if (!InFont)
        InFont = Font;
    do {
        if (HasEOL) {
            while (*Text == EOL) {
                INT Index = OutArray->AddZeroedInPlace();
                (*OutArray)(Index) = (FString)EmptyLine;
                Text++;
            }
        }
        if (*Text) {
            const TCHAR *Start = Text;
            INT Break = 0;
            INT LineWidth = 0;
            UBOOL FoundWord = 0;
            INT i = 0;
            UBOOL AtEOL = HasEOL && Text[i] == EOL;
            while (Text[i] && !AtEOL) {
                INT CharWidth, CharHeight;
                InFont->GetCharSize(Text[i], CharWidth, CharHeight);
                LineWidth += (INT)(FLOAT)(CharWidth + InFont->Kerning);
                if (LineWidth > Width)
                    break;
                i++;
                UBOOL AtBoundary = Text[i] == ' ' || Text[i] == EOL || !Text[i];
                if (AtBoundary || !FoundWord) {
                    Break = i;
                    FoundWord = FoundWord || AtBoundary;
                }
                AtEOL = HasEOL && Text[i] == EOL;
            }
            if (!Break) {
                INT Index = OutArray->AddZeroed();
                if (Text == Start) {
                    (*OutArray)(Index) = FString::Printf(SingleCharFormat, Text);
                    Text++;
                } else
                    (*OutArray)(Index) = (FString)NoFitLine;
            } else {
                FString Rest(Text);
                INT Index = OutArray->AddZeroedByCall();
                (*OutArray)(Index) = Rest.Left(Break);
            }
            Text += Break;
            while (*Text == ' ')
                Text++;
            if (*Text == EOL)
                Text++;
        }
    } while (*Text);
}

void Escape(const void *);
// Scaffolding for the link, not part of the unit.
void Driver_Wrap(UCanvas *Canvas, const TCHAR *Text, TArray<FString> *OutArray, UFont *Font)
{
    Escape(&GMalloc);
    Canvas->WrapStringToArray(Text, OutArray, 1.f, Font, *Text);
    Canvas[1].WrapStringToArray(Text + 1, OutArray + 1, 2.f, Font + 1, Text[1]);
}
