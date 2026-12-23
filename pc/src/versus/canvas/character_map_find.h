// character_map_find.h -- the body of FCharacterMap::Find, for the sources that have it in line
#ifndef VERSUS_CANVAS_CHARACTER_MAP_FIND_H
#define VERSUS_CANVAS_CHARACTER_MAP_FIND_H

#include "font.h"

// FCharacterMap::Find -- the character to draw for Key, or none
inline TCHAR *FCharacterMap::Find(const TCHAR &Key)
{
    for (INT i = Hash[Key & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == Key)
            return &Pairs(i).Value;
    return 0;
}

#endif // VERSUS_CANVAS_CHARACTER_MAP_FIND_H
