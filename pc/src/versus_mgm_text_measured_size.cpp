// versus_mgm_text_measured_size.cpp -- the measured size of a text of the Magma menu library

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_draw_state.h"
#include "versus_mgm_fonts.h"

#define Max(A, B) ((A) > (B) ? (A) : (B))

// MgmText::Measure: grows a region to hold the text. Every line after the first counts its line
// break as a character.
void MgmText::Measure(MgmImageRegion &Bounds) const
{
    MagmaWideString String;
    if (GMgmRenderState->TextOverride)
        String = GMgmRenderState->TextOverride;
    else if (Text)
        String = Text;
    else
        return;
    INT i;
    for (i = 0; String[i]; ++i) {
        if (String[i] == '|')
            String[i] = '\n';
    }
    INT Lines = 1;
    INT Width = 0;
    INT Characters = 0;
    FLOAT Scale = GetScale();
    FLOAT Spacing = GetSpacing();
    if (Font) {
        for (i = 0; String[i]; ++i) {
            if (String[i] == '\n') {
                FLOAT Right = Bounds.Right;
                FLOAT LineEnd = Bounds.Left + (Width * Scale + Characters * Spacing);
                Bounds.Right = Max(Right, LineEnd);
                ++Lines;
                Width = 0;
                Characters = 0;
            } else {
                Width += Font->GetCharacterWidth(String[i]);
            }
            ++Characters;
        }
        FLOAT Right = Bounds.Right;
        FLOAT LineEnd = Bounds.Left + (Width * Scale + Characters * Spacing);
        Bounds.Right = Max(Right, LineEnd);
        INT LineSpacing = GetKeyframe()->Leading;
        Bounds.Bottom = Bounds.Top + Lines * LineSpacing;
    }
}
