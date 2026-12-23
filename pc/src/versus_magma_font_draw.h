// versus_magma_font_draw.h -- the Magma font of the program, with what it draws through
//
// Class and member names of the Magma library are invented; they follow their roles.
#ifndef VERSUS_MAGMA_FONT_DRAW_H
#define VERSUS_MAGMA_FONT_DRAW_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "versus_magma_font.h"
#include "versus_mgm_draw_state.h"
#include "versus_mgm_menu_system.h"

struct FVector {
    FLOAT X, Y, Z;
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

class UClass;
class UPackageMap;

class UObject {
public:
    virtual ~UObject();

    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                                     FName GroupName, FName ObjectName, const TCHAR *Filename,
                                     DWORD LoadFlags, UPackageMap *Sandbox);

    BYTE unk_4[0x28];
};

class UMaterial : public UObject {
public:
    BYTE unk_2c[0x20];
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

class UCanvas : public UObject {
public:
    BYTE unk_2c[0x50];
    FCanvasUtil *pCanvasUtil;                   // 0x7c
};

class UViewport : public UObject {
public:
    BYTE unk_2c[0x3c];
    UCanvas *Canvas;                            // 0x68
    BYTE unk_6c[0xd4];
    FRenderInterface *RI;                       // 0x140
};

FColor ScalePackedColor(DWORD Color, FLOAT Scale);

#endif
