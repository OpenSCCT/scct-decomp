// image_draw.h -- the picture a Magma page draws, with what it is drawn through
//
// Class and member names of the Magma library are invented; they follow their roles.
#ifndef VERSUS_MAGMA_INTERFACE_IMAGE_DRAW_H
#define VERSUS_MAGMA_INTERFACE_IMAGE_DRAW_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "blending.h"
#include "image.h"
#include "../draw_state.h"
#include "../../menus/mgm_menu_system.h"
#include "../../math/core_math.h"
#include "../../object/object_unmerged.h"

extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin, cos)

inline FLOAT appSin(FLOAT Value) { return (FLOAT)sin(Value); }
inline FLOAT appCos(FLOAT Value) { return (FLOAT)cos(Value); }

class UMaterial;
class FRenderInterface;

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil {
public:
    void DrawBlendedQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                         UMaterial *InMaterial, FColor Color1, FColor Color2, FColor Color3,
                         FColor Color4, BYTE Blending, UBOOL ZWrite, UBOOL AlphaTest);
};

#include "../../canvas/canvas.h"

class UViewport {
public:
    BYTE unk_00[0x68];
    UCanvas *Canvas;                            // 0x68
    BYTE unk_6c[0x34];
    INT SizeX;                                  // 0xa0
    INT SizeY;                                  // 0xa4
    BYTE unk_a8[0x98];
    FRenderInterface *RI;                       // 0x140
};

FColor ScalePackedColor(DWORD Color, FLOAT Scale);

#endif
