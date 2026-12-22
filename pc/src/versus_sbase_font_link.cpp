// versus_sbase_font_link.cpp -- FCharacterMap::Find (retail 0x103fd0), kept a call, as context for
// UFont::GetCharSize
#include "versus_sbase_hud_layout.h"

// FCharacterMap::Find
__declspec(noinline) TCHAR *FCharacterMap::Find(const TCHAR &Key)
{
    for (INT i = Hash[Key & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == Key)
            return &Pairs(i).Value;
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CharacterMap(FCharacterMap *Map, TCHAR *Keys)
{
    Escape(Map->Find(Keys[0]));
    Escape(Map[1].Find(Keys[1]));
}
