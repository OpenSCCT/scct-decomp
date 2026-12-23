// canvas_draw_string.h -- the canvas batch and the font as text drawing uses them
//
// UFont's class name comes from its vtable. Member names follow their roles.
#ifndef VERSUS_CANVAS_CANVAS_DRAW_STRING_H
#define VERSUS_CANVAS_CANVAS_DRAW_STRING_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "font.h"
#include "character_map_find.h"

class UMaterial;

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil {
public:
    INT DrawString(INT StartX, INT StartY, const TCHAR *Text, UFont *Font, FColor Color);
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                  FLOAT Z, UMaterial *Material, FColor Color);
};

#endif
