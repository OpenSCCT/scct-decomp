// versus_sbase_font_char_size.cpp -- UFont::GetCharSize: the size of one character of a font
#include "versus_sbase_hud_layout.h"

// UFont::GetCharSize
__declspec(noinline) void UFont::GetCharSize(TCHAR InCh, INT &Width, INT &Height)
{
    Width = 0;
    Height = 0;
    INT Ch = RemapChar(InCh);
    if (Ch < Characters.Num()) {
        const FFontCharacter &Char = Characters(Ch);
        Width = Char.USize;
        Height = Char.VSize;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(INT);
void Driver_FontCharSize(UFont *Font, const TCHAR *Text)
{
    INT Width, Height;
    Font->GetCharSize(Text[0], Width, Height);
    Escape(Width + Height);
    Font->GetCharSize(Text[1], Width, Height);
    Escape(Width + Height);
}
