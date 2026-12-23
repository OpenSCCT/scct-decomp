#ifndef VERSUS_CANVAS_CANVAS_FONT_H
#define VERSUS_CANVAS_CANVAS_FONT_H

#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/arrays.h"
#include "font.h"
#include "character_map_find.h"
#include "font_char_size.h"

class UMaterial;

struct FCharRemapPair {
    INT HashNext;
    TCHAR Key, Value;
};

#endif
