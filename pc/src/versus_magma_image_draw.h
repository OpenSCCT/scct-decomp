// versus_magma_image_draw.h -- the picture a Magma page draws, with what it is drawn through
//
// Class and member names of the Magma library are invented; they follow their roles.
#ifndef VERSUS_MAGMA_IMAGE_DRAW_H
#define VERSUS_MAGMA_IMAGE_DRAW_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_magma_blending.h"
#include "versus_magma_image.h"
#include "versus_mgm_draw_state.h"
#include "versus_mgm_menu_system.h"

extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin, cos)

inline FLOAT appSin(FLOAT Value) { return (FLOAT)sin(Value); }
inline FLOAT appCos(FLOAT Value) { return (FLOAT)cos(Value); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

class UMaterial;
class FRenderInterface;

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil {
public:
    void DrawBlendedQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                         UMaterial *InMaterial, FColor Color1, FColor Color2, FColor Color3,
                         FColor Color4, BYTE Blending, UBOOL ZWrite, UBOOL AlphaTest);
};

class UCanvas {
public:
    BYTE unk_00[0x7c];
    FCanvasUtil *pCanvasUtil;                   // 0x7c
};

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
