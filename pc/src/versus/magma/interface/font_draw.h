// font_draw.h -- the Magma font of the program, with what it draws through
//
// Class and member names of the Magma library are invented; they follow their roles.
#ifndef VERSUS_MAGMA_INTERFACE_FONT_DRAW_H
#define VERSUS_MAGMA_INTERFACE_FONT_DRAW_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/name.h"
#include "font.h"
#include "../draw_state.h"
#include "../../menus/mgm_menu_system.h"
#include "../../math/core_math.h"
#include "../../object/object.h"

class UClass;
class UPackageMap;

class UMaterial : public UObject {
public:
    BYTE unk_28[0x24];
};

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil {
public:
    // One color in all four corners (invented name).
    void DrawBlendedTile(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                         UMaterial *InMaterial, FColor Color, BYTE Blending, UBOOL ZWrite,
                         UBOOL AlphaTest)
    {
        DrawBlendedQuad(Points, U1, V1, U2, V2, InMaterial, Color, Color, Color, Color, Blending,
                        ZWrite, AlphaTest);
    }

    void DrawBlendedQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                         UMaterial *InMaterial, FColor Color1, FColor Color2, FColor Color3,
                         FColor Color4, BYTE Blending, UBOOL ZWrite, UBOOL AlphaTest);
};

class FRenderInterface;

class UTexture : public UMaterial {
public:
    INT USize;                                  // 0x4c
    INT VSize;                                  // 0x50

    static UClass PrivateStaticClass;
};

#include "../../canvas/canvas.h"

class UViewport : public UObject {
public:
    BYTE unk_28[0x40];
    UCanvas *Canvas;                            // 0x68
    BYTE unk_6c[0xd4];
    FRenderInterface *RI;                       // 0x140
};

FColor ScalePackedColor(DWORD Color, FLOAT Scale);

#endif
